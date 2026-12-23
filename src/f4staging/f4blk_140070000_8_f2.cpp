// src/f4staging/f4blk_140070000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140078ef0
namespace f4m_140078ef0 {
struct EntryFlags {
    uint8_t unk00[0x73];
    uint8_t flags;
};

struct WeightedEntry {
    uint8_t unk00[0x10];
    EntryFlags *owner;
    float value;
};

struct EntryList {
    uint8_t unk00[0x98];
    WeightedEntry **items;
    uint8_t unkA0[0x8];
    uint32_t count;
};

// Sums the weights of the entries whose owner does not have bit 0 set,
// then returns the floored whole part of the sum, never below 0.
float FUN_140078ef0(EntryList *list)
{
    float total = 0.0f;
    for (uint32_t i = 0; i < list->count; ++i) {
        WeightedEntry *entry = list->items[i];
        if ((entry->owner->flags & 1) == 0)
            total += entry->value;
    }
    if (total < 0.0f)
        return 0.0f;
    float whole = (float)(int32_t)total;
    float frac = total - whole;
    if (frac >= 0.0f)
        return whole;
    return whole - 1.0f;
}
}   // namespace f4m_140078ef0
