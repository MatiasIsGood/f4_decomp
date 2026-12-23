// src/f4staging/f4blk_141b00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b01690
namespace f4m_141b01690 {
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* memory);

struct TaskBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* memory;
};

// FUN_141b01690: frees the COM task memory block and clears the pointer.  src: reasoned name (placeholder kept)
void FUN_141b01690(TaskBuffer* self)
{
    if (self->memory) {
        CoTaskMemFree(self->memory);
        self->memory = 0;
    }
}
}   // namespace f4m_141b01690
