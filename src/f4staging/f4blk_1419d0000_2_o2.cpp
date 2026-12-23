// src/f4staging/f4blk_1419d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419d2140
namespace f4m_1419d2140 {
struct Object;
struct Object2;
struct Object3;

struct Object3
{
    const char* m0;
    uint64_t m8;
    uint64_t m10;
};

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0xc];
    void* m20;
    void* m28;
    Object3 m30;
    Object3 m48;
    int m60;
    uint8_t pad64[0x4];
    Object3 m68;
    int m80;
    int m84;
    unsigned char m88;
    uint8_t pad89[0xff];
    Object3 m188;
    int m1a0;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    uint8_t pad10[0x8];
    Object3* m18;
};

extern const char DAT_142defca8[];
void FUN_1419d1be0(void*, void*);

void FUN_1419d2140(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object3* value = apArg2->m8;
        Object3* value3 = apArg2->m18;
        if ((void*)value < (void*)value3)
        {
            apArg2->m8->m0 = "YtCompositeVsComposite";
            apArg2->m8 = (Object3*)((uint8_t*)value + 8);
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value4 = apArg2->m8;
            apArg2->m8->m0 = "YtCheckAndQueryAabb";
            apArg2->m8 = (Object3*)((uint8_t*)value4 + 8);
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value5 = apArg2->m8;
            apArg2->m8->m0 = "YtQueryAabb";
            apArg2->m8 = (Object3*)((uint8_t*)value5 + 8);
        }
        if (apArg1->m60 != 0 && (void*)apArg2->m8 < (void*)value3)
        {
            Object3* value6 = apArg2->m8;
            apArg2->m8->m0 = "MinumHits";
            float value7 = (float)((__int64)((unsigned int)apArg1->m60));
            apArg2->m8 = (Object3*)&value6->m10;
            *(float*)&value6->m8 = value7;
        }
        if (*(int*)&apArg1->m48.m10 != 0)
        {
            if ((void*)apArg2->m8 < (void*)value3)
            {
                Object3* value8 = apArg2->m8;
                apArg2->m8->m0 = "Ytsort";
                apArg2->m8 = (Object3*)((uint8_t*)value8 + 8);
            }
            if ((void*)apArg2->m8 < (void*)value3)
            {
                Object3* value9 = apArg2->m8;
                *value9 = apArg1->m48;
                value9->m0 = DAT_142defca8;
                apArg2->m8 = value9 + 1;
            }
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value10 = apArg2->m8;
            *value10 = apArg1->m30;
            value10->m0 = DAT_142defca8;
            apArg2->m8 = value10 + 1;
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value11 = apArg2->m8;
            (*(void**)&value11->m8) = apArg1->m20;
            value11->m10 = (uint64_t)apArg1->m28;
            (&value11->m0)[0] = DAT_142defca8;
            apArg2->m8 = (Object3*)((uint8_t*)value11 + 0x18);
        }
        if (*(int*)&apArg1->m188.m10 != 0)
        {
            if ((void*)apArg2->m8 < (void*)value3)
            {
                Object3* value12 = apArg2->m8;
                apArg2->m8->m0 = "YtreuseContactCache";
                apArg2->m8 = (Object3*)((uint8_t*)value12 + 8);
            }
            if (apArg1->m1a0 != 0 && (void*)apArg2->m8 < (void*)value3)
            {
                Object3* value13 = apArg2->m8;
                apArg2->m8->m0 = "MicompositeNumCachesReused";
                float value14 = (float)((__int64)((unsigned int)apArg1->m1a0));
                apArg2->m8 = (Object3*)&value13->m10;
                *(float*)&value13->m8 = value14;
            }
            if ((void*)apArg2->m8 < (void*)value3)
            {
                Object3* value15 = apArg2->m8;
                *value15 = apArg1->m188;
                value15->m0 = DAT_142defca8;
                apArg2->m8 = value15 + 1;
            }
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value16 = apArg2->m8;
            apArg2->m8->m0 = "YtcheckContactCache";
            apArg2->m8 = (Object3*)((uint8_t*)value16 + 8);
        }
        if (apArg1->m80 != 0 && (void*)apArg2->m8 < (void*)value3)
        {
            Object3* value17 = apArg2->m8;
            apArg2->m8->m0 = "MimaxRotationExceeded";
            float value18 = (float)((__int64)((unsigned int)apArg1->m80));
            apArg2->m8 = (Object3*)&value17->m10;
            *(float*)&value17->m8 = value18;
        }
        if (apArg1->m84 != 0 && (void*)apArg2->m8 < (void*)value3)
        {
            Object3* value19 = apArg2->m8;
            apArg2->m8->m0 = "MimaxPositionExceeded";
            float value20 = (float)((__int64)((unsigned int)apArg1->m84));
            apArg2->m8 = (Object3*)&value19->m10;
            *(float*)&value19->m8 = value20;
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value21 = apArg2->m8;
            *value21 = apArg1->m68;
            value21->m0 = DAT_142defca8;
            apArg2->m8 = value21 + 1;
        }
        FUN_1419d1be0(&apArg1->m88, apArg2);
        if ((void*)apArg2->m8 < (void*)apArg2->m18)
        {
            Object3* value23 = apArg2->m8;
            (*(void**)&value23->m8) = apArg1->m8;
            value23->m10 = (uint64_t)(*(void**)&apArg1->m10);
            (&value23->m0)[0] = DAT_142defca8;
            apArg2->m8 = (Object3*)((uint8_t*)value23 + 0x18);
        }
    }
}
}   // namespace f4m_1419d2140

// @f4 0x1419d2420
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419d2420 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

class hkMonitorStream;

struct hknpCvxCvxDetectorTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[42];
};

struct hknpSdfDetectorTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[12];
};

struct hknpCvxCompositeTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[100];
};

struct hknpCompositeCompositeTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[106];
};

class __declspec(align(16)) hknpCollideTimers {
public:
    void clear(bool enabled);

private:
    hknpCvxCvxDetectorTimers m_cvxCvx;
    hknpSdfDetectorTimers m_sdf;
    hknpCvxCompositeTimers m_cvxComposite;
    hknpCompositeCompositeTimers m_compositeComposite;
    bool m_enabled;
};

// src: PC_PDB_2019 0x1419d2420
void hknpCollideTimers::clear(bool enabled)
{
    if (enabled)
        hkString::memClear16(this, sizeof(*this) / 16);
    else
        hkString::memSet4(this, 1, sizeof(*this) / sizeof(hkUint32));
    m_enabled = enabled;
}
}   // namespace f4m_1419d2420
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1419d24c0
namespace f4m_1419d24c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x2f];
    unsigned char md8; // +0xd8
    uint8_t padd9[0x18f];
    unsigned char m268; // +0x268
    uint8_t pad269[0x1a7];
    unsigned char m410; // +0x410
};

void FUN_1419d1870(Object*, void*);
void FUN_1419d1b40(void*, void*);
void FUN_1419d1eb0(void*, void*);
void FUN_1419d2140(void*, void*);

void FUN_1419d24c0(Object* apArg1, void* apArg2)
{
    if (apArg1->m410 != 0)
    {
        FUN_1419d1870(apArg1, apArg2);
        FUN_1419d1b40(&apArg1->ma8, apArg2);
        FUN_1419d1eb0(&apArg1->md8, apArg2);
        FUN_1419d2140(&apArg1->m268, apArg2);
    }
}
}   // namespace f4m_1419d24c0

// @f4 0x1419d2820
namespace f4m_1419d2820 {
struct ArenaBlock_1419d2820 {
    uint64_t unk00;      
    char* data;          
    int32_t offset;      
    int32_t count;       
};

struct ArenaOwner_1419d2820 {
    uint8_t unk000[0x810];
    ArenaBlock_1419d2820* block;  
};

void* FUN_14175e7b0(ArenaBlock_1419d2820* block);

int FUN_1419d2820(ArenaOwner_1419d2820* owner, int unused, void** out1, void** out2)
{
    ArenaBlock_1419d2820* block = owner->block;
    int32_t offset = block->offset;
    void* result;
    if (offset + 0x150 <= 0xfe0)
        result = block->data + 0x20 + offset;
    else
        result = FUN_14175e7b0(block);

    *out1 = result;
    *out2 = result;

    ArenaBlock_1419d2820* block2 = owner->block;
    block2->offset += 0x150;
    ++block2->count;
    return 0;
}
}   // namespace f4m_1419d2820

// @f4 0x1419d2900
namespace f4m_1419d2900 {
// hkMath::quadAtan
// src: PC_PDB_2019 0x1419d2900
typedef int hkInt32;
extern const __m128 DAT_142db9e00; // hkMath::hkSse_signMask
extern const __m128 DAT_142db9e30; // hkMath::hkSse_piOver2
extern const __m128 DAT_142db9e80; // hkMath::hkSse_floatOne
extern const __m128 DAT_142db9e90; // hkMath::hkSse_floatTwo
extern const __m128 DAT_142deff40; // a1
extern const __m128 DAT_142deff50; // a0
extern const __m128 DAT_142deff60; // b1
extern const __m128 DAT_142deff70; // b0
extern const __m128 DAT_142deff80; // d1
extern const __m128 DAT_142deff90; // d0
extern const __m128 DAT_142deffa0; // e1
extern const __m128 DAT_142deffb0; // e0
namespace hkMath
{

    __forceinline __m128 quadReciprocal_1419d2900(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(DAT_142db9e90, rbr);
        return _mm_mul_ps(rb, d);
    }

}
    __m128 FUN_1419d2900(const __m128& inX)
    {

        __m128 x = inX;
        __m128 sign = _mm_and_ps(DAT_142db9e00, x);
        __m128 xabs = _mm_andnot_ps(DAT_142db9e00, x);
        __m128 inv_x = hkMath::quadReciprocal_1419d2900(x);
        inv_x = _mm_xor_ps(inv_x, DAT_142db9e00);
        __m128 select = _mm_cmpgt_ps(xabs, DAT_142db9e80);
        sign = _mm_or_ps(sign, DAT_142db9e30);
        __m128 bias = _mm_and_ps(sign, select);
        x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));
        __m128 z = _mm_mul_ps(x, x);
        __m128 zm = _mm_mul_ps(z, x);
        bias = _mm_add_ps(bias, x);
        __m128 y = _mm_add_ps(_mm_mul_ps(z, DAT_142deff40), DAT_142deff50);
        __m128 z0 = _mm_add_ps(z, DAT_142deff60);
        __m128 z1 = _mm_add_ps(z, DAT_142deff80);
        __m128 z2 = _mm_add_ps(z, DAT_142deffa0);
        __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), DAT_142deff70);
        __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), DAT_142deff90);
        __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), DAT_142deffb0);
        y = _mm_mul_ps(zm, y);
        y0 = _mm_mul_ps(y1, y0);
        y2 = _mm_mul_ps(y, y2);
        y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);
        return y0;
    }
}   // namespace f4m_1419d2900

// @f4 0x1419d29d0
namespace f4m_1419d29d0 {
extern "C" {
extern const __declspec(align(16)) int DAT_142db9e00[4];
extern const __declspec(align(16)) int DAT_142db9e10[4];
extern const __declspec(align(16)) int DAT_142db9e30[4];
extern const __declspec(align(16)) int DAT_142db9e80[4];
extern const __declspec(align(16)) int DAT_142db9e90[4];
extern const __declspec(align(16)) int DAT_142deff40[4];
extern const __declspec(align(16)) int DAT_142deff50[4];
extern const __declspec(align(16)) int DAT_142deff60[4];
extern const __declspec(align(16)) int DAT_142deff70[4];
extern const __declspec(align(16)) int DAT_142deff80[4];
extern const __declspec(align(16)) int DAT_142deff90[4];
extern const __declspec(align(16)) int DAT_142deffa0[4];
extern const __declspec(align(16)) int DAT_142deffb0[4];
}

static __forceinline __m128 quadAtan(const __m128& inX)
{
    const __m128 signMask = *reinterpret_cast<const __m128*>(DAT_142db9e00);
    const __m128 one = *reinterpret_cast<const __m128*>(DAT_142db9e80);
    const __m128 two = *reinterpret_cast<const __m128*>(DAT_142db9e90);
    const __m128 piOver2 = *reinterpret_cast<const __m128*>(DAT_142db9e30);
    const __m128 a1 = *reinterpret_cast<const __m128*>(DAT_142deff40);
    const __m128 a0 = *reinterpret_cast<const __m128*>(DAT_142deff50);
    const __m128 b1 = *reinterpret_cast<const __m128*>(DAT_142deff60);
    const __m128 b0 = *reinterpret_cast<const __m128*>(DAT_142deff70);
    const __m128 d1 = *reinterpret_cast<const __m128*>(DAT_142deff80);
    const __m128 d0 = *reinterpret_cast<const __m128*>(DAT_142deff90);
    const __m128 e1 = *reinterpret_cast<const __m128*>(DAT_142deffa0);
    const __m128 e0 = *reinterpret_cast<const __m128*>(DAT_142deffb0);

    __m128 x = inX;
    __m128 sign = _mm_and_ps(signMask, x);
    __m128 xabs = _mm_andnot_ps(signMask, x);
    __m128 inv_x = _mm_rcp_ps(x);
    inv_x = _mm_mul_ps(inv_x, _mm_sub_ps(two, _mm_mul_ps(x, inv_x)));
    inv_x = _mm_xor_ps(inv_x, signMask);
    __m128 select = _mm_cmpgt_ps(xabs, one);
    sign = _mm_or_ps(sign, piOver2);
    __m128 bias = _mm_and_ps(sign, select);
    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));
    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);
    __m128 y = _mm_add_ps(_mm_mul_ps(z, a1), a0);
    __m128 z0 = _mm_add_ps(z, b1);
    __m128 z1 = _mm_add_ps(z, d1);
    __m128 z2 = _mm_add_ps(z, e1);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);
    return y0;
}

namespace hkMath {

// src: PC_PDB_2019 0x1419d29d0
__m128 __cdecl quadAtan2(const __m128& y, const __m128& x)
{
    const __m128 signMask = *reinterpret_cast<const __m128*>(DAT_142db9e00);
    const __m128 pi = *reinterpret_cast<const __m128*>(DAT_142db9e10);
    const __m128 piOver2 = *reinterpret_cast<const __m128*>(DAT_142db9e30);
    __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
    __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
    __m128 xIsNeg = _mm_cmplt_ps(x, _mm_setzero_ps());
    __m128 ySign = _mm_and_ps(signMask, y);
    __m128 ratio = _mm_div_ps(y, x);
    __m128 z = quadAtan(ratio);
    z = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), z);
    __m128 wx = _mm_and_ps(xIsNeg, pi);
    wx = _mm_xor_ps(wx, ySign);
    __m128 wy = _mm_xor_ps(piOver2, ySign);
    wy = _mm_andnot_ps(yIsZero, wy);
    __m128 w = _mm_or_ps(_mm_and_ps(xIsZero, wy), _mm_andnot_ps(xIsZero, wx));
    return _mm_add_ps(w, z);
}

}
}   // namespace f4m_1419d29d0
