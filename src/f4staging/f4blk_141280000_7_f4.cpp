// src/f4staging/f4blk_141280000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x141287400
namespace f4m_141287400 {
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
    BSTOptional& operator=(BSTOptional& other) { return FUN_1412837d0(other); }

    // BSTOptional<HUDDirectionalHitIndicatorDataArray>::operator=  // src: modding community (Buffout 4 PDB)
    BSTOptional& FUN_1412837d0(BSTOptional& other);

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class DirectionalHitIndicatorResultEvent;

// The directional hit indicators to show.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (24
// bytes: a BSTArray)
struct HUDDirectionalHitIndicatorDataArray {
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<DirectionalHitIndicatorResultEvent> {
    typedef HUDDirectionalHitIndicatorDataArray Type;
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

    void OnEventReceived(BSTOptional<typename BSTValueEventValue<Event>::Type>& value);

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Keeps the value that came with an event and notes that one came.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSink<DirectionalHitIndicatorResultEvent>::OnEventReceived(BSTOptional<HUDDirectionalHitIndicatorDataArray>& value)
{
    BSAutoLock locker(dataLock);
    eventData.optionalValue = value;
    eventData.eventReceived = true;
}
}   // namespace f4m_141287400

// @f4 0x141287470
namespace f4m_141287470 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct PendingSet;
void FUN_141283850(PendingSet* set, void* item);

struct PendingQueue {
    void FUN_141287470(void* item);

    uint64_t unk00;
    uint8_t pending[0x20];
    bool dirty;
    uint8_t unk29[7];
    BSSpinLock lock;
};

// Queues the item under the lock and marks the queue dirty.
void PendingQueue::FUN_141287470(void* item) {
    BSAutoLock guard(&lock);
    FUN_141283850(reinterpret_cast<PendingSet*>(pending), item);
    dirty = true;
}
}   // namespace f4m_141287470
