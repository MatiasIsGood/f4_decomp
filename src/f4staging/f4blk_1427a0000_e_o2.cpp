// src/f4staging/f4blk_1427a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427ae2d0
namespace f4m_1427ae2d0 {
struct FUN_1427ae2d0_Object;
bool FUN_141b50580(FUN_1427ae2d0_Object* object);

// Reasoned: FUN_141b50580 of the object at 0x48, or false.
struct FUN_1427ae2d0_Owner
{
    bool FUN_1427ae2d0() const;

    uint8_t               unk00[0x48];
    FUN_1427ae2d0_Object* object; // 0x48
};

bool FUN_1427ae2d0_Owner::FUN_1427ae2d0() const
{
    return object ? FUN_141b50580(object) : false;
}
}   // namespace f4m_1427ae2d0
