// src/f4staging/f4blk_141af0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141afef00
namespace f4m_141afef00 {
extern "C" void* FUN_141b037f0(uint32_t id);
extern "C" void* FUN_141b006a0(void* self);

struct Cls_141afef00 {
    uint8_t unk00[8];
};

extern "C" int FUN_141afef00(Cls_141afef00* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(arg);
    uint32_t id = reinterpret_cast<uint32_t(*)(void*)>(vtbl[1])(arg);
    void* obj = FUN_141b037f0(id);
    if (obj != nullptr) {
        void** objVtbl = *reinterpret_cast<void***>(obj);
        int a = reinterpret_cast<int(*)(void*)>(objVtbl[0xf])(obj);
        void** argVtbl = *reinterpret_cast<void***>(arg);
        int b = reinterpret_cast<int(*)(void*)>(argVtbl[1])(arg);
        if (a == b) {
            void** objVtbl2 = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(objVtbl2[0x12])(obj, arg);
        }
        void* slot = FUN_141b006a0(*reinterpret_cast<void**>(self));
        if (slot != nullptr) {
            *reinterpret_cast<void**>(slot) = obj;
        }
    }
    return 1;
}
}   // namespace f4m_141afef00

// @f4 0x141afefb0
namespace f4m_141afefb0 {
class DispatchInterface141afefb0_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142e0a068[];

uint64_t FUN_141afefb0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e0a068);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141afefb0_1d*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_141afefb0
