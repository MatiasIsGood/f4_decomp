// src/f4staging/f4blk_140550000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405581d0
namespace f4m_1405581d0 {
// The sub-object comparator.  src: traced callee
extern "C" bool FUN_1405582e0(void* a1, void* a2);

// The compared object.  src: reasoned name
struct CompareObject {
    uint32_t m_uField0;        // +0x00
    float m_fField4;           // +0x04
    uint8_t m_ucField8;        // +0x08
    uint8_t m_pad009[7];
    uint8_t m_subField10[0x10]; // +0x10
};

// Reports whether the objects differ.  src: reasoned name
bool FUN_1405581d0(CompareObject* self, CompareObject* other)
{
    if (!other)
        return true;

    if (self->m_ucField8 != other->m_ucField8)
        return true;
    if (self->m_uField0 != other->m_uField0)
        return true;
    if (self->m_fField4 != other->m_fField4)
        return true;

    return FUN_1405582e0(self->m_subField10, other->m_subField10) != 0;
}
}   // namespace f4m_1405581d0
