// src/f4staging/f4blk_140ac0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSTArray.h"

// @f4 0x140acc200
namespace f4m_140acc200 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. A heap block owned by the object, with a flag at +0x10 cleared on release.
struct OwnedHeapBlock {
    void* block;     // 00
    char unk08[8];   // 08
    bool inUse;      // 10
};

// src: reasoned name (one instance of a release template). Returns the owned block to the engine heap, forgets it
// and clears the in-use flag.
void FUN_140acc200(OwnedHeapBlock* owner)
{
    void* block = owner->block;
    if (block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
        owner->block = 0;
    }
    owner->inUse = false;
}
}   // namespace f4m_140acc200

// @f4 0x140acc270
namespace f4m_140acc270 {
// src: reasoned name. An optional holding an optional BSFixedString (inner flag +8, outer flag +0x10).
struct NestedOptionalString {
    void* string;  // 00
    bool inner;    // 08
    char unk09[7]; // 09
    bool outer;    // 10
};

void FUN_141b427e0(void* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Empties the
// inner optional, releasing the string, then marks the outer one empty.
void FUN_140acc270(NestedOptionalString* optional)
{
    if (optional->inner) {
        FUN_141b427e0(&optional->string);
        optional->inner = false;
    }
    optional->outer = false;
}
}   // namespace f4m_140acc270

// @f4 0x140acc2a0
namespace f4m_140acc2a0 {
extern "C" {
    void FUN_141b427e0(void* param);
}

void FUN_140acc2a0(void* param) {
    FUN_141b427e0(param);
    ((uint8_t*)param)[8] = 0;
}
}   // namespace f4m_140acc2a0

// @f4 0x140acc2c0
namespace f4m_140acc2c0 {
// src: reasoned name. A counted object (count at +8, deleted through its virtual destructor at zero).
class OptionalCountedObject {
public:
    virtual ~OptionalCountedObject();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An optional counted reference: the reference at +0x8 and the present flag at +0x10.
struct OptionalCountedRef_8_10 {
    char unk00[0x8];
    OptionalCountedObject* object;  // 8
    bool present;                   // 10
};

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases the
// reference and marks the optional empty.
void FUN_140acc2c0(OptionalCountedRef_8_10* optional)
{
    OptionalCountedObject* held = optional->object;
    if (held) {
        held->DecRef();
    }
    optional->present = false;
}
}   // namespace f4m_140acc2c0

// @f4 0x140acc370
namespace f4m_140acc370 {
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

// src: reasoned name. An object with a latch byte at +0x20 under its spin lock at +0x28.
struct LockedLatch_28_20 {
    char unk000[0x20];
    bool latch;  // 20
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool FUN_140acc370(LockedLatch_28_20* owner, int32_t mode)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (mode == 1) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace f4m_140acc370

// @f4 0x140acc3f0
namespace f4m_140acc3f0 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc3f0(ValueEventSinkFields<uint8_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc3f0

// @f4 0x140acc470
namespace f4m_140acc470 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc470(ValueEventSinkFields<uint8_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc470

// @f4 0x140acc4f0
namespace f4m_140acc4f0 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc4f0(ValueEventSinkFields<uint8_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc4f0

// @f4 0x140acc570
namespace f4m_140acc570 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a four-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc570(ValueEventSinkFields<uint32_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc570

// @f4 0x140acc5f0
namespace f4m_140acc5f0 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc5f0(ValueEventSinkFields<uint8_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc5f0

// @f4 0x140acc670
namespace f4m_140acc670 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a four-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc670(ValueEventSinkFields<uint32_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc670

// @f4 0x140acc6f0
namespace f4m_140acc6f0 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a four-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc6f0(ValueEventSinkFields<uint32_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc6f0

// @f4 0x140acc770
namespace f4m_140acc770 {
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

// src: reasoned name. An object with a latch byte at +0xc8 under its spin lock at +0xd0.
struct LockedLatch_d0_c8 {
    char unk000[0xc8];
    bool latch;  // C8
    char unk0C9[0x7];
    BSSpinLock lock;  // D0
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool FUN_140acc770(LockedLatch_d0_c8* owner, int32_t mode)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (mode == 1) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace f4m_140acc770

// @f4 0x140acc7f0
namespace f4m_140acc7f0 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc7f0(ValueEventSinkFields<uint8_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc7f0

// @f4 0x140acc870
namespace f4m_140acc870 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool FUN_140acc870(ValueEventSinkFields<uint8_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc870

// @f4 0x140acc8f0
namespace f4m_140acc8f0 {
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

// src: reasoned name. An object with a latch byte at +0x48 under its spin lock at +0x50.
struct LockedLatch_50_48 {
    char unk000[0x48];
    bool latch;  // 48
    char unk049[0x7];
    BSSpinLock lock;  // 50
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool FUN_140acc8f0(LockedLatch_50_48* owner, int32_t mode)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (mode == 1) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace f4m_140acc8f0

// @f4 0x140acca00
namespace f4m_140acca00 {
// True while the life state of the actor is 8 (used by the combat behavior trees).
bool FUN_140acca00(const Actor* actor)
{
    return actor->nLifeState == 8;
}
}   // namespace f4m_140acca00

// @f4 0x140acca20
namespace f4m_140acca20 {
// BSTGlobalEvent::EventSource<HUDCommmandModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDCommmandModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDCommmandModeEvent();
};

extern BSTGlobalEvent_EventSourceHUDCommmandModeEvent* g_145a663a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDCommmandModeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDCommmandModeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDCommmandModeEventSDM::KillSDM()
{
    if (g_145a663a0) {
        g_145a663a0->~BSTGlobalEvent_EventSourceHUDCommmandModeEvent();
        g_145a663a0 = nullptr;
    }
}
}   // namespace f4m_140acca20

// @f4 0x140acca50
namespace f4m_140acca50 {
// BSTGlobalEvent::EventSource<HUDReinitializedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDReinitializedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDReinitializedEvent();
};

extern BSTGlobalEvent_EventSourceHUDReinitializedEvent* g_145a66358;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDReinitializedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDReinitializedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDReinitializedEventSDM::KillSDM()
{
    if (g_145a66358) {
        g_145a66358->~BSTGlobalEvent_EventSourceHUDReinitializedEvent();
        g_145a66358 = nullptr;
    }
}
}   // namespace f4m_140acca50

// @f4 0x140acca80
namespace f4m_140acca80 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent* g_145a66368;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEventSDM::KillSDM()
{
    if (g_145a66368) {
        g_145a66368->~BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent();
        g_145a66368 = nullptr;
    }
}
}   // namespace f4m_140acca80

// @f4 0x140accab0
namespace f4m_140accab0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent* g_145a66398;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEventSDM::KillSDM()
{
    if (g_145a66398) {
        g_145a66398->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent();
        g_145a66398 = nullptr;
    }
}
}   // namespace f4m_140accab0

// @f4 0x140accae0
namespace f4m_140accae0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent* g_145a66360;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEventSDM::KillSDM()
{
    if (g_145a66360) {
        g_145a66360->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent();
        g_145a66360 = nullptr;
    }
}
}   // namespace f4m_140accae0

// @f4 0x140accb10
namespace f4m_140accb10 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent* g_145a66350;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEventSDM::KillSDM()
{
    if (g_145a66350) {
        g_145a66350->~BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent();
        g_145a66350 = nullptr;
    }
}
}   // namespace f4m_140accb10

// @f4 0x140accb40
namespace f4m_140accb40 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled* g_145a66378;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabledSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabledSDM::KillSDM()
{
    if (g_145a66378) {
        g_145a66378->~BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled();
        g_145a66378 = nullptr;
    }
}
}   // namespace f4m_140accb40

// @f4 0x140accb70
namespace f4m_140accb70 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent* g_145a66388;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDM::KillSDM()
{
    if (g_145a66388) {
        g_145a66388->~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
        g_145a66388 = nullptr;
    }
}
}   // namespace f4m_140accb70

// @f4 0x140accba0
namespace f4m_140accba0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent* g_145a66348;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDM::KillSDM()
{
    if (g_145a66348) {
        g_145a66348->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
        g_145a66348 = nullptr;
    }
}
}   // namespace f4m_140accba0

// @f4 0x140accbd0
namespace f4m_140accbd0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate* g_145a66390;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDM::KillSDM()
{
    if (g_145a66390) {
        g_145a66390->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
        g_145a66390 = nullptr;
    }
}
}   // namespace f4m_140accbd0

// @f4 0x140accc00
namespace f4m_140accc00 {
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceInventoryUpdateEvent* g_145a66380;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceInventoryUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceInventoryUpdateEventSDM::KillSDM()
{
    if (g_145a66380) {
        g_145a66380->~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
        g_145a66380 = nullptr;
    }
}
}   // namespace f4m_140accc00

// @f4 0x140accc30
namespace f4m_140accc30 {
// BSTGlobalEvent::EventSource<PipboyLightEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePipboyLightEvent();
};

extern BSTGlobalEvent_EventSourcePipboyLightEvent* g_145a66340;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PipboyLightEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePipboyLightEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePipboyLightEventSDM::KillSDM()
{
    if (g_145a66340) {
        g_145a66340->~BSTGlobalEvent_EventSourcePipboyLightEvent();
        g_145a66340 = nullptr;
    }
}
}   // namespace f4m_140accc30

// @f4 0x140accc60
namespace f4m_140accc60 {
// BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCommandTypeEvent* g_145a66370;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerCommandTypeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCommandTypeEventSDM::KillSDM()
{
    if (g_145a66370) {
        g_145a66370->~BSTGlobalEvent_EventSourcePlayerCommandTypeEvent();
        g_145a66370 = nullptr;
    }
}
}   // namespace f4m_140accc60

// @f4 0x140accc90
namespace f4m_140accc90 {
// BSTGlobalEvent::EventSource<HUDCommmandModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDCommmandModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDCommmandModeEvent();
};

extern BSTGlobalEvent_EventSourceHUDCommmandModeEvent* g_145a663a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDCommmandModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDCommmandModeEvent>>>>
struct BSTGlobalEvent_EventSourceHUDCommmandModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDCommmandModeEventSDMBase::KillSDM()
{
    if (g_145a663a0) {
        g_145a663a0->~BSTGlobalEvent_EventSourceHUDCommmandModeEvent();
        g_145a663a0 = nullptr;
    }
}
}   // namespace f4m_140accc90

// @f4 0x140acccc0
namespace f4m_140acccc0 {
// BSTGlobalEvent::EventSource<HUDReinitializedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDReinitializedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDReinitializedEvent();
};

extern BSTGlobalEvent_EventSourceHUDReinitializedEvent* g_145a66358;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDReinitializedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDReinitializedEvent>>>>
struct BSTGlobalEvent_EventSourceHUDReinitializedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDReinitializedEventSDMBase::KillSDM()
{
    if (g_145a66358) {
        g_145a66358->~BSTGlobalEvent_EventSourceHUDReinitializedEvent();
        g_145a66358 = nullptr;
    }
}
}   // namespace f4m_140acccc0

// @f4 0x140acccf0
namespace f4m_140acccf0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent* g_145a66368;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEventSDMBase::KillSDM()
{
    if (g_145a66368) {
        g_145a66368->~BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent();
        g_145a66368 = nullptr;
    }
}
}   // namespace f4m_140acccf0

// @f4 0x140accd20
namespace f4m_140accd20 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent* g_145a66398;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEventSDMBase::KillSDM()
{
    if (g_145a66398) {
        g_145a66398->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent();
        g_145a66398 = nullptr;
    }
}
}   // namespace f4m_140accd20

// @f4 0x140accd50
namespace f4m_140accd50 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent* g_145a66360;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEventSDMBase::KillSDM()
{
    if (g_145a66360) {
        g_145a66360->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent();
        g_145a66360 = nullptr;
    }
}
}   // namespace f4m_140accd50

// @f4 0x140accd80
namespace f4m_140accd80 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent* g_145a66350;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEventSDMBase::KillSDM()
{
    if (g_145a66350) {
        g_145a66350->~BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent();
        g_145a66350 = nullptr;
    }
}
}   // namespace f4m_140accd80

// @f4 0x140accdb0
namespace f4m_140accdb0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled* g_145a66378;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabledSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabledSDMBase::KillSDM()
{
    if (g_145a66378) {
        g_145a66378->~BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled();
        g_145a66378 = nullptr;
    }
}
}   // namespace f4m_140accdb0

// @f4 0x140accde0
namespace f4m_140accde0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent* g_145a66388;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDMBase::KillSDM()
{
    if (g_145a66388) {
        g_145a66388->~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
        g_145a66388 = nullptr;
    }
}
}   // namespace f4m_140accde0

// @f4 0x140acce10
namespace f4m_140acce10 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent* g_145a66348;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDMBase::KillSDM()
{
    if (g_145a66348) {
        g_145a66348->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
        g_145a66348 = nullptr;
    }
}
}   // namespace f4m_140acce10

// @f4 0x140acce40
namespace f4m_140acce40 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate* g_145a66390;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDMBase::KillSDM()
{
    if (g_145a66390) {
        g_145a66390->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
        g_145a66390 = nullptr;
    }
}
}   // namespace f4m_140acce40

// @f4 0x140acce70
namespace f4m_140acce70 {
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceInventoryUpdateEvent* g_145a66380;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<InventoryUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceInventoryUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceInventoryUpdateEventSDMBase::KillSDM()
{
    if (g_145a66380) {
        g_145a66380->~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
        g_145a66380 = nullptr;
    }
}
}   // namespace f4m_140acce70

// @f4 0x140accea0
namespace f4m_140accea0 {
// BSTGlobalEvent::EventSource<PipboyLightEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePipboyLightEvent();
};

extern BSTGlobalEvent_EventSourcePipboyLightEvent* g_145a66340;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PipboyLightEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PipboyLightEvent>>>>
struct BSTGlobalEvent_EventSourcePipboyLightEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePipboyLightEventSDMBase::KillSDM()
{
    if (g_145a66340) {
        g_145a66340->~BSTGlobalEvent_EventSourcePipboyLightEvent();
        g_145a66340 = nullptr;
    }
}
}   // namespace f4m_140accea0

// @f4 0x140acced0
namespace f4m_140acced0 {
extern unsigned __int64 DAT_145a66370;

// The shared instance of the event source singleton; slot 0 of its vtable is the
// destructor, which takes the delete flag as its second argument.  // src: PDB 1.10.155
struct SDMInstance
{
    virtual void Destroy(int deleteFlag);
};

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent> > > >::KillSDM  // src: PDB 1.10.155
void FUN_140acced0()
{
    SDMInstance* instance = (SDMInstance*)DAT_145a66370;
    if (instance)
    {
        instance->Destroy(0);
        DAT_145a66370 = 0;
    }
}
}   // namespace f4m_140acced0

// @f4 0x140accf00
namespace f4m_140accf00 {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDCommmandModeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDCommmandModeEvent*));
}
}   // namespace f4m_140accf00

// @f4 0x140accf30
namespace f4m_140accf30 {
struct BSTEventSinkHUDReinitializedEvent;  // BSTEventSink<HUDReinitializedEvent>

// BSTArray<BSTEventSink<HUDReinitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDReinitializedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDReinitializedEvent*));
}
}   // namespace f4m_140accf30

// @f4 0x140accf60
namespace f4m_140accf60 {
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent*));
}
}   // namespace f4m_140accf60

// @f4 0x140accf90
namespace f4m_140accf90 {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent*));
}
}   // namespace f4m_140accf90

// @f4 0x140accfc0
namespace f4m_140accfc0 {
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEvent;  // BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDReinitializedEvent*));
}
}   // namespace f4m_140accfc0

// @f4 0x140accff0
namespace f4m_140accff0 {
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent;  // BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent*));
}
}   // namespace f4m_140accff0
