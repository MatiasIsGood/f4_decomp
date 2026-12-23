// src/f4staging/f4blk_140fd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x140fd0840
namespace f4m_140fd0840 {
void FUN_140fd0850();

void FUN_140fd0840(void)
{
    FUN_140fd0850();
    return;
}
}   // namespace f4m_140fd0840

// @f4 0x140fd0a10
namespace f4m_140fd0a10 {
extern "C" void* FUN_141d7f660(void* self);
extern "C" __m128 DAT_145ad6f50;

struct Cls_140fd0a10 {
    uint8_t unk00[0x170];
    void* ptr170;
};

extern "C" void FUN_140fd0a10(Cls_140fd0a10* self, __m128* out)
{
    void* p = self->ptr170;
    if (p != nullptr) {
        void* r = FUN_141d7f660(p);
        if (r != nullptr) {
            void* r2 = FUN_141d7f660(self->ptr170);
            __m128 v = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uint8_t*>(r2) + 0x30));
            v = _mm_mul_ps(v, DAT_145ad6f50);
            _mm_store_ps(reinterpret_cast<float*>(out), v);
        }
    }
}
}   // namespace f4m_140fd0a10

// @f4 0x140fd0a70
namespace f4m_140fd0a70 {
void FUN_14040bf90();

void FUN_140fd0a70(void)
{
    FUN_14040bf90();
    return;
}
}   // namespace f4m_140fd0a70

// @f4 0x140fd0c20
namespace f4m_140fd0c20 {
class DispatchInterface140fd0c20_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141d71220(uint64_t, uint32_t, uint8_t, uint32_t);
uint64_t FUN_141d70e90(uint64_t, uint32_t, uint8_t, uint32_t, uint8_t);

uint64_t FUN_140fd0c20(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    reinterpret_cast<DispatchInterface140fd0c20_13*>(value1)->Invoke();
    FUN_141d71220(arg2, 0, 1, 0);
    const uint64_t callResult3 = FUN_141d70e90(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2), 1, 0, 1);
    return callResult3;
}
}   // namespace f4m_140fd0c20

// @f4 0x140fd0c70
namespace f4m_140fd0c70 {
class FlameProjectile;

bool FUN_140fd0c70(const FlameProjectile*)
{
    return true;
}
}   // namespace f4m_140fd0c70

// @f4 0x140fd0c80
namespace f4m_140fd0c80 {
class BarrierProjectile;

bool FUN_140fd0c80(const BarrierProjectile*)
{
    return false;
}
}   // namespace f4m_140fd0c80

// @f4 0x140fd0c90
namespace f4m_140fd0c90 {
class ArrowProjectile;

bool FUN_140fd0c90(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fd0c90

// @f4 0x140fd0ca0
namespace f4m_140fd0ca0 {
struct Object;

struct Object
{
	char pad00[0x120];
	unsigned int u120;
	char pad124[0x13c];
	unsigned __int64 u260;
};



unsigned char FUN_140fd0ca0(Object* apThis)
{
	unsigned int v0 = apThis->u120;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u260 >> 0x26;
	if (!((unsigned char)(v1) & 1) || v0 >= 3)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140fd0ca0

// @f4 0x140fd0cd0
namespace f4m_140fd0cd0 {
struct Object_140fd0cd0
{
    bool FUN_140fd0cd0();

    uint8_t  unk000[0xb8];
    void*    unkB8; // 0xb8
    uint8_t  unkC0[0x60];
    uint32_t unk120; // 0x120
    uint8_t  unk124[0x13c];
    uint64_t flags; // 0x260
};

bool Object_140fd0cd0::FUN_140fd0cd0()
{
    uint64_t f;
    return !unkB8 || ((f = flags, (uint8_t)(f >> 25) & 1) && (!unk120 || ((uint8_t)(f >> 22) & 1)));
}
}   // namespace f4m_140fd0cd0

// @f4 0x140fd0d10
namespace f4m_140fd0d10 {
// src: REASONED copies the observed fields in order.
void CopyDword18CTo0And190To4And194To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[99];
    dest[1] = src[100];
    dest[2] = src[101];
}
}   // namespace f4m_140fd0d10

// @f4 0x140fd0d40
namespace f4m_140fd0d40 {
extern "C" float FUN_142936c7a(float x);
extern "C" float FUN_142936c80(float x);
extern "C" const __m128 DAT_142c49190;

struct Cls_140fd0d40 {
    uint8_t unk00[0xc0];
    float unk_c0;
    uint8_t unk_c4[4];
    float unk_c8;
    uint8_t unk_cc[0xc0];
    float unk_18c;
    float unk_190;
    float unk_194;
    uint8_t unk_198[0x84];
    float unk_21c;
};

extern "C" void FUN_140fd0d40(Cls_140fd0d40* self)
{
    float* p = *reinterpret_cast<float**>(reinterpret_cast<uint8_t*>(self) + 0xe0);
    float f6 = p[0x32];
    void** vtbl = *reinterpret_cast<void***>(self);
    float v = reinterpret_cast<float(*)(void*)>(vtbl[0xd4])(self);
    __m128 x8 = _mm_load_ss(&self->unk_c0);
    x8 = _mm_xor_ps(x8, DAT_142c49190);
    float x9 = v * f6;
    x9 = x9 * self->unk_21c;
    float c = FUN_142936c7a(_mm_cvtss_f32(x8));
    float f6b = self->unk_c8;
    float x7 = c * x9;
    float s = FUN_142936c80(f6b);
    self->unk_18c = s * x7;
    float c2 = FUN_142936c7a(f6b);
    self->unk_190 = c2 * x7;
    float s2 = FUN_142936c80(_mm_cvtss_f32(x8));
    self->unk_194 = s2 * x9;
}
}   // namespace f4m_140fd0d40
