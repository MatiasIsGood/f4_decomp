// src/f4staging/f4blk_140a70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a70010
namespace f4m_140a70010 {
extern "C" void FUN_140a6da70(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t v12;
    uint64_t v13;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140a70010(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_140a6da70(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140a70010

// @f4 0x140a70080
namespace f4m_140a70080 {
extern "C" void FUN_141b427e0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140a70080(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b427e0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140a70080

// @f4 0x140a700f0
namespace f4m_140a700f0 {
struct QueueElem_140a700f0 {
    uint64_t payload[5];
};

struct QueuePage_140a700f0 {
    QueueElem_140a700f0 items[32];
    QueuePage_140a700f0* next;
};

struct PagedQueue_140a700f0 {
    QueuePage_140a700f0* headPage;
    QueuePage_140a700f0** tailNextPtr;
    QueuePage_140a700f0* tailPage;
    QueuePage_140a700f0* freePages;
    QueueElem_140a700f0* writePtr;
    QueueElem_140a700f0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140a700f0* queue, QueuePage_140a700f0* page);

inline void PagedQueue_140a700f0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a700f0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140a700f0(PagedQueue_140a700f0* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a700f0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a700f0

// @f4 0x140a70220
namespace f4m_140a70220 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Item_140a70220 {
    char data[40];
};

struct Page_140a70220 {
    Item_140a70220 items[32];
    Page_140a70220* next;
};

struct ChunkQueue_140a70220 {
    Page_140a70220* head;
    Page_140a70220** tailNext;
    Page_140a70220* tail;
    Page_140a70220* freeList;
    Item_140a70220* headPtr;
    Item_140a70220* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140a70220(ChunkQueue_140a70220* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140a70220* cur = q->head;
    Item_140a70220* pageEnd = cur->items + 32;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140a70220* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        FUN_141b137e0(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140a70220* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140a70220

// @f4 0x140a702b0
namespace f4m_140a702b0 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140a702b0(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a702b0

// @f4 0x140a702e0
namespace f4m_140a702e0 {
extern "C" void FUN_141b427e0(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void FUN_140a702e0(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a702e0

// @f4 0x140a70300
namespace f4m_140a70300 {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0xc-byte held value, its flag at
// +0x14 and the lock at +0x18.
struct ValueSourceFieldsF14L18 {
    void* vtable;            // 00
    char value[0xc];        // 08
    bool present;            // 14
    char pad15[0x3];     // 15
    BSSpinLock lock;         // 18
};

void FUN_140a6f7e0(ValueSourceFieldsF14L18* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a70300(ValueSourceFieldsF14L18* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a6f7e0(source);
}
}   // namespace f4m_140a70300

// @f4 0x140a703f0
namespace f4m_140a703f0 {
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

void FUN_141b427e0(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x10 bytes): destroying it releases what it holds.
struct KeptSourceValue_10_141b427e0 {
    ~KeptSourceValue_10_141b427e0() { FUN_141b427e0(this); }

    char unk[0x10];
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

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x18) under its spin lock at +0x20.
struct LockedValueSource_20_18 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_10_141b427e0> value;  // 8
    char unk019[0x7];
    BSSpinLock lock;  // 20
};

void FUN_140a6f9f0(LockedValueSource_20_18* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void FUN_140a703f0(LockedValueSource_20_18* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    FUN_140a6f9f0(source);
}
}   // namespace f4m_140a703f0

// @f4 0x140a70470
namespace f4m_140a70470 {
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

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8_141b41e60 {
    ~KeptSourceValue_8_141b41e60() { FUN_141b41e60(this); }

    char unk[0x8];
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

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8_141b41e60> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void FUN_140a6fb00(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void FUN_140a70470(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    FUN_140a6fb00(source);
}
}   // namespace f4m_140a70470

// @f4 0x140a704f0
namespace f4m_140a704f0 {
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

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8_141b41e60 {
    ~KeptSourceValue_8_141b41e60() { FUN_141b41e60(this); }

    char unk[0x8];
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

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8_141b41e60> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void FUN_140a6fc00(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void FUN_140a704f0(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    FUN_140a6fc00(source);
}
}   // namespace f4m_140a704f0

// @f4 0x140a70570
namespace f4m_140a70570 {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void FUN_140a6fd00(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a70570(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a6fd00(source);
}
}   // namespace f4m_140a70570

// @f4 0x140a705d0
namespace f4m_140a705d0 {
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

// src: reasoned name. An object with a pending flag at +0x14 kept under its spin lock at +0x18.
struct LockedPendingOwner_18_14 {
    char unk000[0x14];
    bool pending;  // 14
    char unk015[0x3];
    BSSpinLock lock;  // 18
};

void FUN_140a6f7e0(LockedPendingOwner_18_14* owner) throw();  // handles the pending work

// src: reasoned name (one instance of a template). Under the object's lock, clears the pending flag and handles the
// work when it was set.
void FUN_140a705d0(LockedPendingOwner_18_14* owner)
{
    BSAutoSpinLock locker(&owner->lock);
    if (owner->pending) {
        owner->pending = false;
        FUN_140a6f7e0(owner);
    }
}
}   // namespace f4m_140a705d0

// @f4 0x140a706b0
namespace f4m_140a706b0 {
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

void FUN_141b427e0(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x10 bytes): destroying it releases what it holds.
struct KeptSourceValue_10_141b427e0 {
    ~KeptSourceValue_10_141b427e0() { FUN_141b427e0(this); }

    char unk[0x10];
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

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x18) under its spin lock at +0x20.
struct LockedValueSource_20_18 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_10_141b427e0> value;  // 8
    char unk019[0x7];
    BSSpinLock lock;  // 20
};

void FUN_140a6f9f0(LockedValueSource_20_18* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void FUN_140a706b0(LockedValueSource_20_18* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        FUN_140a6f9f0(source);
    }
}
}   // namespace f4m_140a706b0

// @f4 0x140a70720
namespace f4m_140a70720 {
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

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8_141b41e60 {
    ~KeptSourceValue_8_141b41e60() { FUN_141b41e60(this); }

    char unk[0x8];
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

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8_141b41e60> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void FUN_140a6fb00(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void FUN_140a70720(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        FUN_140a6fb00(source);
    }
}
}   // namespace f4m_140a70720

// @f4 0x140a707a0
namespace f4m_140a707a0 {
struct FixedString140a707a0 {
    const char* data;
};
// BSFixedString copy constructor.
void FUN_141b42770(FixedString140a707a0* string, const FixedString140a707a0* source);

// A pair of names and a "set" flag.
struct NamePair140a707a0 {
    FixedString140a707a0 first;   // 00
    FixedString140a707a0 second;  // 08
    bool set;                     // 10
};

// Copy-construct the names of `source` into `pair` (when there is storage) and mark it set.
void FUN_140a707a0(NamePair140a707a0* pair, const NamePair140a707a0* source)
{
    if (pair != NULL)
    {
        FUN_141b42770(&pair->first, &source->first);
        FUN_141b42770(&pair->second, &source->second);
    }
    pair->set = true;
}
}   // namespace f4m_140a707a0

// @f4 0x140a707f0
namespace f4m_140a707f0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b41e40(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140a707f0(OptionalPlacedF8* optional)
{
    if (optional) {
        FUN_141b41e40(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a707f0

// @f4 0x140a70820
namespace f4m_140a70820 {
struct Optional_140a70820;
void FUN_141b42770(Optional_140a70820* target, const Optional_140a70820* source); // copies the value's first member

// An optional value: two flag bytes after the value's first member, engaged flag at 0x10.
struct Optional_140a70820
{
    // The value.
    struct Value
    {
        void CopyFrom(const Value& other)
        {
            FUN_141b42770((Optional_140a70820*)this, (const Optional_140a70820*)&other);
            a = other.a;
            b = other.b;
        }

        uint8_t unk00[8];
        uint8_t a; // 0x08
        uint8_t b; // 0x09
    } value;
    uint8_t unk0A[6];
    bool    engaged; // 0x10
};

// Constructs the value in place (null-safe) and marks it engaged.
void FUN_140a70820(Optional_140a70820* target, const Optional_140a70820* source)
{
    if (target)
    {
        target->value.CopyFrom(source->value);
    }
    target->engaged = true;
}
}   // namespace f4m_140a70820

// @f4 0x140a70a00
namespace f4m_140a70a00 {
void FUN_140a6da70(void* element);  // the element's destructor

// src: reasoned name. One 0x70-byte element.
struct Element70 {
    char unk[0x70];
};

// src: reasoned name. An array of elements.
struct Element70Array {
    Element70* data;  // 00
};

// src: reasoned name (one instance of an array template). Destroys count elements from the index.
void FUN_140a70a00(Element70Array* array, uint32_t index, uint32_t count)
{
    Element70* element = array->data + index;
    if (count) {
        uint64_t left = count;
        do {
            FUN_140a6da70(element);
            ++element;
        } while (--left);
    }
}
}   // namespace f4m_140a70a00

// @f4 0x140a70a40
namespace f4m_140a70a40 {
void FUN_141b427e0(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void FUN_140a70a40(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b427e0(entry);
        ++entry;
    }
}
}   // namespace f4m_140a70a40

// @f4 0x140a70a80
namespace f4m_140a70a80 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringValue {
    void* handle;  // 00
};

// src: reasoned name. An optional value made of two BSFixedStrings, and whether there is one.
struct OptionalPooledStringPair10 {
    PooledStringValue first;   // 00
    PooledStringValue second;  // 08
    bool present;              // 10
};

void FUN_141b427e0(PooledStringValue* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases both
// strings (last first) and marks the optional empty.
void FUN_140a70a80(OptionalPooledStringPair10* optional)
{
    FUN_141b427e0(&optional->second);
    FUN_141b427e0(&optional->first);
    optional->present = false;
}
}   // namespace f4m_140a70a80

// @f4 0x140a70ab0
namespace f4m_140a70ab0 {
// An object with a byte flag at +0x10.  src: reasoned name
struct Object {
    char unknown000[0x10];
    uint8_t flag;

    void FUN_140a70ab0();
};

void FUN_141b427e0(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_140a70ab0()
{
    FUN_141b427e0(this);
    flag = 0;
}
}   // namespace f4m_140a70ab0

// @f4 0x140a70b00
namespace f4m_140a70b00 {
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
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool FUN_140a70b00(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a70b00

// @f4 0x140a70b80
namespace f4m_140a70b80 {
// src: reasoned name. An object with an enabled flag at +0xc.
struct EnabledAtc {
    char unk00[0xc];
    bool enabled;  // c
};

bool FUN_140a64350(EnabledAtc* object);  // the further test

// src: reasoned name (one instance of a test template). True when the object is enabled and passes 0x140a64350.
bool FUN_140a70b80(EnabledAtc* object)
{
    if (object->enabled && FUN_140a64350(object)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a70b80

// @f4 0x140a70bd0
namespace f4m_140a70bd0 {
// BSTGlobalEvent::EventSource<HUDNotificationEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationEvent* g_145a64bf0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDNotificationEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationEventSingleton::KillSDM()
{
    if (g_145a64bf0) {
        g_145a64bf0->~BSTGlobalEvent_EventSourceHUDNotificationEvent();
        g_145a64bf0 = nullptr;
    }
}
}   // namespace f4m_140a70bd0

// @f4 0x140a70c00
namespace f4m_140a70c00 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective* g_145a64c20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSingleton::KillSDM()
{
    if (g_145a64c20) {
        g_145a64c20->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
        g_145a64c20 = nullptr;
    }
}
}   // namespace f4m_140a70c00

// @f4 0x140a70c30
namespace f4m_140a70c30 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent* g_145a64c08;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSingleton::KillSDM()
{
    if (g_145a64c08) {
        g_145a64c08->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
        g_145a64c08 = nullptr;
    }
}
}   // namespace f4m_140a70c30

// @f4 0x140a70c60
namespace f4m_140a70c60 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent* g_145a64c00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSingleton::KillSDM()
{
    if (g_145a64c00) {
        g_145a64c00->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
        g_145a64c00 = nullptr;
    }
}
}   // namespace f4m_140a70c60

// @f4 0x140a70c90
namespace f4m_140a70c90 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent* g_145a64bf8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSingleton::KillSDM()
{
    if (g_145a64bf8) {
        g_145a64bf8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
        g_145a64bf8 = nullptr;
    }
}
}   // namespace f4m_140a70c90

// @f4 0x140a70cc0
namespace f4m_140a70cc0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent* g_145a64c10;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSingleton::KillSDM()
{
    if (g_145a64c10) {
        g_145a64c10->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
        g_145a64c10 = nullptr;
    }
}
}   // namespace f4m_140a70cc0

// @f4 0x140a70cf0
namespace f4m_140a70cf0 {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective* g_145a64c18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSingleton::KillSDM()
{
    if (g_145a64c18) {
        g_145a64c18->~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
        g_145a64c18 = nullptr;
    }
}
}   // namespace f4m_140a70cf0

// @f4 0x140a70d20
namespace f4m_140a70d20 {
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
};

extern BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent* g_145a64be8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSingleton::KillSDM()
{
    if (g_145a64be8) {
        g_145a64be8->~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
        g_145a64be8 = nullptr;
    }
}
}   // namespace f4m_140a70d20

// @f4 0x140a70d50
namespace f4m_140a70d50 {
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent* g_145a64c38;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSingleton::KillSDM()
{
    if (g_145a64c38) {
        g_145a64c38->~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
        g_145a64c38 = nullptr;
    }
}
}   // namespace f4m_140a70d50

// @f4 0x140a70d80
namespace f4m_140a70d80 {
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent* g_145a64c30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSingleton::KillSDM()
{
    if (g_145a64c30) {
        g_145a64c30->~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
        g_145a64c30 = nullptr;
    }
}
}   // namespace f4m_140a70d80

// @f4 0x140a70db0
namespace f4m_140a70db0 {
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceHUDTutorialTextEvent* g_145a64c28;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDTutorialTextEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDTutorialTextEventSingleton::KillSDM()
{
    if (g_145a64c28) {
        g_145a64c28->~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
        g_145a64c28 = nullptr;
    }
}
}   // namespace f4m_140a70db0

// @f4 0x140a70de0
namespace f4m_140a70de0 {
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceShowingExperienceEvent* g_145a64c40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingExperienceEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingExperienceEventSingleton::KillSDM()
{
    if (g_145a64c40) {
        g_145a64c40->~BSTGlobalEvent_EventSourceShowingExperienceEvent();
        g_145a64c40 = nullptr;
    }
}
}   // namespace f4m_140a70de0

// @f4 0x140a70e10
namespace f4m_140a70e10 {
// BSTGlobalEvent::EventSource<HUDNotificationEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationEvent* g_145a64bf0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationEvent>>>>
struct BSTGlobalEvent_EventSourceHUDNotificationEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationEventSDMBase::KillSDM()
{
    if (g_145a64bf0) {
        g_145a64bf0->~BSTGlobalEvent_EventSourceHUDNotificationEvent();
        g_145a64bf0 = nullptr;
    }
}
}   // namespace f4m_140a70e10

// @f4 0x140a70e40
namespace f4m_140a70e40 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective* g_145a64c20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSDMBase::KillSDM()
{
    if (g_145a64c20) {
        g_145a64c20->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
        g_145a64c20 = nullptr;
    }
}
}   // namespace f4m_140a70e40

// @f4 0x140a70e70
namespace f4m_140a70e70 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent* g_145a64c08;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSDMBase::KillSDM()
{
    if (g_145a64c08) {
        g_145a64c08->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
        g_145a64c08 = nullptr;
    }
}
}   // namespace f4m_140a70e70

// @f4 0x140a70ea0
namespace f4m_140a70ea0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent* g_145a64c00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSDMBase::KillSDM()
{
    if (g_145a64c00) {
        g_145a64c00->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
        g_145a64c00 = nullptr;
    }
}
}   // namespace f4m_140a70ea0

// @f4 0x140a70ed0
namespace f4m_140a70ed0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent* g_145a64bf8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSDMBase::KillSDM()
{
    if (g_145a64bf8) {
        g_145a64bf8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
        g_145a64bf8 = nullptr;
    }
}
}   // namespace f4m_140a70ed0

// @f4 0x140a70f00
namespace f4m_140a70f00 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent* g_145a64c10;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSDMBase::KillSDM()
{
    if (g_145a64c10) {
        g_145a64c10->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
        g_145a64c10 = nullptr;
    }
}
}   // namespace f4m_140a70f00

// @f4 0x140a70f30
namespace f4m_140a70f30 {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective* g_145a64c18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>>>>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSDMBase::KillSDM()
{
    if (g_145a64c18) {
        g_145a64c18->~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
        g_145a64c18 = nullptr;
    }
}
}   // namespace f4m_140a70f30

// @f4 0x140a70f60
namespace f4m_140a70f60 {
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
};

extern BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent* g_145a64be8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSDMBase::KillSDM()
{
    if (g_145a64be8) {
        g_145a64be8->~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
        g_145a64be8 = nullptr;
    }
}
}   // namespace f4m_140a70f60

// @f4 0x140a70f90
namespace f4m_140a70f90 {
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent* g_145a64c38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSDMBase::KillSDM()
{
    if (g_145a64c38) {
        g_145a64c38->~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
        g_145a64c38 = nullptr;
    }
}
}   // namespace f4m_140a70f90

// @f4 0x140a70fc0
namespace f4m_140a70fc0 {
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent* g_145a64c30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSDMBase::KillSDM()
{
    if (g_145a64c30) {
        g_145a64c30->~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
        g_145a64c30 = nullptr;
    }
}
}   // namespace f4m_140a70fc0

// @f4 0x140a70ff0
namespace f4m_140a70ff0 {
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceHUDTutorialTextEvent* g_145a64c28;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>>>>
struct BSTGlobalEvent_EventSourceHUDTutorialTextEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDTutorialTextEventSDMBase::KillSDM()
{
    if (g_145a64c28) {
        g_145a64c28->~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
        g_145a64c28 = nullptr;
    }
}
}   // namespace f4m_140a70ff0
