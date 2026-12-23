// src/f4staging/f4blk_142000000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142008080
namespace f4m_142008080 {
struct hkBool
{
    char m_bool;
};

struct BSDirectAtModifier
{
    char pad00[0x58];
    char pad58[0x1c];
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    char pad84[0x38];
    float m_currentGain;
    char padC0[0x90];
    hkBool m_counteractSourceBoneWorldSpaceDelta;
};

extern "C" float FUN_142008b00(float gain, float timeStep);

namespace
{
// src: PC_PDB_2019 0x142008080
void UpdateGains(BSDirectAtModifier& arMod, hkBool aDirectAt, float aTimeStep)
{
    float gain = FUN_142008b00(aDirectAt.m_bool ? arMod.m_onGain : arMod.m_offGain, aTimeStep);
    float leadIn = FUN_142008b00(aDirectAt.m_bool ? arMod.m_onLeadIn : arMod.m_offLeadIn, aTimeStep);
    if (arMod.m_counteractSourceBoneWorldSpaceDelta.m_bool)
    {
        arMod.m_currentGain = 1.0f;
        arMod.m_counteractSourceBoneWorldSpaceDelta.m_bool = 0;
        return;
    }
    float currentGain = arMod.m_currentGain;
    arMod.m_currentGain = currentGain + (gain - currentGain) * leadIn;
}
}
}   // namespace f4m_142008080

// @f4 0x142008140
namespace f4m_142008140 {
void FUN_142008140(int64_t argument1,float argument2,float argument3)
{
  *(float *)(argument1 + 0xc4) =
       (argument2 - *(float *)(argument1 + 0xc4)) * *(float *)(argument1 + 0xbc) +
       *(float *)(argument1 + 0xc4);
  *(float *)(argument1 + 200) =
       (argument3 - *(float *)(argument1 + 200)) * *(float *)(argument1 + 0xbc) +
       *(float *)(argument1 + 200);
  return;
}
}   // namespace f4m_142008140

// @f4 0x142008190
namespace f4m_142008190 {
extern unsigned char g_142c4b198[];

int FUN_142008190(__int64 a0, unsigned char a1, float a2, float a3)
{
    float t1004;
    unsigned int t1006;
    float t1001;
    float v_lh1;
    __m128 t5001;
    __m128i t1002;
    __m128i t1003;
    __m128i t1005;
    __m128 t5002;
    float t5003;
    float t1007;
    __m128 t5004;
    __m128i t1008;
    __m128i t1009;
    __m128i t1010;
    __m128 t5005;
    float t5006;
    float t1011;
    __m128 t5007;
    __m128i t1012;
    __m128i t1013;
    __m128i t1014;
    __m128 t5008;
    float t5009;
    float t1015;
    __m128 t5010;
    __m128i t1016;
    __m128i t1017;
    __m128i t1018;
    __m128 t5011;
    float t5012;
    t1004 = (float)((float)(*(float*)g_142c4b198));
    t1006 = (unsigned int)((unsigned int)0);
    if ((unsigned char)(a1) == (unsigned char)0) {
        t1001 = (float)(*(float*)((char*)((__int64)(a0)) + 196));
        v_lh1 = (float)(t1001);
        t5001 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1002 = _mm_castps_si128(t5001);
        t1003 = _mm_slli_epi32(t1002, (int)1);
        t1005 = _mm_srli_epi32(t1003, (int)1);
        t5002 = _mm_castsi128_ps(t1005);
        t5003 = _mm_cvtss_f32(t5002);
        if (!(t5003 >= t1004)) {
            *(int*)((char*)((__int64)(a0)) + 196) = (int)(t1006);
        }
        t1007 = (float)(*(float*)((char*)((__int64)(a0)) + 200));
        v_lh1 = (float)(t1007);
        t5004 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1008 = _mm_castps_si128(t5004);
        t1009 = _mm_slli_epi32(t1008, (int)1);
        t1010 = _mm_srli_epi32(t1009, (int)1);
        t5005 = _mm_castsi128_ps(t1010);
        t5006 = _mm_cvtss_f32(t5005);
        if (!(t5006 >= t1004)) {
            *(int*)((char*)((__int64)(a0)) + 200) = (int)(t1006);
        }
    }
    t1011 = (float)((float)(a2) - (float)*(float*)((char*)((__int64)(a0)) + 196));
    v_lh1 = (float)(t1011);
    t5007 = _mm_load_ss((float*)((__int64)&v_lh1));
    t1012 = _mm_castps_si128(t5007);
    t1013 = _mm_slli_epi32(t1012, (int)1);
    t1014 = _mm_srli_epi32(t1013, (int)1);
    t5008 = _mm_castsi128_ps(t1014);
    t5009 = _mm_cvtss_f32(t5008);
    if (!(t5009 >= t1004)) {
        t1015 = (float)((float)(a3) - (float)*(float*)((char*)((__int64)(a0)) + 200));
        v_lh1 = (float)(t1015);
        t5010 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1016 = _mm_castps_si128(t5010);
        t1017 = _mm_slli_epi32(t1016, (int)1);
        t1018 = _mm_srli_epi32(t1017, (int)1);
        t5011 = _mm_castsi128_ps(t1018);
        t5012 = _mm_cvtss_f32(t5011);
        if (!(t5012 >= t1004)) {
            *(int*)((char*)((__int64)(a0)) + 188) = (int)(t1006);
        }
    }
    return (int)((int)(t1006));
}
}   // namespace f4m_142008190

// @f4 0x1420089a0
namespace f4m_1420089a0 {
extern float DAT_142c49190;

float FUN_142008c40(void* a, void* b);
float FUN_142008cb0(void* a, void* b);

struct State_1420089a0
{
    uint8_t unk00[0x5e];
    uint8_t flag;              
    uint8_t unk5f[0xb4 - 0x5f];
    float x;                   
    float y;                   
    uint8_t unkbc[0xc4 - 0xbc];
    float srcX;                
    float srcY;                
};

void FUN_1420089a0(void* a, void* b, State_1420089a0* state)
{
    state->x = state->srcX;
    state->y = state->srcY;

    if (state->flag)
    {
        float dx = FUN_142008c40(b, a);
        dx = -dx;
        float dy = FUN_142008cb0(b, a);
        state->x = state->x - dx;
        state->y = state->y - dy;
    }
}
}   // namespace f4m_1420089a0

// @f4 0x142008a50
namespace f4m_142008a50 {
extern float DAT_142c494e8;

void FUN_142008ef0(void* arg, float value);

void FUN_142008a50(uint8_t* object, void* arg)
{
    if (object[0xb0] != 0)
        FUN_142008ef0(arg, DAT_142c494e8);
}
}   // namespace f4m_142008a50

// @f4 0x142008a80
namespace f4m_142008a80 {
class hkBool
{
public:
    hkBool() : m_bool(false) {}
    hkBool(bool b) : m_bool(b) {}
    hkBool& operator=(bool b)
    {
        m_bool = b;
        return *this;
    }

private:
    bool m_bool;
};

class BSDirectAtModifier
{
public:
    uint8_t m_unk000[0xC0];     // 0x000
    hkBool  m_firstModify;      // 0x0C0
    uint8_t m_unk0C1[0x7F];     // 0x0C1
    __m128  m_sourceBoneDirWS;  // 0x140
};

void FUN_142008a80(BSDirectAtModifier& arMod, const __m128& aSourceDirWS)
{
    arMod.m_sourceBoneDirWS = aSourceDirWS;
    arMod.m_firstModify = false;
}
}   // namespace f4m_142008a80

// @f4 0x142008aa0
namespace f4m_142008aa0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_142008aa0(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_142008aa0

// @f4 0x142008ad0
namespace f4m_142008ad0 {
float FUN_142008ad0(const float r)
{
    __m128 value = _mm_load_ss(&r);
    return _mm_cvtss_f32(_mm_sqrt_ss(value));
}
}   // namespace f4m_142008ad0

// @f4 0x142008af0
namespace f4m_142008af0 {
void FUN_142936e22();

void FUN_142008af0(void)
{
    FUN_142936e22();
    return;
}
}   // namespace f4m_142008af0

// @f4 0x142008d50
namespace f4m_142008d50 {
// src: PC_PDB_2019 0x142008d50

namespace BSCustomUtils
{
    // Linear interpolation from aValue1 to aValue2, aPct of the way.
    // src: PC_PDB_2019 0x142008d50
    float Lerp(float aValue1, float aValue2, float aPct)
    {
        return aValue1 + (aValue2 - aValue1) * aPct;
    }
}
}   // namespace f4m_142008d50

// @f4 0x142008e50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_142008e50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned int color, int id, int tag);
};
extern hkDebugDisplay* DAT_145b07bc8;   // hkSingleton<hkDebugDisplay>::s_instance
extern int DAT_145b07bd0;               // debug display tag

namespace BSCustomUtils {
void DrawDebugVector(const hkVector4f &arVectorC, const hkVector4f &arPosC, float aScale, int aiColor);
}

// src: PC_PDB_2019 0x142008e50
void BSCustomUtils::DrawDebugVector(const hkVector4f &arVectorC, const hkVector4f &arPosC, float aScale, int aiColor) {
    hkVector4f end;
    end.setAddMul(arPosC, arVectorC, hkSimdFloat32(aScale));
    DAT_145b07bc8->displayLine(arPosC, end, aiColor, 0, DAT_145b07bd0);
    hkVector4f arrow;
    arrow.setMul(arVectorC, hkSimdFloat32(10.0f));
    DAT_145b07bc8->displayArrow(end, arrow, aiColor, 0, DAT_145b07bd0);
}
}   // namespace f4m_142008e50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142008ef0
namespace f4m_142008ef0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
};

class hkRotationf {
public:
    void set(const hkQuaternionf& q);
    const hkVector4f& getColumn(int i) const { return m_col[i]; }

    hkVector4f m_col[3];
};

class hkQsTransformf {
public:
    bool isOk(float epsilon) const;

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

namespace BSCustomUtils {
void DrawDebugVector(const hkVector4f& arVector, const hkVector4f& arOrigin, float aScale, int aiColor);
void DrawDebugTripod(const hkQsTransformf& arTransC, float aScale);

// src: PC_PDB_2019 0x142008ef0
void DrawDebugTripod(const hkQsTransformf& arTransC, float aScale) {
    if (arTransC.isOk(1e-3f)) {
        hkRotationf rot;
        rot.set(arTransC.m_rotation);
        DrawDebugVector(rot.getColumn(0), arTransC.m_translation, aScale, static_cast<int>(0xFFB84949));
        DrawDebugVector(rot.getColumn(1), arTransC.m_translation, aScale, static_cast<int>(0xFF49B84B));
        DrawDebugVector(rot.getColumn(2), arTransC.m_translation, aScale, static_cast<int>(0xFF4982B8));
    }
}
} // namespace BSCustomUtils
}   // namespace f4m_142008ef0

// @f4 0x142008fe0
namespace f4m_142008fe0 {
// src: FUN_142008fe0 (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 DAT_142db9e00;   // sign mask
    extern const __m128 DAT_142db9e30;   // offset added after the polynomial
    extern const __m128 DAT_142db9e80;   // clamp limit
    extern const __m128 DAT_142db9eb0;   // delta scale

    extern const __m128 DAT_142eac5c0;   // c0, the first threshold
    extern const __m128 DAT_142eac5d0;   // c1
    extern const __m128 DAT_142eac5e0;   // c2
    extern const __m128 DAT_142eac5f0;   // c3
    extern const __m128 DAT_142eac600;   // c4
    extern const __m128 DAT_142eac610;   // c5
}

extern "C" __m128 FUN_142008fe0(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, DAT_142db9e00);
    const __m128 vClamped = _mm_min_ps(DAT_142db9e80, _mm_andnot_ps(DAT_142db9e00, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, DAT_142eac5c0);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, vClamped), DAT_142db9eb0);
    const __m128 vOver = _mm_cmplt_ps(DAT_142db9eb0, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(DAT_142eac5d0, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142eac5e0);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142eac5f0);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142eac600);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142eac610);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(DAT_142db9e30, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}
}   // namespace f4m_142008fe0
