// src/f4staging/f4blk_142670000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14267ea30
namespace f4m_14267ea30 {
extern "C" {
extern int DAT_1438bb3c0;
extern int DAT_1438bb3c8;

void* FUN_14264bc40(void* source);
void FUN_1425f9ac0(uint8_t* destination, void* source);
void FUN_14267d660(void* owner, void* info, void** data);
}

struct LocalData_14267ea30
{
    uint8_t unk00[0x1b8];     
    uint64_t countA;          
    void* dataA;              
    uint8_t unk1c8[0x280];    
    uint64_t countB;          
    void* dataB;              
    uint8_t unk458[0x1e8];    
};

struct Owner_14267ea30
{
    uint8_t unk00[0x215c0];   
    void* source;             
};

void FUN_14267ea30(Owner_14267ea30* owner, int tag)
{
    LocalData_14267ea30 local;
    FUN_1425f9ac0(local.unk00, FUN_14264bc40(owner->source));

    switch (tag)
    {
    case 0x10:
        if (local.countA != 0)
        {
            void* data = &local.dataA;
            FUN_14267d660(owner, &DAT_1438bb3c8, &data);
        }
        break;
    case 0x12:
        if (local.countB > 0)
        {
            void* data = &local.dataB;
            FUN_14267d660(owner, &DAT_1438bb3c0, &data);
        }
        break;
    }
}
}   // namespace f4m_14267ea30
