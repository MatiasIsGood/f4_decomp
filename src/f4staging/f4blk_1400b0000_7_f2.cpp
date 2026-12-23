// src/f4staging/f4blk_1400b0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400b7e30
namespace f4m_1400b7e30 {
struct ObjectReference;

struct Form
{
    const void* methods;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
};

extern ObjectReference* DAT_145aa4388;
bool FUN_140560d00(int32_t condition, ObjectReference* subject, float* result, ...);

bool FUN_1400b7e30(const Form* form)
{
    float conditionResult = 0.0f;
    FUN_140560d00(0x10, DAT_145aa4388, &conditionResult);
    return form->formId >= (conditionResult != 0.0f ? 2u : 1u);
}
}   // namespace f4m_1400b7e30
