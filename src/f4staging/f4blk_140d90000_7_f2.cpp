// src/f4staging/f4blk_140d90000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x140d97b90
namespace f4m_140d97b90 {
extern "C" bool FUN_140024370(void* self);
extern "C" float FUN_140dc3f20(void* self);
extern "C" float FUN_140663da0(void* self, float a, int b);
extern "C" float FUN_1403f8540(void* self);

struct Cls_140d97b90 {
    uint8_t unk00[0x58];
    uint8_t unk58[0x354];
    float unk3ac;
};

extern "C" float FUN_140d97b90(Cls_140d97b90* self)
{
    float xmm1;
    if (FUN_140024370(self)) {
        xmm1 = 0.0f;
    } else {
        xmm1 = self->unk3ac;
        if (xmm1 < 0.0f) {
            xmm1 = FUN_140dc3f20(self);
        }
    }
    void* rcx;
    if (self != nullptr) {
        rcx = &self->unk58;
    } else {
        rcx = nullptr;
    }
    float xmm6 = FUN_140663da0(rcx, xmm1, 0);
    float xmm0 = FUN_1403f8540(self);
    return xmm0 * xmm6;
}
}   // namespace f4m_140d97b90

// @f4 0x140d97c00
namespace f4m_140d97c00 {
extern "C" bool FUN_140024370(void* self);
extern "C" float FUN_140dc3f20(void* self);
extern "C" float FUN_140663dd0(void* self, float a, uint32_t b, uint8_t c);
extern "C" float FUN_1403f8540(void* self);

struct Cls_140d97c00 {
    uint8_t unk00[0x58];
    uint8_t unk58[0x354];
    float unk_3ac;
    uint8_t unk_3b0[0x128];
};

extern "C" float FUN_140d97c00(Cls_140d97c00* self)
{
    float xmm6;
    if (FUN_140024370(self)) {
        xmm6 = 0.0f;
    } else {
        xmm6 = self->unk_3ac;
        if (xmm6 < 0.0f) {
            xmm6 = FUN_140dc3f20(self);
        }
    }
    void* rdi;
    if (self != nullptr) {
        rdi = reinterpret_cast<uint8_t*>(self) + 0x58;
    } else {
        rdi = nullptr;
    }
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x128);
    uint8_t al = reinterpret_cast<uint8_t(*)(void*)>(vtbl[0x1f])(reinterpret_cast<uint8_t*>(self) + 0x128);
    float r = FUN_140663dd0(rdi, xmm6, 0, al);
    float s = FUN_1403f8540(self);
    return s * r;
}
}   // namespace f4m_140d97c00

// @f4 0x140d97f00
namespace f4m_140d97f00 {
extern "C" float FUN_14065d030(float x);
extern "C" float FUN_14065d010(float x);
extern "C" uint16_t FUN_140e23040(void* self);
extern "C" bool FUN_140d72380(void* self);
extern "C" bool FUN_1400243e0(void* self);
extern "C" void* DAT_1459d6fd0;

struct Cls_140d97f00 {
    uint8_t unk00[0x128];
};

extern "C" uint32_t FUN_140d97f00(Cls_140d97f00* self, Cls_140d97f00* other, uint32_t flags, float a, float b)
{
    float s = FUN_14065d030(a);
    float c = FUN_14065d010(a);
    uint16_t mask = FUN_140e23040(&other->unk00[0x128]);
    float sq = s * s;
    if (b < sq) {
        flags = (flags & ~0x80U) | 0x40U;
    } else if (FUN_140d72380(self)) {
        if (FUN_1400243e0(other)) {
            if ((mask & 0x40) == 0) {
                flags = (flags & ~0x40U) | 0x80U;
                return flags;
            }
        }
        float csq = c * c;
        if (b > csq) {
            flags = (flags & ~0x40U) | 0x80U;
        } else if (other == DAT_1459d6fd0 && (flags & 0x400U) != 0) {
            flags = (flags & ~0x40U) | 0x80U;
        }
    }
    return flags;
}
}   // namespace f4m_140d97f00
