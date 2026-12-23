// src/f4staging/f4blk_142730000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x142731670
namespace f4m_142731670 {
struct Object_142731670 {
    char pad00[0x82bd];
    bool dirty;  // 82BD
};

// Sets the flag at +0x82bd and answers true.
bool FUN_142731670(Object_142731670* object)
{
    object->dirty = true;
    return true;
}
}   // namespace f4m_142731670

// @f4 0x142731680
namespace f4m_142731680 {
extern "C" void FUN_142731680(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[0x82BD] != 0) {
        void** vtbl = *reinterpret_cast<void***>(p + 0x18);
        typedef void (*Fn)(void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[7]);
        fn(p + 0x18);
        uint8_t* a = *reinterpret_cast<uint8_t**>(p + 0x98);
        *reinterpret_cast<uint64_t*>(a + 8) = 0;
        uint8_t* b = *reinterpret_cast<uint8_t**>(p + 0x98);
        *reinterpret_cast<uint64_t*>(b + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(p + 0xD0) = 0;
        p[0x82BD] = 0;
    }
}
}   // namespace f4m_142731680

// @f4 0x142731750
namespace f4m_142731750 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_142731750 {
    uint8_t unk00[0xc0];
    BSSpinLock lock;
    uint8_t unkc8[0x20];
    void* ptr_e8;
};

void FUN_142731750(Obj_142731750* self, void* val) {
    LockGuard guard(&self->lock);
    self->ptr_e8 = val;
}
}   // namespace f4m_142731750
