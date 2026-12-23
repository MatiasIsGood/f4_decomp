// src/f4staging/f4blk_140dd0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140dd80a0
namespace f4m_140dd80a0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140dd3c80(void* object, PointerPair* pair);

uint32_t FUN_140dd80a0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140dd3c80(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140dd80a0

// @f4 0x140dd8150
namespace f4m_140dd8150 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140dd1fc0(void* object, PointerPair* pair);

uint32_t FUN_140dd8150(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140dd1fc0(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140dd8150

// @f4 0x140dd83e0
namespace f4m_140dd83e0 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct EntryLock140dd83e0 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140dd83e0* lock) throw();
void FUN_141b10bf0(EntryLock140dd83e0* lock) throw();

struct ReadLockGuard140dd83e0 {
    EntryLock140dd83e0* lock;
    ReadLockGuard140dd83e0(EntryLock140dd83e0* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd83e0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct Entry140dd83e0 {
    void* first;
    void* second;
};

struct EntryList140dd83e0 {
    uint8_t unk00[0x58];
    Entry140dd83e0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140dd83e0 lock;

    inline Entry140dd83e0* Begin() { return !count ? 0 : entries; }
    inline Entry140dd83e0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140dd83e0 {
    uint8_t unk00[0xf8];
    EntryList140dd83e0* list;
};

struct EntryVisitor140dd83e0;

bool FUN_1401a6c20(Entry140dd83e0* entry, void* filter) throw();
uint32_t FUN_140ca7130(EntryVisitor140dd83e0* visitor, Entry140dd83e0* entry, uint32_t index) throw();

class TESObjectREFR
{
public:
    uint8_t pad00[0xf8];
    EntryList140dd83e0* pInventoryList;

    template <class F> void ForEachEquippedItem(F& arFunctor) const;
};

namespace ActorUtils
{
    class ArmorRatingVisitorBase
    {
    public:
        uint8_t pad00[0x20];
    };

    class ArmorRatingVisitor : public ArmorRatingVisitorBase
    {
    public:
        uint8_t FoundArmorA[0x20];
    };
}

// src: PC_PDB_2019 0x140dd83e0
template <class F> void TESObjectREFR::ForEachEquippedItem(F& arFunctor) const
{
    EntryList140dd83e0* list = pInventoryList;
    if (!list)
        return;
    ReadLockGuard140dd83e0 guard(&list->lock);
    struct { Entry140dd83e0* p; } it;
    it.p = list->Begin();
    Entry140dd83e0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140ca7130((EntryVisitor140dd83e0*)&arFunctor, it.p, (uint32_t)-1) != 1)
                break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor&) const;
}   // namespace f4m_140dd83e0

// @f4 0x140dd8490
namespace f4m_140dd8490 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140dd8490 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140dd8490* lock) throw();
void FUN_141b10bf0(EntryLock140dd8490* lock) throw();

struct ReadLockGuard140dd8490 {
    EntryLock140dd8490* lock;
    ReadLockGuard140dd8490(EntryLock140dd8490* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd8490()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140dd8490 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140dd8490 {
    uint8_t unk00[0x58];
    Entry140dd8490* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140dd8490 lock;

    inline Entry140dd8490* Begin() { return !count ? 0 : entries; }
    inline Entry140dd8490* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140dd8490 {
    uint8_t unk00[0xf8];
    EntryList140dd8490* list;
};

struct EntryVisitor140dd8490;

bool FUN_1401a6c20(Entry140dd8490* entry, void* filter) throw();
uint32_t FUN_140de5c60(EntryVisitor140dd8490* visitor, Entry140dd8490* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140dd8490(EntryOwner140dd8490* owner, EntryVisitor140dd8490* visitor)
{
    EntryList140dd8490* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140dd8490 guard(&list->lock);
    struct { Entry140dd8490* p; } it;
    it.p = list->Begin();
    Entry140dd8490* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140de5c60(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140dd8490

// @f4 0x140dd8540
namespace f4m_140dd8540 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140dd8540 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140dd8540* lock) throw();
void FUN_141b10bf0(EntryLock140dd8540* lock) throw();

struct ReadLockGuard140dd8540 {
    EntryLock140dd8540* lock;
    ReadLockGuard140dd8540(EntryLock140dd8540* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd8540()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140dd8540 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140dd8540 {
    uint8_t unk00[0x58];
    Entry140dd8540* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140dd8540 lock;

    inline Entry140dd8540* Begin() { return !count ? 0 : entries; }
    inline Entry140dd8540* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140dd8540 {
    uint8_t unk00[0xf8];
    EntryList140dd8540* list;
};

struct EntryVisitor140dd8540;

bool FUN_1401a6c20(Entry140dd8540* entry, void* filter) throw();
uint32_t FUN_140de6400(EntryVisitor140dd8540* visitor, Entry140dd8540* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140dd8540(EntryOwner140dd8540* owner, EntryVisitor140dd8540* visitor)
{
    EntryList140dd8540* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140dd8540 guard(&list->lock);
    struct { Entry140dd8540* p; } it;
    it.p = list->Begin();
    Entry140dd8540* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140de6400(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140dd8540

// @f4 0x140dd85f0
namespace f4m_140dd85f0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd6f10(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd85f0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd6f10(process, 0x2b, &slot);
}
}   // namespace f4m_140dd85f0

// @f4 0x140dd8610
namespace f4m_140dd8610 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7b00(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8610(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7b00(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8610

// @f4 0x140dd8630
namespace f4m_140dd8630 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7fb0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8630(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7fb0(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8630

// @f4 0x140dd8650
namespace f4m_140dd8650 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd6e50(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8650(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd6e50(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8650

// @f4 0x140dd8670
namespace f4m_140dd8670 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7c00(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8670(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7c00(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8670

// @f4 0x140dd8690
namespace f4m_140dd8690 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140dd8690 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140dd2680(void*, void**);

int FUN_140dd8690(Rel140dd8690* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140dd8690* obj = (Rel140dd8690*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140dd2680(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140dd8690

// @f4 0x140dd8730
namespace f4m_140dd8730 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd82f0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8730(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd82f0(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8730

// @f4 0x140dd8750
namespace f4m_140dd8750 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7620(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8750(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7620(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8750

// @f4 0x140dd8770
namespace f4m_140dd8770 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140dd8770 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140dd1fc0(void*, void**);

int FUN_140dd8770(Rel140dd8770* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140dd8770* obj = (Rel140dd8770*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140dd1fc0(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140dd8770

// @f4 0x140dd8810
namespace f4m_140dd8810 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7880(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8810(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7880(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8810

// @f4 0x140dd8830
namespace f4m_140dd8830 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140dd8830 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140dd3100(void*, void**);

int FUN_140dd8830(Rel140dd8830* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140dd8830* obj = (Rel140dd8830*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140dd3100(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140dd8830

// @f4 0x140dd88d0
namespace f4m_140dd88d0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7710(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd88d0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7710(process, 0x2b, &slot);
}
}   // namespace f4m_140dd88d0

// @f4 0x140dd88f0
namespace f4m_140dd88f0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7e20(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd88f0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7e20(process, 0x2b, &slot);
}
}   // namespace f4m_140dd88f0

// @f4 0x140dd8910
namespace f4m_140dd8910 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140dd8910 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140dd3030(void*, void**);

int FUN_140dd8910(Rel140dd8910* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140dd8910* obj = (Rel140dd8910*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140dd3030(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140dd8910

// @f4 0x140dd89b0
namespace f4m_140dd89b0 {
void FUN_140dd6d70(void* owner, uint8_t eventType, void** eventData);

void FUN_140dd89b0(void* owner, void* eventData)
{
    void* data = eventData;
    FUN_140dd6d70(owner, 0x2b, &data);
}
}   // namespace f4m_140dd89b0

// @f4 0x140dd89d0
namespace f4m_140dd89d0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

// Holds a spin lock (when there is one) for the scope; the release clears the owner on the last level.
struct OptionalSpinLockGuard
{
    explicit OptionalSpinLockGuard(BSSpinLock* l) : lock(l)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }
    ~OptionalSpinLockGuard()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct EntryOwner;
struct EntryContainer;
struct EntryKey;

// Match criteria handed to the container's visit.
struct EntryMatcher
{
    const uint8_t* type;
    EntryKey* const* key;
};

BSSpinLock* FUN_140e7ace0(EntryOwner* owner) throw();
EntryContainer* FUN_140e7ad00(EntryOwner* owner) throw();
uint32_t FUN_140dd3c80(EntryContainer* container, EntryMatcher* matcher) throw();

// Under the owner's lock, visits its entries with type 0x2b and the given key; 1 when there are none.
uint32_t FUN_140dd89d0(EntryOwner* owner, EntryKey* key)
{
    EntryKey* target = key;
    uint8_t type = 0x2b;
    OptionalSpinLockGuard guard(FUN_140e7ace0(owner));
    EntryContainer* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        EntryMatcher matcher = { &type, &target };
        result = FUN_140dd3c80(container, &matcher);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_140dd89d0

// @f4 0x140dd8a70
namespace f4m_140dd8a70 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7a10(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8a70(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7a10(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8a70

// @f4 0x140dd8a90
namespace f4m_140dd8a90 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7280(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8a90(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7280(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8a90

// @f4 0x140dd8ab0
namespace f4m_140dd8ab0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd6c90(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8ab0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd6c90(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8ab0

// @f4 0x140dd8ad0
namespace f4m_140dd8ad0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7100(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8ad0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7100(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8ad0

// @f4 0x140dd8af0
namespace f4m_140dd8af0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140dd7000(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140dd8af0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140dd7000(process, 0x2b, &slot);
}
}   // namespace f4m_140dd8af0

// @f4 0x140dd8b10
namespace f4m_140dd8b10 {
// Typed setter: forwards the value by address under key 0x2B.

struct KeyedStore
{
	void* FUN_140dd7d30(uint8_t a_key, const void* a_value);
	void* FUN_140dd8b10(void* a_value);
};

void* KeyedStore::FUN_140dd8b10(void* a_value)
{
	void* value = a_value;
	return FUN_140dd7d30(0x2B, &value);
}
}   // namespace f4m_140dd8b10

// @f4 0x140dd8b30
namespace f4m_140dd8b30 {
class TESObjectREFR;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->bits = 0; }
    
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReferenceHandle() const throw();
};

struct HandleRefObject_140dd8b30
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_140dd8b30
{
    char pad00[0x14];
    uint32_t formID;                  // 0x14
    char pad18[8];
    HandleRefObject_140dd8b30 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_140dd8b30* ptr;
};

extern uint32_t DAT_1438cce04;
void FUN_14000ab60(const uint32_t* handle, SmartPtr_14000ac90* out) throw();

struct ListNode_140dd8b30
{
    char pad00[0x10];
    ListNode_140dd8b30* next;         // 0x10
    ExtraDataList* list;              // 0x18
};

struct Query_140dd8b30
{
    char pad00[8];
    uint32_t id;                      // 0x08
    uint8_t found;                    // 0x0c
};

struct Owner_140dd8b30
{
    char pad00[8];
    ListNode_140dd8b30* head;         // 0x08

    int FUN_140dd8b30(Query_140dd8b30* query);
};

int Owner_140dd8b30::FUN_140dd8b30(Query_140dd8b30* query)
{
    int result = 1;
    ListNode_140dd8b30* node = head;
    do
    {
        if (!node)
            break;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = node->list->GetOriginalReferenceHandle();
        if (handle.bits != DAT_1438cce04)
        {
            SmartPtr_14000ac90 sp;
            sp.ptr = 0;
            FUN_14000ab60(&handle.bits, &sp);
            TESObjectREFR_140dd8b30* refr = sp.ptr;
            if (refr)
            {
                if (refr->formID == query->id)
                    query->found = 1;
                HandleRefObject_140dd8b30* o = &refr->handleRefObject;
                if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                    o->DeleteThis();
            }
        }
        node = node->next;
        result = query->found == 0;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140dd8b30

// @f4 0x140dd8be0
namespace f4m_140dd8be0 {
struct Form;
struct ReferenceVisitor;

uint32_t FUN_140de61a0(ReferenceVisitor* visitor, Form* entry);

struct FormArray
{
    Form** entries;
    size_t capacity;
    uint32_t count;

    Form** GetIterator(uint32_t index) const
    {
        Form** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct CellFormLists
{
    uint8_t cellState[0x68];
    FormArray lists[1];
};

void FUN_140dd8be0(const CellFormLists* cell, int32_t category, ReferenceVisitor* visitor)
{
    const FormArray& list = cell->lists[category];
    Form** current = list.GetIterator(0);
    Form** end = list.GetIterator(list.count);
    while (current != end)
    {
        Form* entry = *current;
        if (entry && FUN_140de61a0(visitor, entry) == 0)
        {
            break;
        }
        ++current;
    }
}
}   // namespace f4m_140dd8be0

// @f4 0x140dd8c50
namespace f4m_140dd8c50 {
enum ENUM_FORM_ID
{
};

class TESForm
{
public:
	char pad000[0x16c];
	unsigned int uiFlags;
	bool IsExcluded() const { return ((uiFlags >> 1) & 1) != 0; }
	int iTypeValue;
};

class FormVisitor
{
public:
	virtual void V00();
	virtual void Visit(TESForm* apForm);
};

class VisitorOwner
{
public:
	char pad00[0x58];
	FormVisitor Visitor;
};

template <class T> struct BSTArray
{
	typedef T* iterator;
	iterator begin() { return !size ? 0 : data; }
	iterator end() { return !size ? 0 : data + size; }

	T* data;
	unsigned int capacity;
	unsigned int pad0c;
	unsigned int size;
};

// The lambda from Actor.cpp: visits each form whose value matches the wanted one (10 matches all) unless flagged.
struct ActorFormLambda
{
	void operator()(TESForm* apForm) const
	{
		if (apForm && (*piWanted == 10 || apForm->iTypeValue == *piWanted) && !apForm->IsExcluded())
			(*ppOwner)->Visitor.Visit(apForm);
	}

	const int* piWanted;
	VisitorOwner** ppOwner;
};

class TESDataHandler
{
public:
	template <class F> void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
	{
		for (auto& pForm : pFormArrayA[aeType])
			arFunc(pForm);
	}

	char pad00[0x68];
	BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140dd8c50 (Game/AI/Actor.cpp)
template void TESDataHandler::ForEachFormOfType<ActorFormLambda>(ENUM_FORM_ID aeType, const ActorFormLambda& arFunc);
}   // namespace f4m_140dd8c50

// @f4 0x140dd8cf0
namespace f4m_140dd8cf0 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int FUN_140dc8150(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_140dd8cf0(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_140dc8150(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140dd8cf0

// @f4 0x140dd8d90
namespace f4m_140dd8d90 {
// FUN_140dd8d90: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (FUN_140dc81e0), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t FUN_140dc81e0(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void FUN_140dd8d90(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::FUN_140dd8d90(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.FUN_140dc81e0(it.entry->key, it.entry->value);
}
}   // namespace f4m_140dd8d90

// @f4 0x140dd8e40
namespace f4m_140dd8e40 {
extern "C" uint32_t FUN_140de65a0(void* visitor, uint64_t key, uint64_t val);

struct _140dd8e40_Entry {
    uint64_t key;
    uint64_t val;
    _140dd8e40_Entry* next;
};

struct _140dd8e40_Iter {
    _140dd8e40_Entry* cur;
    _140dd8e40_Entry* end;

    _140dd8e40_Iter(_140dd8e40_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140dd8e40_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140dd8e40_Entry* entries;

    _140dd8e40_Iter Begin() const {
        return _140dd8e40_Iter(entries, cap);
    }

    _140dd8e40_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140dd8e40_TraverseEntries(_140dd8e40_Table* table, void* visitor) {
    _140dd8e40_Iter it = table->Begin();
    _140dd8e40_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_140de65a0(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140dd8e40

// @f4 0x140dd8f50
namespace f4m_140dd8f50 {
void* FUN_1403f74d0(void* self);
void FUN_140dd2280(void* object, void* argument);

void FUN_140dd8f50(void* self, void* argument)
{
    void* object = FUN_1403f74d0(self);
    if (object)
        FUN_140dd2280(object, argument);
}
}   // namespace f4m_140dd8f50

// @f4 0x140dd8f80
namespace f4m_140dd8f80 {
void* FUN_1403f74d0(void* self);
void FUN_140dd34d0(void* target, void* arg);

void FUN_140dd8f80(void* self, void* arg)
{
    void* target = FUN_1403f74d0(self);
    if (target)
        FUN_140dd34d0(target, arg);
}
}   // namespace f4m_140dd8f80
