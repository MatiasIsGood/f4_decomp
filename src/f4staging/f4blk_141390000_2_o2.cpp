// src/f4staging/f4blk_141390000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141392f80
namespace f4m_141392f80 {
// src: modding community (TESForm_141392f80, formType at 0x1A)
struct TESForm_141392f80
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_141392f80* const& form);

struct FormTypeFilter_141392f80
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_141392f80(const FormTypeFilter_141392f80* filter, TESForm_141392f80* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141392f80

// @f4 0x141392fc0
namespace f4m_141392fc0 {
void FUN_1400115b0(void* apArg1);

int FUN_141392fc0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141392fc0
