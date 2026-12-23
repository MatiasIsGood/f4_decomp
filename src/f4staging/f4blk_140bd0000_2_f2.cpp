// src/f4staging/f4blk_140bd0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bd2c60
namespace f4m_140bd2c60 {
extern int32_t DAT_145a66d78;
extern void* DAT_145a66d70;
extern uint8_t DAT_142bcb9e0;
extern char DAT_142cde5c0;
extern float DAT_143731be8;

void FUN_141b41d40(void* target, const char* text);
void FUN_142936bcc(void* object);

struct ActionState_140bd2c60
{
    void* unk00;                   
    void* unk08;                   
    void* unk10;                   
    void* unk18;                   
    void* unk20;                   
    void* actionName;              
    float unk30;                   
    float unk34;                   
    float unk38;                   
    float unk3c;                   
};

bool FUN_140bd2c60(ActionState_140bd2c60* state)
{
    if ((DAT_145a66d78 & 1) == 0)
    {
        DAT_145a66d78 |= 1;
        FUN_141b41d40(&DAT_145a66d70, &DAT_142cde5c0);
        FUN_142936bcc(&DAT_142bcb9e0);
    }

    if (state->actionName == DAT_145a66d70)
    {
        if (state->unk38 != 0.0f)
        {
            if (DAT_143731be8 <= state->unk3c)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140bd2c60
