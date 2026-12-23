// src/f4staging/f4blk_141880000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141884740
namespace f4m_141884740 {
class hkContext;

// Havok array header: data, size, capacity and flags.
struct hkArrayHeader {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void FUN_141884a70(hkContext* context, hkArrayHeader* first, hkArrayHeader* second);

struct hkTimedArrays {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float time;       // +0x28
    uint32_t unk2C;
    hkArrayHeader first;   // +0x30
    hkArrayHeader second;  // +0x40

    void FUN_141884740(hkContext* context, float newTime);
};

// Sets the time and clears the counter; at time zero both arrays are handed to the context.
void hkTimedArrays::FUN_141884740(hkContext* context, float newTime) {
    time = newTime;
    unk2C = 0;
    if (newTime == 0.0f)
        FUN_141884a70(context, &first, &second);
}
}   // namespace f4m_141884740
