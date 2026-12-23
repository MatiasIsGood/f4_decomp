// src/f4staging/f4blk_140ad0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140ad34a0
namespace f4m_140ad34a0 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_140acae70(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool FUN_140ad34a0(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        FUN_140acae70(object);
    }
    return changed;
}
}   // namespace f4m_140ad34a0

// @f4 0x140ad35e0
namespace f4m_140ad35e0 {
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

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<PlayerActivatePickRefEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140acb080();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<PlayerActivatePickRefEvent>::SetValueIfDifferent(const ValueType& value)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == value);
    if (changed) {
        optionalValue = value;
        FUN_140acb080();
    }
    return changed;
}
}   // namespace f4m_140ad35e0

// @f4 0x140ad3690
namespace f4m_140ad3690 {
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

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<PlayerCrosshairModeEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140acb150();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<PlayerCrosshairModeEvent>::SetValueIfDifferent(const ValueType& value)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == value);
    if (changed) {
        optionalValue = value;
        FUN_140acb150();
    }
    return changed;
}
}   // namespace f4m_140ad3690
