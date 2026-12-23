// src/f4staging/f4blk_140e30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140e36080
namespace f4m_140e36080 {
void FUN_140e36080(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value3 + 0xe8) = value2;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        *reinterpret_cast<uint32_t*>(value3 + 0xec) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(value3 + 0xf0) = value7;
    }
}
}   // namespace f4m_140e36080

// @f4 0x140e360b0
namespace f4m_140e360b0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" uint64_t FUN_140e360b0(TargetStruct* self)
{
    if (self->unk10 != 0)
    {
        return self->unk08 + 0xe8;
    }

    return 0;
}
}   // namespace f4m_140e360b0

// @f4 0x140e368f0
namespace f4m_140e368f0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e368f0(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x584] = v; }
}   // namespace f4m_140e368f0
