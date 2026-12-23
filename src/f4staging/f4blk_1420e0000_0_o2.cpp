// src/f4staging/f4blk_1420e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420e0cd0
namespace f4m_1420e0cd0 {
struct Entry_1420e0cd0
{
    uint32_t unk00;
    uint8_t unk04[28];
};

struct Holder_1420e0cd0
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Entry_1420e0cd0* items;
    uint64_t count;
};

void FUN_1420c2b00(void* target, int tag);
void FUN_1420dc620(Holder_1420e0cd0* holder);

void FUN_1420e0cd0(Holder_1420e0cd0* holder)
{
    FUN_1420c2b00(holder->unk00, 0x85);
    uint32_t flags = holder->items[holder->count - 1].unk00;
    if ((flags & 0x1F) != 0x0A)
        FUN_1420dc620(holder);
}
}   // namespace f4m_1420e0cd0
