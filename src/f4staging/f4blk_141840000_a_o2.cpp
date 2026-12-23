// src/f4staging/f4blk_141840000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14184a960
namespace f4m_14184a960 {
struct HashSlot_14184a9c0;
struct HashTable_14184a9c0;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_14184a9c0*,void*,HashTable_14184a9c0*,int,int);

HashSlot* FUN_14184a960(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_14184a9c0*)slot, &DAT_14382a4d0, (HashTable_14184a9c0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14184a960

// @f4 0x14184a9c0
namespace f4m_14184a9c0 {
struct HashSlot_14184a9c0
{
    uint32_t value;
};

struct HashTable_14184a9c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7140(HashSlot_14184a9c0* slot, void* key, HashTable_14184a9c0* table, int capacity, int mode);

HashSlot_14184a9c0* FUN_14184a9c0(HashTable_14184a9c0* table, HashSlot_14184a9c0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, &DAT_14382a4d0, table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14184a9c0

// @f4 0x14184aa20
namespace f4m_14184aa20 {
void FUN_14184aa20()
{
}
}   // namespace f4m_14184aa20
