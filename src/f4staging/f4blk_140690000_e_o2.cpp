// src/f4staging/f4blk_140690000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14069efc0
namespace f4m_14069efc0 {
extern uint32_t DAT_145a01634;
extern uint32_t DAT_145a01638;
extern bool     DAT_145a01630;

// A BSTArray: allocator then base.
struct Array_14069efc0
{
    void Free() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Object_14069efc0
{
    void FUN_14069efc0(); // clear

    uint8_t         unk000[0x420];
    Array_14069efc0 array; // 0x420
};

void Object_14069efc0::FUN_14069efc0()
{
    array.Free();
    DAT_145a01634 = 0;
    DAT_145a01638 = 0;
    DAT_145a01630 = false;
}
}   // namespace f4m_14069efc0
