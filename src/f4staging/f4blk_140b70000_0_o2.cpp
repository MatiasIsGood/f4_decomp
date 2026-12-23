// src/f4staging/f4blk_140b70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b70360
namespace f4m_140b70360 {
void* FUN_1414813f0();
void FUN_140b6f470();
void FUN_14292c700(void* object);

struct Object
{
    uint8_t unknown000[0xa8];
    void* handler;
};

void FUN_140b70360()
{
    Object* first = static_cast<Object*>(FUN_1414813f0());
    first->handler = FUN_140b6f470;
    Object* second = static_cast<Object*>(FUN_1414813f0());
    FUN_14292c700(second);
}
}   // namespace f4m_140b70360
