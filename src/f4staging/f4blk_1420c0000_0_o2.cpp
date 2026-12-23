// src/f4staging/f4blk_1420c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420c01d0
namespace f4m_1420c01d0 {
struct State_1420c01d0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint8_t enabled; 
};

struct Element_1420c01d0
{
    void* unk00; 
};

struct Target_1420c01d0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    void* source; 
};

Element_1420c01d0** FUN_1420a9d40(void* source, Target_1420c01d0* target);
int FUN_1420bb4f0(State_1420c01d0* state, ptrdiff_t index, Target_1420c01d0* target);

bool FUN_1420c01d0(State_1420c01d0* state, Element_1420c01d0** slot, Target_1420c01d0* target, int* outCode)
{
    if (state->enabled)
    {
        Element_1420c01d0** holder = FUN_1420a9d40(target->source, target);
        Element_1420c01d0* base = *holder;
        ptrdiff_t index = *slot - base;
        int newIndex = FUN_1420bb4f0(state, index, target);
        if (newIndex < 0)
        {
            *outCode = 2;
            return true;
        }
        *slot = base + newIndex;
    }
    return false;
}
}   // namespace f4m_1420c01d0

// @f4 0x1420c0260
namespace f4m_1420c0260 {
// Empty stub: returns immediately without touching any state.
void FUN_1420c0260() {
}
}   // namespace f4m_1420c0260
