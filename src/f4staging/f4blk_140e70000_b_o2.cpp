// src/f4staging/f4blk_140e70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e7b970
namespace f4m_140e7b970 {
struct FUN_140e7b970_Data
{
    uint8_t  unk000[0x494];
    uint16_t value; // 0x494
};

// Reasoned: updates the 16-bit value of the optional data at 0x8.
struct FUN_140e7b970_Owner
{
    void FUN_140e7b970(uint16_t v);

    uint8_t        unk00[0x8];
    FUN_140e7b970_Data* data; // 0x8
};

void FUN_140e7b970_Owner::FUN_140e7b970(uint16_t v)
{
    if (data)
        data->value = v;
}
}   // namespace f4m_140e7b970
