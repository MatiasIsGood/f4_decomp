// src/f4staging/f4blk_142730000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142733050
namespace f4m_142733050 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock until the scope ends.
struct Locker_142733050
{
    Locker_142733050(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, NULL); }
    ~Locker_142733050()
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

namespace BSScript
{
namespace Internal
{
// src: RTTI
class VirtualMachine
{
public:
    bool FUN_142733050(void* a, void* b);
    bool FUN_142741a90(void* a, void* b) throw();

    uint8_t    unk00[0xC0];
    BSSpinLock lock; // 0xC0
};
}
}

// Virtual slot 19: runs the request in memory context 0x12 under the machine's lock.
bool BSScript::Internal::VirtualMachine::FUN_142733050(void* a, void* b)
{
    MemoryContextScope context(0x12);
    Locker_142733050 locker(&lock);
    return FUN_142741a90(a, b);
}
}   // namespace f4m_142733050

// @f4 0x1427333b0
namespace f4m_1427333b0 {
class Handler_1427333b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accept(void* item, void* reserved, void* value);  // slot 9
};
struct Object_1427333b0 {
    char pad00[0x10];
    Handler_1427333b0 handler;  // 10
};
void FUN_142742870(Object_1427333b0* object, void* value);

// Offers the item to the handler at +0x10 (slot 9); when accepted, records the value (FUN_142742870).
bool FUN_1427333b0(Object_1427333b0* object, void* item, void* value)
{
    bool accepted = object->handler.Accept(item, 0, value);
    if (accepted) {
        FUN_142742870(object, value);
    }
    return accepted;
}
}   // namespace f4m_1427333b0

// @f4 0x142733410
namespace f4m_142733410 {
struct Inner {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual bool Check(void* ctx, uint32_t n);
    virtual bool Run(void* a, void* b, int c, bool d);
};

struct Info {
    uint8_t pad0[0xc];
    uint32_t hi;
    uint32_t lo;
};

struct RefObj {
    virtual void Destroy(int flag);
    uint32_t refCount;
    uint32_t padding;
    Inner inner;
};

bool FUN_142733410(RefObj* obj, void* unused, Info* info, void* arg)
{
    if (obj) {
        _InterlockedIncrement((long*)&obj->refCount);
    }
    bool result;
    Inner* in = &obj->inner;
    if (in->Check(unused, info->hi - info->lo) && in->Run(arg, info, 0, true)) {
        result = true;
    } else {
        result = false;
    }
    if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
        obj->Destroy(1);
    }
    return result;
}
}   // namespace f4m_142733410

// @f4 0x1427337e0
namespace f4m_1427337e0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_1427337e0
{
    explicit BSAutoLock_1427337e0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_1427337e0() throw()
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

struct Variant_1427337e0
{
    union
    {
        uint64_t raw;
        uint32_t type;
    };
};

namespace BSScript
{
namespace Internal
{

// src: RTTI (class name)
class VirtualMachine
{
public:
    bool FUN_142742f40(Variant_1427337e0* value, uint32_t arg, void* extra) throw();
    bool FUN_1427337e0(Variant_1427337e0* value, uint32_t arg, void* extra);

    char pad00[0xbe80];
    BSSpinLock lock;            // 0xbe80
};

// Virtual slot 25: normalizes the variant's type tag under the lock, then forwards it.
bool VirtualMachine::FUN_1427337e0(Variant_1427337e0* value, uint32_t arg, void* extra)
{
    BSAutoLock_1427337e0 guard(&lock);
    Variant_1427337e0 local;
    local.raw = value->raw;
    uint32_t type = local.type;
    if (type - 0xb <= 6 || (type >= 0x12 && (type & 1)))
    {
        if (type >= 0x12)
            local.raw &= ~1ULL;
        else
        {
            if (type - 0xb <= 6)
                type -= 10;
            local.type = type;
        }
    }
    return FUN_142742f40(&local, arg, extra);
}

}
}
}   // namespace f4m_1427337e0

// @f4 0x142733b00
namespace f4m_142733b00 {
class Object_142733b00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void* Call(void* a, void* none, void* b, bool flag);  // slot 28
};

// Forwards to slot 28 with a null second argument.
void* FUN_142733b00(Object_142733b00* object, void* a, void* b, bool flag)
{
    return object->Call(a, 0, b, flag);
}
}   // namespace f4m_142733b00
