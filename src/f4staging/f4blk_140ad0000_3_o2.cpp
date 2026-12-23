// src/f4staging/f4blk_140ad0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140ad3020
namespace f4m_140ad3020 {
uint64_t FUN_141b42770();
uint64_t FUN_141b427e0();
uint64_t FUN_141b42850();

struct ObservedLayout1 {
    uint8_t unknown0[8];
    uint8_t field8;
    uint8_t unknown9[7];
    uint8_t field10;
};

void FUN_140ad3020(ObservedLayout1* typed1, uint64_t arg2)
{
    const uint8_t value61 = typed1->field10;
    if (!(value61 == 0)) {
        if (!(arg2 == reinterpret_cast<uintptr_t>(typed1))) {
            const uint8_t value201 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!(value201 == 0)) {
                const uint8_t value261 = typed1->field8;
                if (!(value261 == 0)) {
                    FUN_141b42850();
                } else {
                    FUN_141b42770();
                    typed1->field8 = 1;
                }
            } else {
                const uint8_t value571 = typed1->field8;
                if (!(value571 == 0)) {
                    FUN_141b427e0();
                    typed1->field8 = 0;
                }
            }
        }
    } else {
        typed1->field8 = 0;
        const uint8_t value821 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
        if (!(value821 == 0)) {
            FUN_141b42770();
            typed1->field8 = 1;
        }
        typed1->field10 = 1;
    }
}
}   // namespace f4m_140ad3020

// @f4 0x140ad3090
namespace f4m_140ad3090 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b42850(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void FUN_141b42770(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void FUN_140ad3090(OptionalAssignedF8* optional, const void* value)
{
    if (optional->present) {
        FUN_141b42850(optional, value);
    } else {
        FUN_141b42770(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140ad3090

// @f4 0x140ad30c0
namespace f4m_140ad30c0 {
// src: reasoned name. An optional value with its flag at +0x10.
struct OptionalAssignedF10 {
    char value[0x10];  // 00
    bool present;       // 10
};

void FUN_1402f7c20(OptionalAssignedF10* optional, const void* value);  // assigns over the held value
void FUN_1402f7bf0(OptionalAssignedF10* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void FUN_140ad30c0(OptionalAssignedF10* optional, const void* value)
{
    if (optional->present) {
        FUN_1402f7c20(optional, value);
    } else {
        FUN_1402f7bf0(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140ad30c0

// @f4 0x140ad3210
namespace f4m_140ad3210 {
struct BSTEventValueData
{
    int m0;
    int m4;
    int m8;
    int mc;
    void* m10;
    void* m18;
    int m20;
    uint8_t pad24[0x4];
    unsigned char m28;
    uint8_t pad29[0x3];
    int m2c;
    bool m30;
    uint8_t pad31[0x7];
    bool m38;
    uint8_t pad39[0x7];
    unsigned char m40;
};

struct BSTOptional
{
    int m0;
    int m4;
    int m8;
    int mc;
    void* m10;
    void* m18;
    int m20;
    uint8_t pad24[0x4];
    unsigned char m28;
    uint8_t pad29[0x3];
    int m2c;
    bool m30;
    uint8_t pad31[0x7];
    bool m38;
    uint8_t pad39[0x7];
    unsigned char m40;
    uint8_t pad41[0x7];
    bool hasValue;

    void SetValue(BSTEventValueData& arValue);
};

void FUN_1409e4d20(void*, void*);

void BSTOptional::SetValue(BSTEventValueData& arValue)
{
    if (hasValue)
    {
        if (&arValue != (void*)this)
        {
            if (arValue.m38)
            {
                FUN_1409e4d20(this, &arValue);
            }
            else if (m38)
            {
                if (m30)
                {
                    m30 = 0;
                }
                m38 = 0;
            }
        }
        m40 = arValue.m40;
        return;
    }
    m38 = 0;
    if (arValue.m38)
    {
        m0 = arValue.m0;
        m4 = arValue.m4;
        m8 = arValue.m8;
        mc = arValue.mc;
        m10 = arValue.m10;
        m18 = arValue.m18;
        m20 = arValue.m20;
        m28 = arValue.m28;
        (&m30)[0] = 0;
        if (arValue.m30)
        {
            m2c = arValue.m2c;
            (&m30)[0] = 1;
        }
        m38 = 1;
    }
    m40 = arValue.m40;
    (&hasValue)[0] = 1;
}
}   // namespace f4m_140ad3210

// @f4 0x140ad3320
namespace f4m_140ad3320 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void FUN_140acada0(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void FUN_140ad3320(ValueSourceFields1* source, const uint8_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    FUN_140acada0(source);
}
}   // namespace f4m_140ad3320

// @f4 0x140ad33f0
namespace f4m_140ad33f0 {
// FUN_140ad33f0: 173 bytes.
// Real name (PC_PDB_2019): BSTOptional<ShowRolloverParameters>::SetValueIfDifferent
// Declaration: bool BSTOptional<ShowRolloverParameters>::SetValueIfDifferent(ShowRolloverParameters const& arValue)
// Decorated: ?SetValueIfDifferent@?$BSTOptional@VShowRolloverParameters@@@@QEAA_NAEBVShowRolloverParameters@@@Z
// Original source file: Game/Interface/HUD/HUDRolloverModel.cpp
// Tag it: // src: PC_PDB_2019 0x140ad33f0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x140ad33f0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 (BSFixedString: a pooled string, equal when the pool entries are the same)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    const char* pData;
};

namespace UserEvents {
// src: PC_PDB_2019 (UserEvents::INPUT_CONTEXT_ID)
enum INPUT_CONTEXT_ID
{
};
}

// src: PC_PDB_2019 (ShowRolloverParameters)
class ShowRolloverParameters
{
public:
    ShowRolloverParameters(const ShowRolloverParameters& arOther) throw();
    ShowRolloverParameters& operator=(const ShowRolloverParameters& arOther) throw();

    bool operator==(const ShowRolloverParameters& arOther) const
    {
        return ActivateButtonEnabled == arOther.ActivateButtonEnabled
            && SecondaryButtonEnabled == arOther.SecondaryButtonEnabled
            && Holotape == arOther.Holotape
            && Legendary == arOther.Legendary
            && TaggedForSearch == arOther.TaggedForSearch
            && RolloverNoun == arOther.RolloverNoun
            && ActivateButtonText == arOther.ActivateButtonText
            && ActivateButtonTextSecondary == arOther.ActivateButtonTextSecondary
            && InputContextOverride == arOther.InputContextOverride;
    }

    BSFixedString RolloverNoun;                         // 00
    BSFixedString ActivateButtonText;                   // 08
    BSFixedString ActivateButtonTextSecondary;          // 10
    bool ActivateButtonEnabled;                         // 18
    bool SecondaryButtonEnabled;                        // 19
    bool Holotape;                                      // 1a
    bool Legendary;                                     // 1b
    bool TaggedForSearch;                               // 1c
    UserEvents::INPUT_CONTEXT_ID InputContextOverride;  // 20
};

// src: PC_PDB_2019 0x140ad33f0
template <class T>
class BSTOptional
{
public:
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    bool SetValueIfDifferent(const T& arValue);
    bool operator==(const T& arValue) const { return hasValue && Value() == arValue; }


    union
    {
        double dAlign;
        char Buffer[sizeof(T)];
    } AlignedBuffer;        // 00
    bool hasValue;          // 28
};

template <class T>
bool BSTOptional<T>::SetValueIfDifferent(const T& arValue)
{
    const bool bDifferent = !(*this == arValue);
    if (bDifferent) {
        if (hasValue) {
            Value() = arValue;
        } else {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }
    return bDifferent;
}

template bool BSTOptional<ShowRolloverParameters>::SetValueIfDifferent(const ShowRolloverParameters&);
}   // namespace f4m_140ad33f0

// @f4 0x140ad3550
namespace f4m_140ad3550 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x38.
struct LockedValueOwner38 {
    void* vtable;          // 00
    char value[0x30];      // 08
    BSSpinLock lock;       // 38
};

bool FUN_140ad33f0(void* value, const void* newValue) throw();  // stores the value; whether it changed
void FUN_140acaf40(LockedValueOwner38* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool FUN_140ad3550(LockedValueOwner38* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = FUN_140ad33f0(owner->value, newValue);
    if (changed) {
        FUN_140acaf40(owner);
    }
    return changed;
}
}   // namespace f4m_140ad3550

// @f4 0x140ad3790
namespace f4m_140ad3790 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140343db0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ad3790(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ad3790(BSTEventSink* sink) {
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
            FUN_140343db0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad3790

// @f4 0x140ad3930
namespace f4m_140ad3930 {
struct EventSink;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);

// An array of sink pointers.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ad2a30(uint32_t index, uint32_t count);

    EventSink** GetData() const { return static_cast<EventSink**>(data); }

    uint32_t Find(EventSink* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void PushBack(EventSink* item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(EventSink*));
        if (index != 0xFFFFFFFF) {
            new (GetData() + index) EventSink*(item);
        }
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t remaining = size - index - count;
        uint32_t moved = remaining < count ? remaining : count;
        MoveItems(data, index, size - moved, moved, sizeof(EventSink*));
        size -= count;
    }
};

// An event source: the sinks, the sinks waiting to be added and removed, and a flag set while it notifies.
struct EventSource {
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;

    void FUN_140ad3930(EventSink* sink);
};

void EventSource::FUN_140ad3930(EventSink* sink)
{
    if (sink) {
        FUN_1400244d0(&lock, 0);
        if (notifying > 0) {
            if (pendingUnregisters.Find(sink) == 0xFFFFFFFF) {
                pendingUnregisters.PushBack(sink);
            }
        } else {
            uint32_t index = sinks.Find(sink);
            if (index != 0xFFFFFFFF) {
                sinks.FUN_140ad2a30(index, 1);
            }
        }
        uint32_t index = pendingRegisters.Find(sink);
        if (index != 0xFFFFFFFF) {
            pendingRegisters.RemoveFast(index, 1);
        }
        uint32_t count = lock.lockCount;
        if (count - 1 == 0) {
            lock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock.lockCount);
        }
    }
}
}   // namespace f4m_140ad3930

// @f4 0x140ad3ad0
namespace f4m_140ad3ad0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140164920(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ad3ad0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ad3ad0(BSTEventSink* sink) {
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
            FUN_140164920(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad3ad0

// @f4 0x140ad3c70
namespace f4m_140ad3c70 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140ad2af0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ad3c70(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ad3c70(BSTEventSink* sink) {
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
            FUN_140ad2af0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad3c70

// @f4 0x140ad3e10
namespace f4m_140ad3e10 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a26950(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ad3e10(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ad3e10(BSTEventSink* sink) {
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
            FUN_140a26950(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad3e10

// @f4 0x140ad3fb0
namespace f4m_140ad3fb0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140ab5a50(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ad3fb0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ad3fb0(BSTEventSink* sink) {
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
            FUN_140ab5a50(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad3fb0
