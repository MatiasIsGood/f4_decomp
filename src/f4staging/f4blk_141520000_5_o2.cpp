// src/f4staging/f4blk_141520000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1415251b0
namespace f4m_1415251b0 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void FUN_141529370(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void FUN_141524e70(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void FUN_1415251b0(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        FUN_141529370(object, source, count, context, value, index, flags, mode, data);
    else
        FUN_141524e70(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_1415251b0
