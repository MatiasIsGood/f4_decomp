// src/f4staging/f4blk_141fd0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141fde1a0
namespace f4m_141fde1a0 {
class Allocator_141fde1a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141fde1a0 DAT_14382a4d0;

struct TempBuffer_141fde1a0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141f06980(void* self, TempBuffer_141fde1a0* buffer);
void* FUN_141fddc70(void* self, TempBuffer_141fde1a0* buffer);

void* FUN_141fde1a0(void* self)
{
    TempBuffer_141fde1a0 buffer;
    buffer.data = 0;
    buffer.unk08 = 0;
    buffer.count = static_cast<int32_t>(0x80000000u);

    FUN_141f06980(self, &buffer);
    void* result = FUN_141fddc70(self, &buffer);

    int32_t count = buffer.count;
    buffer.unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_141fde1a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer.data, bytes);
    }
    return result;
}
}   // namespace f4m_141fde1a0
