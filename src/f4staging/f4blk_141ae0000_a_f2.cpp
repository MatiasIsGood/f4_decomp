// src/f4staging/f4blk_141ae0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aeaa10
namespace f4m_141aeaa10 {
extern float DAT_142c49180;
extern float DAT_142c5442c;
extern float DAT_142c4b7a8;
void FUN_141aef780(void* self);

struct Obj_141aeaa10 {
    char pad[0x98];
    uint32_t flags;
    char pad2[0x20];
    uint8_t value;
    bool IsBit7() const { return (flags >> 7) & 1; }
    void FUN_141aeaa10(float x);
};
void Obj_141aeaa10::FUN_141aeaa10(float x)
{
    float scale = DAT_142c4b7a8;
    float v = x > DAT_142c49180 ? DAT_142c49180 : (x < DAT_142c5442c ? DAT_142c5442c : x);
    value = (uint8_t)(int64_t)(v * scale);
    if (IsBit7()) {
        FUN_141aef780(this);
        flags |= 0x8000;
    }
}
}   // namespace f4m_141aeaa10
