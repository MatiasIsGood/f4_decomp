// src/f4staging/f4blk_142050000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142051760
namespace f4m_142051760 {
extern uint8_t DAT_142eb4314;

void FUN_142122ec0(void* arg1, void* arg2);
void FUN_1421b5ae0(void* context, void* source);
void FUN_1421b9580(void* context, uint8_t* name);
void FUN_142052610(void* context, void* arg2);
void FUN_1421b7960(void* context);
void FUN_1421b6130(void* context);

struct Source_142051760
{
    uint32_t field0;
    uint32_t unk04;
    void* ptr;
    uint64_t unk10;
    uint64_t unk18;
};

struct Context_142051760
{
    uint8_t unk00[0x400];
};

void* FUN_142051760(void* arg1, void* arg2)
{
    FUN_142122ec0(arg1, arg2);

    Source_142051760 source;
    source.field0 = 0;
    source.ptr = arg1;

    Context_142051760 context;
    FUN_1421b5ae0(&context, &source);
    FUN_1421b9580(&context, &DAT_142eb4314);
    FUN_142052610(&context, arg2);
    FUN_1421b7960(&context);
    FUN_1421b6130(&context);

    return arg1;
}
}   // namespace f4m_142051760
