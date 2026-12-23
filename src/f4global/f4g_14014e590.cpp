#include "f4_common.h"

// src: PC_PDB_2019 0x14014e590
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_1436d6758;
extern uint8_t DAT_1436cdee8;

void FUN_14014e890(void* output);
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_14014e450(void* item, void* sourceItem);
extern "C" void* FUN_142936c62(void* object, long unused, void* fromType, void* toType, long flags);

inline void* operator new[](size_t size, void* heap)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(heap, &DAT_1438cce00);
    return FUN_141b0efd0(heap, size, 0, false);
}

inline void* operator new(size_t size, void* heap)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(heap, &DAT_1438cce00);
    return FUN_141b0efd0(heap, size, 0, false);
}

struct Output_14014e590 {
    uint64_t unk00;
    void** items;
    uint32_t count;
};

struct Source_14014e590 {
    uint64_t unk00;
    void** sourceItems;
    uint32_t count;
};

struct Item_14014e590 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_14014e590(Output_14014e590* output, void* source)
{
    Source_14014e590* container = (Source_14014e590*)FUN_142936c62(
        source, 0, &DAT_1436cdee8, &DAT_1436d6758, 0);

    if (container == 0)
        return;

    FUN_14014e890(output);

    uint32_t count = container->count;
    if (count == 0)
        return;

    void** items = new ((void*)&DAT_1438cc980) void*[count];

    uint32_t destIndex = count - 1;
    for (uint32_t i = 0; i < count; ++i)
    {
        Item_14014e590* raw = new ((void*)&DAT_1438cc980) Item_14014e590;
        Item_14014e590* item;
        if (raw != 0)
        {
            raw->flags = 1;
            raw->unk08 = 0;
            raw->unk10 = 0;
            item = raw;
        }
        else
        {
            item = 0;
        }

        FUN_14014e450(item, container->sourceItems[i]);
        items[destIndex] = item;
        --destIndex;
    }

    output->items = items;
    output->count = count;
}
