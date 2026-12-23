// src/f4staging/f4blk_1420b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b89e0
namespace f4m_1420b89e0 {
struct Value1420b89e0_1420b89e0
{
    uint32_t kind;                        
    uint32_t* counter;                    
    void* unk10;                          
    void* unk18;                          
};

struct Array1420b89e0_1420b89e0
{
    Value1420b89e0_1420b89e0* data;                 
    uint64_t size;                        
    void* unk10;                          
    void* unk18;                          
};

struct State1420b89e0_1420b89e0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    Array1420b89e0_1420b89e0 array18;               
    Array1420b89e0_1420b89e0 array38;               
    Array1420b89e0_1420b89e0 array58;               
};

struct Target1420b89e0_1420b89e0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint32_t counter18;                   
    uint32_t unk1c;                       
    uint32_t refCount20;                  
};

struct CheckResult1420b89e0_1420b89e0
{
    uint8_t status;                       
};

void FUN_1420cbf50(void* array, uint64_t source, uint64_t count);

CheckResult1420b89e0_1420b89e0* FUN_1420b8bb0(void* context, bool* checkSize, uint64_t index,
                                    State1420b89e0_1420b89e0* stateA, State1420b89e0_1420b89e0* stateB, int mergeSet);

// src: PC_PDB_2019 0x1420b89e0
bool* FUN_1420b89e0(void* context, bool* result, State1420b89e0_1420b89e0* stateA,
                    State1420b89e0_1420b89e0* stateB, bool checkSize, int mergeSet)
{
    uint64_t index = 0;

    Array1420b89e0_1420b89e0* first = 0;
    switch (mergeSet)
    {
    case 0: first = &stateA->array38; break;
    case 1: first = &stateA->array58; break;
    case 2: first = &stateA->array18; break;
    }

    Array1420b89e0_1420b89e0* second = 0;
    switch (mergeSet)
    {
    case 0: second = &stateB->array38; break;
    case 1: second = &stateB->array58; break;
    case 2: second = &stateB->array18; break;
    }

    if (checkSize && first->size != second->size)
    {
        *result = false;
        return result;
    }

    while (index < second->size)
    {
        if (index >= first->size)
        {
            Value1420b89e0_1420b89e0& value = second->data[index];
            FUN_1420cbf50(first, reinterpret_cast<uint64_t>(first->unk18), first->size + 1);
            Value1420b89e0_1420b89e0* slot = &first->data[first->size - 1];
            if (slot)
            {
                slot->kind = value.kind;
                slot->counter = value.counter;
                slot->unk10 = value.unk10;
                slot->unk18 = value.unk18;
                int32_t type = (int32_t)(value.kind & 0x1f);
                if (type > 9)
                {
                    if (((uint8_t)(value.kind >> 9) & 1) != 0)
                    {
                        ++*value.counter;
                    }
                    else
                    {
                        if (type != 10)
                        {
                            if (type > 10)
                            {
                                if (type > 15)
                                {
                                    if (type <= 17)
                                    {
                                        Target1420b89e0_1420b89e0* target = (Target1420b89e0_1420b89e0*)value.unk18;
                                        if (target)
                                        {
                                            uint32_t updatedCount = (target->refCount20 + 1) & 0x8fbfffff;
                                            target->refCount20 = updatedCount;
                                        }
                                    }
                                }
                                else
                                {
                                    Target1420b89e0_1420b89e0* target = (Target1420b89e0_1420b89e0*)value.unk10;
                                    if (target)
                                    {
                                        uint32_t updatedCount = (target->refCount20 + 1) & 0x8fbfffff;
                                        target->refCount20 = updatedCount;
                                    }
                                }
                            }
                        }
                        else
                        {
                            ++((Target1420b89e0_1420b89e0*)value.unk10)->counter18;
                        }
                    }
                }
            }
        }
        else
        {
            CheckResult1420b89e0_1420b89e0* check = FUN_1420b8bb0(context, &checkSize, index, stateA, stateB, mergeSet);
            if (check->status == 0)
            {
                *result = false;
                return result;
            }
        }
        ++index;
    }

    *result = true;
    return result;
}
}   // namespace f4m_1420b89e0
