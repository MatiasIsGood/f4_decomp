// src/f4staging/f4blk_140a40000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140a44090
namespace f4m_140a44090 {
// FUN_140a44090: under the object's spin lock, sends the object's optional byte (or an empty one) to the event
// source of a manager that is created on first use (FUN_140a413d0). The shared BSSpinLock (scoped lock and unlock
// after CommonLibF4's BSAutoLock); the object, the optional value and the manager are private stand-ins.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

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

struct OptionalByte
{
    OptionalByte() : hasValue(false) {}
    OptionalByte(uint8_t value) : value(value), hasValue(true) {}

    uint8_t value;
    bool hasValue;
};

struct EventSource
{
    uint8_t unknown000[1];
};

struct EventManager
{
    uint8_t unknown000[0x10];
    EventSource source;
};

struct ManagerOwner
{
    uint8_t unknown000[0x10];
    uint8_t managerData[1];   // handed to the manager when it is made
};

extern EventManager* DAT_145a61bb0;      // the manager, made on first use
extern uint8_t DAT_145a61fb0[];          // the manager's storage
extern ManagerOwner* DAT_1458cec18;

EventManager* FUN_140a413d0(void* storage, uint8_t* managerData);
void FUN_140a459c0(EventSource* source, const OptionalByte& event);

static inline EventManager* GetEventManager()
{
    if (DAT_145a61bb0 == 0)
        DAT_145a61bb0 = FUN_140a413d0(DAT_145a61fb0, DAT_1458cec18->managerData);
    return DAT_145a61bb0;
}

struct LockedSetting
{
    void FUN_140a44090();

    uint8_t unknown000[8];
    OptionalByte value;
    bool changed;
    uint8_t unknown00b[1];
    BSSpinLock lock;
};

void LockedSetting::FUN_140a44090()
{
    AutoLock guard(lock);
    if (value.hasValue)
        FUN_140a459c0(&GetEventManager()->source, OptionalByte(value.value));
    else
        FUN_140a459c0(&GetEventManager()->source, OptionalByte());
}
}   // namespace f4m_140a44090

// @f4 0x140a445d0
namespace f4m_140a445d0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};

struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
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
        char bytes[24];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x18
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class HUDMessageDisplayDataEvent : public BSTValueEvent<ShowHUDMessageEvent> {};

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
        BSTOptional<ShowHUDMessageEvent> OptionalValue;     // +0x00
        bool EventReceived;     // +0x20
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x30
};

// src: PC_PDB_2019 0x140a445d0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDMessageDisplayDataEvent>::BSTEventValueData
BSTValueEventSink<HUDMessageDisplayDataEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140a445d0

// @f4 0x140a446c0
namespace f4m_140a446c0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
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
        char bytes[8];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x08
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class HUDQuestVaultBoySwfName : public BSTValueEvent<BSFixedString> {};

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
        BSTOptional<BSFixedString> OptionalValue;     // +0x00
        bool EventReceived;     // +0x10
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x20
};

// src: PC_PDB_2019 0x140a446c0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTEventValueData
BSTValueEventSink<HUDQuestVaultBoySwfName>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140a446c0

// @f4 0x140a44780
namespace f4m_140a44780 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

template <class T>
class BSTOptional {
    void Create(const T& arValue);
    __declspec(align(8)) unsigned char AlignedBuffer[24];
    bool hasValue;
};

template <class T>
void BSTOptional<T>::Create(const T& arValue) {
    if (this) {
        new (AlignedBuffer) T(arValue);
    }
    hasValue = true;
}

// src: PC_PDB_2019 0x140a44780
template void BSTOptional<ShowHUDMessageEvent>::Create(const ShowHUDMessageEvent&);
}   // namespace f4m_140a44780
