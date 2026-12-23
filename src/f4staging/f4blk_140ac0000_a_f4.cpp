// src/f4staging/f4blk_140ac0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140acaf40
namespace f4m_140acaf40 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// The event sent to the sinks: three names and two more fields; the class is not identified yet.
struct Unknown140acaf40Event {
    BSFixedString unk00;
    BSFixedString unk08;
    BSFixedString unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// The source data the event is built from.
struct Unknown140acaf40Data {
    uint64_t unk00;
};

void FUN_140ab3550(Unknown140acaf40Event* event, const Unknown140acaf40Data* data);

// An event that may be empty.
struct Unknown140acaf40Optional {
    Unknown140acaf40Optional() : engaged(false) {}
    explicit Unknown140acaf40Optional(const Unknown140acaf40Data& data) : engaged(false)
    {
        FUN_140ab3550(reinterpret_cast<Unknown140acaf40Event*>(&storage), &data);
        engaged = true;
    }
    ~Unknown140acaf40Optional()
    {
        if (engaged) {
            reinterpret_cast<Unknown140acaf40Event*>(&storage)->~Unknown140acaf40Event();
        }
    }

    struct Storage {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    } storage;
    bool engaged;
};

// The event source the sinks register with.
class Unknown140acaf40Source {
public:
    uint64_t unk00;
};

// The global holder of the event source.
struct Unknown140acaf40Holder {
    void* unk00;
    void* unk08;
    Unknown140acaf40Source source;
};

extern Unknown140acaf40Holder* DAT_145a660f0;
extern char DAT_145a66110[];
extern char* DAT_1458cec18;

Unknown140acaf40Holder* FUN_140ab3390(void* buffer, void* manager);
void FUN_140acef70(Unknown140acaf40Source* source, Unknown140acaf40Optional* event);
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline Unknown140acaf40Holder* FUN_140acaf40Holder()
{
    Unknown140acaf40Holder* holder = DAT_145a660f0;
    if (!holder) {
        holder = FUN_140ab3390(DAT_145a66110, DAT_1458cec18 + 0x10);
        DAT_145a660f0 = holder;
    }
    return holder;
}

// Holds the spin lock for a scope.
struct Unknown140acaf40Locker {
    Unknown140acaf40Locker(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Unknown140acaf40Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

class Unknown140acaf40 {
public:
    void FUN_140acaf40();

    void* unk00;
    Unknown140acaf40Data unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    bool unk30;
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
    BSSpinLock unk38;
};

void Unknown140acaf40::FUN_140acaf40()
{
    Unknown140acaf40Locker locker(&unk38);
    if (unk30) {
        Unknown140acaf40Optional event(unk08);
        FUN_140acef70(&FUN_140acaf40Holder()->source, &event);
    } else {
        Unknown140acaf40Optional event;
        FUN_140acef70(&FUN_140acaf40Holder()->source, &event);
    }
}
}   // namespace f4m_140acaf40
