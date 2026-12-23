// src/f4staging/f4blk_140ad0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140adf060
namespace f4m_140adf060 {
uint64_t FUN_140dff960(uint64_t, uint64_t);
uint64_t FUN_140adec60(uint64_t);
uint64_t FUN_140154ea0(uint64_t);

extern uint64_t DAT_145aa4388;

uint64_t FUN_140adf060(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = DAT_145aa4388;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
        if (!(value361 != 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value321 + 0x10);
            const uint64_t callResult461 = FUN_140adec60(value421);
            const uint64_t value511 = *reinterpret_cast<const uint64_t*>(callResult461);
            const uint64_t callResult541 = FUN_140154ea0(value511);
            const uint8_t value591 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
            *reinterpret_cast<uint64_t*>(value321) = callResult541;
            if (!(value591 != 0)) {
                *reinterpret_cast<uint8_t*>(value321 + 0x8) = 1;
            }
        }
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult781 = FUN_140dff960(value721, value201);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(callResult781);
        if (!(value831 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140adf060

// @f4 0x140adf0e0
namespace f4m_140adf0e0 {
uint64_t FUN_140d91080(uint64_t, uint64_t);
uint64_t FUN_140adec60(uint64_t);
uint64_t FUN_140154ea0(uint64_t);

extern uint64_t DAT_145aa4388;

uint64_t FUN_140adf0e0(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = DAT_145aa4388;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
        if (!(value361 != 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value321 + 0x10);
            const uint64_t callResult461 = FUN_140adec60(value421);
            const uint64_t value511 = *reinterpret_cast<const uint64_t*>(callResult461);
            const uint64_t callResult541 = FUN_140154ea0(value511);
            const uint8_t value591 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
            *reinterpret_cast<uint64_t*>(value321) = callResult541;
            if (!(value591 != 0)) {
                *reinterpret_cast<uint8_t*>(value321 + 0x8) = 1;
            }
        }
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult781 = FUN_140d91080(value721, value201);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(callResult781);
        if (!(value831 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140adf0e0

// @f4 0x140adf160
namespace f4m_140adf160 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** FUN_140adec60(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

bool FUN_140ca5380(CachedObject* object);  // the test

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140adec60(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* FUN_140adf160(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, FUN_140ca5380(GetCached(cache)));
    }
    return test;
}
}   // namespace f4m_140adf160

// @f4 0x140adf1d0
namespace f4m_140adf1d0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140adf1d0();
};

uint8_t FUN_140ada870(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140adf1d0()
{
    if (!ready) {
        value = FUN_140ada870(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf1d0

// @f4 0x140adf210
namespace f4m_140adf210 {
uint64_t FUN_140adb300(uint64_t);

uint64_t FUN_140adf210(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x4);
        if (!(value241 != 0)) {
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value201 + 0x8);
            const uint64_t callResult341 = FUN_140adb300(value301);
            const uint8_t value391 = *reinterpret_cast<const uint8_t*>(value201 + 0x4);
            *reinterpret_cast<uint32_t*>(value201) = static_cast<uint32_t>(callResult341);
            if (!(value391 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x4) = 1;
            }
        }
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint32_t value551 = *reinterpret_cast<const uint32_t*>(value511 + 0xa0);
        const uint32_t value611 = *reinterpret_cast<const uint32_t*>(value201);
        const uint8_t value711 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(static_cast<int32_t>(value611) <= static_cast<int32_t>(value551));
        if (!(value711 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140adf210

// @f4 0x140adf280
namespace f4m_140adf280 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140adf280();
};

uint8_t FUN_140adc4a0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140adf280()
{
    if (!ready) {
        value = FUN_140adc4a0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf280

// @f4 0x140adf2c0
namespace f4m_140adf2c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140adf2c0();
};

uint8_t FUN_140adc040(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140adf2c0()
{
    if (!ready) {
        value = FUN_140adc040(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf2c0

// @f4 0x140adf300
namespace f4m_140adf300 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140adf300();
};

uint8_t FUN_140adb5c0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140adf300()
{
    if (!ready) {
        value = FUN_140adb5c0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf300

// @f4 0x140adf340
namespace f4m_140adf340 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140adf340();
};

uint8_t FUN_140adc2c0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140adf340()
{
    if (!ready) {
        value = FUN_140adc2c0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf340

// @f4 0x140adf380
namespace f4m_140adf380 {
extern "C" {
void FUN_141b0f450(void* a, uint32_t* b);
void FUN_141b0f2e0(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// FUN_140adf380: clear the init flag and optionally register the sink.
void* FUN_140adf380(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140adf380

// @f4 0x140adf3d0
namespace f4m_140adf3d0 {
extern "C" {
void FUN_141b0f450(void* a, uint32_t* b);
void FUN_141b0f2e0(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// FUN_140adf3d0: clear the init flag and optionally register the sink.
void* FUN_140adf3d0(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140adf3d0

// @f4 0x140adf420
namespace f4m_140adf420 {
extern "C" {
void FUN_141b0f450(void* a, uint32_t* b);
void FUN_141b0f2e0(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// FUN_140adf420: clear the init flag and optionally register the sink.
void* FUN_140adf420(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140adf420

// @f4 0x140adf470
namespace f4m_140adf470 {
extern "C" {
void FUN_141b0f450(void* a, uint32_t* b);
void FUN_141b0f2e0(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// FUN_140adf470: clear the init flag and optionally register the sink.
void* FUN_140adf470(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140adf470

// @f4 0x140adf560
namespace f4m_140adf560 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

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

void FUN_141b41e60(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x18 bytes): destroying it releases what it holds.
struct KeptSourceValue_18_141b41e60 {
    ~KeptSourceValue_18_141b41e60() { FUN_141b41e60(this); }

    char unk[0x18];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x20) under its spin lock at +0x28.
struct LockedValueSource_28_20 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_18_141b41e60> value;  // 8
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

void FUN_140a5c250(LockedValueSource_28_20* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void FUN_140adf560(LockedValueSource_28_20* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        FUN_140a5c250(source);
    }
}
}   // namespace f4m_140adf560

// @f4 0x140adf5d0
namespace f4m_140adf5d0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class TESObjectREFR;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class PlayerActivatePickRefEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> {};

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
        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140adf5d0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData
BSTValueEventSink<PlayerActivatePickRefEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140adf5d0

// @f4 0x140adf670
namespace f4m_140adf670 {
// The snapshot the function fills in.  src: reasoned name
struct StateSnapshot
{
    int m_iValue;              // +0x00
    volatile unsigned char m_bValid;    // +0x04
    char pad05[0x03];
    unsigned char m_ucFlags;   // +0x08
};

// The state being read.  src: reasoned name
struct StateObject
{
    char pad0[0x08];
    int m_iField8;              // +0x08
    unsigned char m_bFieldC;    // +0x0C
    char pad0D[0x03];
    unsigned char m_ucField10;  // +0x10
    char pad11[0x03];
    BSSpinLock m_lock;          // +0x14
};

// Takes the spin lock.  src: reasoned name
extern "C" void FUN_1400244d0(BSSpinLock* aLock, int aMode);

// Atomically decrements.  src: reasoned name
extern "C" long _InterlockedDecrement(volatile long* aValue);

// Atomically exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long* aValue, long aExchange, long aComparand);

// Reads a snapshot of the state under the lock.
// src: reasoned name
StateSnapshot& FUN_140adf670(StateObject* self, StateSnapshot* aOut, int aFlags)
{
    BSSpinLock* lock = &self->m_lock;
    FUN_1400244d0(lock, 0);

    aOut->m_bValid = 0;
    if (self->m_bFieldC)
    {
        aOut->m_iValue = self->m_iField8;
        aOut->m_bValid = 1;
    }
    aOut->m_ucFlags = self->m_ucField10;

    if (0 != (aFlags & 1))
        self->m_ucField10 = 0;

    if (0 != (aFlags & 2))
    {
        if (self->m_bFieldC)
            self->m_bFieldC = 0;
    }

    if (lock)
    {
        long count = lock->lockCount;
        long next = count - 1;
        if (next == 0)
        {
            lock->owningThread = (unsigned int)next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return *aOut;
}
}   // namespace f4m_140adf670

// @f4 0x140adf710
namespace f4m_140adf710 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class TESObjectREFR;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class VATSCommandTargetEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> {};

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
        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140adf710
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData
BSTValueEventSink<VATSCommandTargetEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140adf710

// @f4 0x140adf7b0
namespace f4m_140adf7b0 {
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
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) T(other.value);
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class VATSForcedEnemyHealthPercentEvent;

// The value type an event carries.  src: reasoned (4 bytes, from the copy)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<VATSForcedEnemyHealthPercentEvent> {
    typedef uint32_t Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace f4m_140adf7b0

// @f4 0x140adfb90
namespace f4m_140adfb90 {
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

// src: reasoned name. An object with a flag at +0x20 guarded by the lock at +0x28.
struct LockedFlagF20L28 {
    char unk00[0x20];
    bool flag;            // 20
    char pad[0x7];
    BSSpinLock lock;      // 28
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool FUN_140adfb90(LockedFlagF20L28* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140adfb90
