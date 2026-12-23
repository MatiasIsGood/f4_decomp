// src/f4staging/f4blk_140e60000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x140e62470
namespace f4m_140e62470 {
extern "C" float FUN_141b12ec0();
extern "C" void FUN_1400269b0(void* self);

struct Vec3_140e62470 {
    float x;
    float y;
    float z;
};

extern "C" Vec3_140e62470* FUN_140e62470(Vec3_140e62470* self, const Vec3_140e62470* other, float a, float b, uint8_t flag)
{
    float x = FUN_141b12ec0();
    float y = FUN_141b12ec0();
    float z = 0.0f;
    if (flag != 0) {
        z = FUN_141b12ec0();
    }
    self->x = x;
    self->y = y;
    self->z = z;
    FUN_1400269b0(self);
    float r = FUN_141b12ec0();
    float sum = b + a;
    float s = r * sum;
    if (s < b) {
        s = b;
    }
    float sz = s * self->z + other->z;
    float sx = s * self->x + other->x;
    float sy = s * self->y + other->y;
    self->z = sz;
    self->x = sx;
    self->y = sy;
    return self;
}
}   // namespace f4m_140e62470

// @f4 0x140e626f0
namespace f4m_140e626f0 {
extern "C" void* FUN_14006b1f0();
extern "C" float FUN_140e6c7d0(void* self);
extern "C" float FUN_140e6c740(void* self);
extern "C" void FUN_141b12e50(float min, float max);

struct Cls_140e626f0 {
    uint8_t unk00[0x58];
    uint8_t unk58[0x3c0];
    void* unk_418;
};

struct Race_140e626f0 {
    uint8_t unk00[0x184];
    float unk_184;
};

extern "C" void FUN_140e626f0(Cls_140e626f0* self)
{
    void* a = FUN_14006b1f0();
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0xe8);
    void* b = FUN_14006b1f0();
    void* rbp = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0xf0);

    void** vtbl = *reinterpret_cast<void***>(self->unk58);
    float xmm7 = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(self->unk58, rdi);

    void** vtbl2 = *reinterpret_cast<void***>(self->unk58);
    float xmm6 = reinterpret_cast<float(*)(void*, void*)>(vtbl2[1])(self->unk58, rbp);

    __m128 zero = _mm_setzero_ps();

    if (xmm7 == reinterpret_cast<Race_140e626f0*>(rdi)->unk_184) {
        float v = FUN_140e6c7d0(self->unk_418);
        if (v != _mm_cvtss_f32(zero)) {
            xmm7 = v;
        }
    }

    if (xmm6 == reinterpret_cast<Race_140e626f0*>(rbp)->unk_184) {
        float v = FUN_140e6c740(self->unk_418);
        if (v != _mm_cvtss_f32(zero)) {
            xmm6 = v;
        }
    }

    FUN_141b12e50(xmm7, xmm6);
}
}   // namespace f4m_140e626f0
