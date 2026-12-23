// src/f4staging/f4blk_1401c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401c08e0
namespace f4m_1401c08e0 {
struct SlotHolder_1401c08e0
{
    uint8_t unk0000[0xb40];   
    void* slot0;              
    uint8_t unk0b48[0x50];    
    void* slot1;              
    uint8_t unk0ba0[0x50];    
    void* slot2;              
    uint8_t unk0bf8[0x50];    
    void* slot3;              
    uint8_t unk0c50[0x50];    
    void* slot4;              
    uint8_t unk0ca8[0x50];    
    void* slot5;              
    uint8_t unk0d00[0x50];    
    void* slot6;              
    uint8_t unk0d58[0x50];    
    void* slot7;              
};

uint8_t FUN_1401c08e0(SlotHolder_1401c08e0* holder)
{
    uint8_t count = 0;
    if (holder->slot0 != 0)
        count = 1;
    if (holder->slot1 != 0)
        ++count;
    if (holder->slot2 != 0)
        ++count;
    if (holder->slot3 != 0)
        ++count;
    if (holder->slot4 != 0)
        ++count;
    if (holder->slot5 != 0)
        ++count;
    if (holder->slot6 != 0)
        ++count;
    if (holder->slot7 != 0)
        ++count;
    return count;
}
}   // namespace f4m_1401c08e0

// @f4 0x1401c0ce0
namespace f4m_1401c0ce0 {
extern "C" {
    extern uint8_t DAT_1459d6ee1;
    extern void FUN_1401bdf50(void* rcx, void* rdx, uint8_t r8);
}

extern "C" void FUN_1401c0ce0(void* rcx)
{
    if (DAT_1459d6ee1 == 0)
    {
        uint8_t* arg_rdx = (uint8_t*)rcx + 0xdd0;
        FUN_1401bdf50(rcx, arg_rdx, 1);
    }
}
}   // namespace f4m_1401c0ce0
