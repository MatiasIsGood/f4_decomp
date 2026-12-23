// src/f4staging/f4blk_140a00000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"

// @f4 0x140a08460
namespace f4m_140a08460 {
// src: RTTI
struct PlayerActiveEffectIconsEvent
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    virtual ~BSTValueEventSink();
    virtual int ProcessEvent(const Event& event, void* source);

    struct OptionalValue
    {
        ~OptionalValue()
        {
            if (hasValue)
                hasValue = false;
        }

        Event value;
        bool hasValue;
    };

    OptionalValue value;
};

struct ValueEventSourceStandIn
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sinks;
};

extern ValueEventSourceStandIn* DAT_145a60368;
void FUN_140a09a10(void* sinks, void* sink);

// src: RTTI (vtable of BSTValueEventSink<PlayerActiveEffectIconsEvent>)
template <>
BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink()
{
    if (DAT_145a60368)
        FUN_140a09a10(&DAT_145a60368->sinks, this);
}
}   // namespace f4m_140a08460

// @f4 0x140a08580
namespace f4m_140a08580 {
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint8_t pad08[0xA8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase base;
};

struct PlayerActiveEffectIconsEvent;

template <class EventT>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class EventT>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<EventT>* apSink);
};

struct GlobalPlayerActiveEffectIconsEventSource {
    uint8_t pad00[0x10];
    BSTEventSource<PlayerActiveEffectIconsEvent> source;
};

extern GlobalPlayerActiveEffectIconsEventSource* DAT_145a60368;

template <class EventT>
class BSTValueEventSink : public BSTEventSink<EventT> {
public:
    virtual ~BSTValueEventSink() {
        if (DAT_145a60368) {
            DAT_145a60368->source.UnregisterSink(this);
        }
        if (bValid) {
            bValid = false;
        }
    }

    uint8_t pad08[0x20];
    bool bValid;
    uint8_t pad29[0x17];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint8_t pad08[0xF0];
};

class __declspec(novtable) HUDActiveEffectsDisplay : public HUDComponentBase {
public:
    virtual ~HUDActiveEffectsDisplay();

    BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
    BSGFxShaderFXTarget ClipHolderInternal_mc;
    BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, BSTArrayHeapAllocator> ActiveEffectClipsA;
    const BSFixedStringCS ClipFlashClass;
    const unsigned int MaxNumClips;
    const float ClipHeight;
    const float ClipSpacer;
    bool bInPowerArmorMode;
};

// src: PC_PDB_2019 0x140a08580
HUDActiveEffectsDisplay::~HUDActiveEffectsDisplay() {}
}   // namespace f4m_140a08580

// @f4 0x140a086d0
namespace f4m_140a086d0 {
// src: PC_PDB_2019 0x140a086d0

struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& arOther);
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& arOther);

    uint8_t unk00[0x20];
};

template <class T>
class BSTOptional {
public:
    BSTOptional& operator=(const BSTOptional& arRHS);

    union {
        uint8_t acStorage[sizeof(T)];
        uint64_t uiAlign;
    };
    bool bHasValue;

    T& Value() { return *reinterpret_cast<T*>(acStorage); }
    const T& Value() const { return *reinterpret_cast<const T*>(acStorage); }
};

// Copies the optional value: assigns over a present value, constructs into an empty one, or clears.
template <>
BSTOptional<PlayerActiveEffectIcons>& BSTOptional<PlayerActiveEffectIcons>::operator=(const BSTOptional& arRHS)
{
    if (&arRHS != this) {
        if (arRHS.bHasValue) {
            if (bHasValue) {
                Value() = arRHS.Value();
            } else {
                ::new (acStorage) PlayerActiveEffectIcons(arRHS.Value());
                bHasValue = true;
            }
        } else if (bHasValue) {
            bHasValue = false;
        }
    }
    return *this;
}
}   // namespace f4m_140a086d0

// @f4 0x140a08da0
namespace f4m_140a08da0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& a_other);

    uint64_t pEffectIconA[4];
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[32];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x20
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

struct PlayerActiveEffectIconsEvent : public BSTValueEvent<PlayerActiveEffectIcons> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<PlayerActiveEffectIcons> OptionalValue;     // +0x00
        bool EventReceived;     // +0x28
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x38
};

// src: PC_PDB_2019 0x140a08da0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData
BSTValueEventSink<PlayerActiveEffectIconsEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a08da0
