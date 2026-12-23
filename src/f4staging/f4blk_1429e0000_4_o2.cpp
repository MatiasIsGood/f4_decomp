// src/f4staging/f4blk_1429e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429e41c0
namespace f4m_1429e41c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* DAT_1458e1030;
extern __declspec(thread) int DAT_146a8c9c0;
extern float DAT_14371b690;
extern float DAT_1459dba70;
extern unsigned char DAT_14371b688[];
void FUN_1400240b0(float);
void FUN_142936bcc(void (*)());
void FUN_142b76450();

void FUN_1429e41c0()
{
    DAT_14371b690 = DAT_1459dba70;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0(DAT_1459dba70);
    DAT_1458e1030->vf1(DAT_14371b688);
    DAT_146a8c9c0 = value;
    FUN_142936bcc(FUN_142b76450);
}
}   // namespace f4m_1429e41c0
