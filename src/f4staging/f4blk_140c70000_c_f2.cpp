// src/f4staging/f4blk_140c70000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c7c190
namespace f4m_140c7c190 {
// Reasoned: whether forced (0x40) or the value (0x10) is within [0, limit (0x20)).
struct FUN_140c7c190_Object
{
    bool FUN_140c7c190() const;

    uint8_t unk00[0x10];
    float   value; // 0x10
    uint8_t unk14[0xc];
    float   limit; // 0x20
    uint8_t unk24[0x1c];
    bool    forced; // 0x40
};

bool FUN_140c7c190_Object::FUN_140c7c190() const
{
    return forced || (value >= 0.0f && value < limit);
}
}   // namespace f4m_140c7c190
