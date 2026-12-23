// src/f4staging/f4blk_140df0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140df5190
namespace f4m_140df5190 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140df2380(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140df5190(BSTEventSink* sink);
};

void BSTEventSource::FUN_140df5190(BSTEventSink* sink) {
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
            FUN_140df2380(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140df5190

// @f4 0x140df5330
namespace f4m_140df5330 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140df23e0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140df5330(BSTEventSink* sink);
};

void BSTEventSource::FUN_140df5330(BSTEventSink* sink) {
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
            FUN_140df23e0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140df5330

// @f4 0x140df54f0
namespace f4m_140df54f0 {
struct Container
{
    uint8_t unknown000[8];
    void* unknown008;
};

void FUN_140dd0520(void* object, void** value);

int FUN_140df54f0(Container* object, void* value)
{
    if (value != nullptr)
    {
        FUN_140dd0520(object->unknown008, &value);
    }
    return 1;
}
}   // namespace f4m_140df54f0

// @f4 0x140df5520
namespace f4m_140df5520 {
extern "C" bool FUN_14071dca0(void* self, void* arg);

struct FUN_140df5520_Struct {
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

extern "C" int32_t FUN_140df5520(FUN_140df5520_Struct* self, void* arg)
{
    if (arg != nullptr && FUN_14071dca0(arg, self->unk08)) {
        self->unk10 = arg;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140df5520

// @f4 0x140df57f0
namespace f4m_140df57f0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140df57f0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140df57f0

// @f4 0x140df5bf0
namespace f4m_140df5bf0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_140df5bf0
{
    explicit BSAutoLock_140df5bf0(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140df5bf0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // CRC32 of a 64-bit value

class Registry_140df5bf0
{
public:
    bool FUN_140df5bf0(const uint64_t* key, void* value);
    bool FUN_140f646f0(const uint64_t* key, void* value) throw();

    char pad00[0x20];
    struct Map
    {
        bool FUN_140dda610(void* entries, uint32_t hash, const uint64_t* key, void* value) throw();
        void FUN_140df2f60(const uint64_t* key, void* value) throw();

        char pad00[0x20];
        void* entries;      // 0x20
    } map;                  // 0x20
    BSSpinLock lock;        // 0x48
};

// Adds the key's value under the lock: an existing entry is updated in place; otherwise FUN_140f646f0 decides whether to insert.
bool Registry_140df5bf0::FUN_140df5bf0(const uint64_t* key, void* value)
{
    bool result = true;
    BSAutoLock_140df5bf0 guard(&lock);
    uint32_t hash;
    FUN_141b10830(hash, *key, 0);
    Map& table = map;
    if (!table.FUN_140dda610(table.entries, hash, key, value))
    {
        if (FUN_140f646f0(key, value))
            table.FUN_140df2f60(key, value);
        else
            result = false;
    }
    return result;
}
}   // namespace f4m_140df5bf0

// @f4 0x140df5ce0
namespace f4m_140df5ce0 {
uint64_t FUN_140df5d00(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_140df5ce0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint8_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_140df5d00(arg1, arg2, arg3, arg4, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_140df5ce0

// @f4 0x140df5e20
namespace f4m_140df5e20 {
void FUN_140df5e20(__m128* a, const __m128* b)
{
    __m128 va = *a;
    __m128 vb = *b;
    __m128 cross = _mm_shuffle_ps(
        _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vb, vb, 0xc9), va),
                   _mm_mul_ps(_mm_shuffle_ps(va, va, 0xc9), vb)),
        _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vb, vb, 0xc9), va),
                   _mm_mul_ps(_mm_shuffle_ps(va, va, 0xc9), vb)),
        0xc9);
    __m128 aw = _mm_shuffle_ps(va, va, 0xff);
    __m128 bw = _mm_shuffle_ps(vb, vb, 0xff);
    __m128 r = _mm_add_ps(_mm_add_ps(cross, _mm_mul_ps(aw, vb)), _mm_mul_ps(bw, va));
    __m128 d = _mm_mul_ps(vb, va);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d, d, 0x55), _mm_shuffle_ps(d, d, 0)),
                            _mm_shuffle_ps(d, d, 0xaa));
    __m128 w = _mm_sub_ps(_mm_mul_ps(bw, aw), sum);
    *a = _mm_shuffle_ps(r, _mm_unpackhi_ps(r, w), 0xc4);
}
}   // namespace f4m_140df5e20
