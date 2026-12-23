// src/f4staging/f4blk_1403a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1403a06b0
namespace f4m_1403a06b0 {
extern "C" void FUN_1403b1080(void* a, void* b, void* c);

struct Cls_1403a06b0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" void FUN_1403a06b0(Cls_1403a06b0* self, float* outX, float* outY)
{
    void* r9 = self->unk40;
    int eax;
    int ecx;
    int local30;
    int local38;
    if (r9 != nullptr) {
        eax = *reinterpret_cast<int*>(static_cast<uint8_t*>(r9) + 0x6560);
        local30 = eax;
        ecx = *reinterpret_cast<int*>(static_cast<uint8_t*>(r9) + 0x6564);
    } else {
        void* rcx = self->unk30;
        if (rcx != nullptr) {
            FUN_1403b1080(rcx, &local30, &local38);
            ecx = local38;
            eax = local30;
        } else {
            eax = 0;
            ecx = eax;
        }
    }
    *outX = static_cast<float>(eax << 12);
    *outY = static_cast<float>(ecx << 12);
}
}   // namespace f4m_1403a06b0

// @f4 0x1403a0730
namespace f4m_1403a0730 {
extern "C" uint32_t FUN_1403b1040(void* self);

struct Cls_1403a0730 {
    uint8_t unk00[0x30];
    void* ptr30;
    uint8_t unk38[0x8];
    void* ptr40;
};

extern "C" float FUN_1403a0730(Cls_1403a0730* self)
{
    uint32_t value;
    if (self->ptr40 != nullptr) {
        value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->ptr40) + 0x6560);
    } else if (self->ptr30 != nullptr) {
        value = FUN_1403b1040(self->ptr30);
    } else {
        value = 0;
    }
    value <<= 12;
    __m128i iv = _mm_cvtsi32_si128(static_cast<int>(value));
    __m128 fv = _mm_cvtepi32_ps(iv);
    return _mm_cvtss_f32(fv);
}
}   // namespace f4m_1403a0730

// @f4 0x1403a0790
namespace f4m_1403a0790 {
extern "C" int FUN_1403b1060(void* self);

struct Cls_1403a0790 {
    uint8_t unk00[0x30];
    void* field30;
    uint8_t unk38[8];
    void* field40;
};

extern "C" float FUN_1403a0790(Cls_1403a0790* self)
{
    void* p = self->field40;
    if (p != nullptr) {
        int v = *reinterpret_cast<int*>(static_cast<uint8_t*>(p) + 0x6564);
        v <<= 12;
        __m128i iv = _mm_cvtsi32_si128(v);
        return _mm_cvtepi32_ps(iv).m128_f32[0];
    }
    void* q = self->field30;
    int v;
    if (q != nullptr) {
        v = FUN_1403b1060(q);
    } else {
        v = 0;
    }
    v <<= 12;
    __m128i iv = _mm_cvtsi32_si128(v);
    return _mm_cvtepi32_ps(iv).m128_f32[0];
}
}   // namespace f4m_1403a0790

// @f4 0x1403a0810
namespace f4m_1403a0810 {
extern void FUN_1403b1080(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1404935a0(uint64_t, uint64_t);

void FUN_1403a0810(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  *(int64_t *)(argument1 + 0x30) = argument2;
  if (argument2 == 0) {
    return;
  }
  if ((((*(uint8_t *)(argument2 + 0x40) & 1) == 0) && (*(int64_t *)(argument2 + 200) != 0)) &&
     (value1 = FUN_1404935a0((uint64_t)(*(int64_t *)(argument2 + 200)), (uint64_t)(0)), value1 != 0)) {
    *(uint32_t *)(argument1 + 0x28) = *(uint32_t *)(argument1 + 0x28) | 0x400;
  }
  else {
    *(uint32_t *)(argument1 + 0x28) = *(uint32_t *)(argument1 + 0x28) & 0xfffffbff;
  }
  value1 = *(int64_t *)(argument1 + 0x40);
  if (value1 == 0) {
    return;
  }
  FUN_1403b1080((uint64_t)(*(uint64_t *)(argument1 + 0x30)), (uint64_t)(value1 + 0x6560), (uint64_t)(value1 + 0x6564));
  return;
}
}   // namespace f4m_1403a0810
