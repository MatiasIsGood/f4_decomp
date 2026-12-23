// src/f4staging/f4blk_141690000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141694540
namespace f4m_141694540 {
struct KeyArray_1416933e0;

struct Entry_141694540
{
    __m128 position;      
    __m128 rotation;      
    uint32_t flags;       
    uint32_t unk24;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint64_t unk38;       
};

struct EntryArray_141694540
{
    Entry_141694540* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*,KeyArray_1416933e0*,int);

void FUN_141694540(EntryArray_141694540* array, const Entry_141694540* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (KeyArray_1416933e0*)array, 0x40);

    Entry_141694540* slot = array->data + array->size;
    slot->position = entry->position;
    slot->rotation = entry->rotation;
    slot->flags = entry->flags;
    slot->unk30 = entry->unk30;

    ++array->size;
}
}   // namespace f4m_141694540
