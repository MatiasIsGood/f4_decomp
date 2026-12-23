// src/f4staging/f4blk_141600000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1416080d0
namespace f4m_1416080d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Unk10_16080d0 {
    virtual void v0();
    virtual void v8();
};

struct Arg_16080d0 {
    uint8_t unk00[0x10];
    Unk10_16080d0* unk10;
};

struct Obj_16080d0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t size;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;
    uint8_t unkD0[8];
    uint32_t idx;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" void __fastcall FUN_141609550(Obj_16080d0* self);
extern "C" void __fastcall FUN_1416215a0(void* item, void* unk10);
extern "C" void __fastcall FUN_141620ec0(void* item, Arg_16080d0* arg);
extern "C" void __fastcall FUN_1416081f0(Obj_16080d0* self);

void __fastcall target_1416080d0(Obj_16080d0* self, Arg_16080d0* arg) {
    {
        LockGuard guard(&self->lock);
        FUN_141609550(self);
        FUN_1416215a0(self->at(self->idx), self->unk10);
    }
    if (arg->unk10) {
        arg->unk10->v8();
    }
    {
        LockGuard guard(&self->lock);
        if (self->idx < self->size && self->at(self->idx)) {
            FUN_141620ec0(self->at(self->idx), arg);
        }
    }
    FUN_1416081f0(self);
}
}   // namespace f4m_1416080d0

// @f4 0x141608550
namespace f4m_141608550 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

struct SpinLockScope
{
    BSSpinLock* lock;

    void Unlock()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

struct Listener
{
    virtual ~Listener();
    virtual void Unk01();
    virtual void Unk02();
};

struct ListenerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Listener** begin() { return size == 0 ? 0 : static_cast<Listener**>(data); }
    Listener** end() { return size == 0 ? 0 : static_cast<Listener**>(data) + size; }
};

struct Notifier
{
    uint8_t unk00[0x10];
    ListenerArray listeners;
    uint8_t unk28[0xa0];
    BSSpinLock lock;

    bool FUN_14160a6a0(void* item, bool force);
    bool FUN_141608550(void* item);
};

bool Notifier::FUN_141608550(void* item)
{
    BSSpinLock* spinLock = &lock;
    SpinLockScope scope = { spinLock };
    FUN_1400244d0(spinLock, 0);
    bool result = FUN_14160a6a0(item, false);
    for (Listener* listener : listeners)
        listener->Unk02();
    scope.Unlock();
    return result;
}
}   // namespace f4m_141608550

// @f4 0x141608610
namespace f4m_141608610 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141608610
{
    explicit BSAutoLock_141608610(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141608610() throw()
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

struct Map_141608610
{
    int FUN_14160a270(void* key, uint32_t a, void (*fn)()) throw();
};

void FUN_141609690() throw();

struct Container_141608610
{
    bool FUN_141608610(void* key);

    char pad00[0x10];
    Map_141608610 map;          // 0x10
    char pad11[0xc8 - 0x11];
    BSSpinLock lock;            // 0xc8
};

bool Container_141608610::FUN_141608610(void* key)
{
    BSAutoLock_141608610 guard(&lock);
    return map.FUN_14160a270(key, 0, FUN_141609690) != -1;
}
}   // namespace f4m_141608610

// @f4 0x141608a80
namespace f4m_141608a80 {
struct Record_141608a80
{
    unsigned __int64 field00, field08;
    unsigned __int64 member;
};
extern bool FUN_141609b20(Record_141608a80* context, void* const* object, bool enabled, void* member);

bool FUN_141608a80(Record_141608a80* context, void* const* object, bool enabled)
{
    return FUN_141609b20(context, object, enabled, &context->member);
}
}   // namespace f4m_141608a80

// @f4 0x141608c80
namespace f4m_141608c80 {
// src: REASONED searches for the key after clearing the tag bit on each stored value.
bool ContainsUntaggedKeyAt58(const uintptr_t* fields, const uintptr_t* key) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < static_cast<uint32_t>(fields[13]) && result == UINT32_MAX; ++i) {
        const uintptr_t* data = reinterpret_cast<const uintptr_t*>(fields[11]);
        if (*key == (data[static_cast<size_t>(i)] & ~uintptr_t(1))) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_141608c80

// @f4 0x141608ce0
namespace f4m_141608ce0 {
struct Record_141608ce0
{
    unsigned __int64 field00, field08;
    unsigned __int64 member;
};
extern bool FUN_14160b2c0(Record_141608ce0* context, void* const* object, void* member);

bool FUN_141608ce0(Record_141608ce0* context, void* const* object)
{
    return FUN_14160b2c0(context, object, &context->member);
}
}   // namespace f4m_141608ce0
