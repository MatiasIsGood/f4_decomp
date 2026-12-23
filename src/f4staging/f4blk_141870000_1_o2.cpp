// src/f4staging/f4blk_141870000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1418711b0
namespace f4m_1418711b0 {
extern __m128 DAT_143828480;

void FUN_14169aa80(void* target);

struct Owner_1418711b0 {
    __m128 unk00;                 
    uint64_t unk10;               
    uint64_t unk18;               
    __m128 unk20;                 
};

struct Source_1418711b0 {
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    uint64_t unk20;               
    uint64_t unk28;               
    __m128 unk30;                 
};

void FUN_1418711b0(Owner_1418711b0* self, const Source_1418711b0* source)
{
    FUN_14169aa80(&self->unk10);
    self->unk00 = source->unk30;
    self->unk20 = DAT_143828480;
}
}   // namespace f4m_1418711b0

// @f4 0x1418711f0
namespace f4m_1418711f0 {
struct Vec4_1418711f0 {
    float x; 
    float y; 
    float z; 
    float w; 
};

struct Src_1418711f0 {
    Vec4_1418711f0 vec;   
    uint64_t unk10;       
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
};

struct Dst_1418711f0 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    Vec4_1418711f0 vec;   
};

void FUN_1416a3850(Dst_1418711f0* dst, uint64_t* src);

void FUN_1418711f0(Src_1418711f0* src, Dst_1418711f0* dst)
{
    FUN_1416a3850(dst, &src->unk10);
    __m128 v = *(__m128*)&src->vec;
    *(__m128*)&dst->vec = v;
}
}   // namespace f4m_1418711f0

// @f4 0x141871230
namespace f4m_141871230 {
void FUN_141871340();

void FUN_141871230(void)
{
    FUN_141871340();
    return;
}
}   // namespace f4m_141871230

// @f4 0x141871240
namespace f4m_141871240 {
// src: PC_PDB_2019 0x141871240
extern const __m128 DAT_143828480;
// src: PC_PDB_2019 0x141871240
void FUN_141871240(void* dst, const float* src) {
    __m128 first = _mm_load_ps(src);
    __m128* pDst = (__m128*)dst;
    pDst[1] = first;
    __m128 second = _mm_load_ps(src + 4);
    pDst[0] = second;
    pDst[2] = DAT_143828480;
}
}   // namespace f4m_141871240

// @f4 0x141871260
namespace f4m_141871260 {
void FUN_141871270();

void FUN_141871260(void)
{
    FUN_141871270();
    return;
}
}   // namespace f4m_141871260

// @f4 0x141871340
namespace f4m_141871340 {
struct DataBlock_141871340
{
    __m128 unk00;   
    __m128 unk10;   
    __m128 unk20;   
};

struct ParseResult_141871340
{
    DataBlock_141871340 data;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint64_t unk48;   
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
    uint8_t unke0;    
    uint8_t flag;     
};

void FUN_1418717b0(void* source, ParseResult_141871340* result);

bool FUN_141871340(DataBlock_141871340* output, void* source)
{
    ParseResult_141871340 result;
    FUN_1418717b0(source, &result);
    *output = result.data;
    return result.flag == 0;
}
}   // namespace f4m_141871340

// @f4 0x1418713a0
namespace f4m_1418713a0 {
struct DataBlock_1418713a0
{
    __m128 unk00;   
    __m128 unk10;   
    __m128 unk20;   
};

struct ParseResult_1418713a0
{
    DataBlock_1418713a0 data;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint64_t unk48;   
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
    uint8_t unke0;    
    uint8_t flag;     
};

void FUN_1418717e0(void* source, ParseResult_1418713a0* result);

bool FUN_1418713a0(DataBlock_1418713a0* output, void* source)
{
    ParseResult_1418713a0 result;
    FUN_1418717e0(source, &result);
    *output = result.data;
    return result.flag == 0;
}
}   // namespace f4m_1418713a0

// @f4 0x141871400
namespace f4m_141871400 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkBool32 isOk(float epsilon) const;

    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    bool isOk(float epsilon) const;

    hkVector4f    m_translation;
    hkQuaternionf m_rotation;
    hkVector4f    m_scale;
};

// True when translation and scale have no NaN in x, y, z and the rotation is a valid (normalized) quaternion.
// src: PC_PDB_2019 0x141871400
bool hkQsTransformf::isOk(float epsilon) const
{
    const __m128 translationOrdered = _mm_cmpord_ps(m_translation.m_quad, m_translation.m_quad);
    const __m128 scaleOrdered = _mm_cmpord_ps(m_scale.m_quad, m_scale.m_quad);
    const bool rotationOk = m_rotation.isOk(epsilon) != 0;
    return ((_mm_movemask_ps(translationOrdered) & 7) == 7) && ((_mm_movemask_ps(scaleOrdered) & 7) == 7) && rotationOk;
}
}   // namespace f4m_141871400

// @f4 0x141871470
namespace f4m_141871470 {
// src: PC_PDB_2019 0x141871470
class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf { public: hkVector4f m_vec; };

static __forceinline __m128 absVec(__m128 v)
{
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
}

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
    bool isApproximatelyEqual(const hkQsTransformf& other, float epsilon) const;
};

// src: PC_PDB_2019 0x141871470
bool hkQsTransformf::isApproximatelyEqual(const hkQsTransformf& other, float epsilon) const
{
    __m128 q = m_rotation.m_vec.m_quad;
    __m128 d = _mm_mul_ps(other.m_rotation.m_vec.m_quad, q);
    __m128 t = _mm_shuffle_ps(d, d, 0x4e);
    t = _mm_add_ps(t, d);
    d = _mm_shuffle_ps(t, t, 0xb1);
    d = _mm_add_ps(d, t);

    __m128 eps = _mm_load_ss(&epsilon);
    eps = _mm_shuffle_ps(eps, eps, 0);
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(d), 31), 31));
    __m128 flipped = _mm_xor_ps(sign, other.m_rotation.m_vec.m_quad);
    return _mm_movemask_ps(_mm_cmple_ps(absVec(_mm_sub_ps(q, flipped)), eps)) == 0xf &&
           (_mm_movemask_ps(_mm_cmple_ps(absVec(_mm_sub_ps(m_translation.m_quad, other.m_translation.m_quad)), eps)) & 7) == 7 &&
           (_mm_movemask_ps(_mm_cmple_ps(absVec(_mm_sub_ps(m_scale.m_quad, other.m_scale.m_quad)), eps)) & 7) == 7;
}
}   // namespace f4m_141871470

// @f4 0x141871570
namespace f4m_141871570 {
// src: PC_PDB_2019 0x141871570

extern "C" const __m128 DAT_142db9e90;

struct hkSimdFloat32 {
    __m128 m_real;
    inline void setFromFloat(const float& x) {
        __m128 fx = _mm_load_ss(&x);
        m_real = _mm_shuffle_ps(fx, fx, 0);
    }
    inline void setReciprocal(const hkSimdFloat32& a) {
        __m128 rb = _mm_rcp_ps(a.m_real);
        __m128 rbr = _mm_mul_ps(a.m_real, rb);
        __m128 d = _mm_sub_ps(DAT_142db9e90, rbr);
        m_real = _mm_mul_ps(rb, d);
    }
};

struct hkVector4f {
    __m128 m_quad;
    inline void mul(const hkSimdFloat32& r) {
        m_quad = _mm_mul_ps(r.m_real, m_quad);
    }
};

struct hkQuaternionf {
    hkVector4f m_vec;
};

class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;

    static void fastRenormalizeBatch(hkQsTransformf* poseOut, float weight, unsigned int numTransforms);
    static void fastRenormalizeQuaternionBatch(hkQsTransformf* poseOut, unsigned int numTransforms);
};

void hkQsTransformf::fastRenormalizeBatch(hkQsTransformf* poseOut, float weight, unsigned int numTransforms) {
    hkSimdFloat32 w;
    w.setFromFloat(weight);
    hkSimdFloat32 invWeight;
    invWeight.setReciprocal(w);

    for (unsigned int i = 0; i < numTransforms; ++i) {
        hkSimdFloat32 a = invWeight;
        hkSimdFloat32 b = invWeight;
        poseOut[i].m_translation.mul(a);
        poseOut[i].m_scale.mul(b);
    }

    fastRenormalizeQuaternionBatch(poseOut, numTransforms);
}
}   // namespace f4m_141871570

// @f4 0x1418717b0
namespace f4m_1418717b0 {
extern void FUN_1418717e0(uint64_t, uint64_t);
extern void FUN_14197da10(uint64_t, uint64_t);

void FUN_1418717b0(uint64_t argument1,uint64_t argument2)
{
  uint8_t buffer48 [64];

  FUN_14197da10((uint64_t)(buffer48), (uint64_t)(argument1));
  FUN_1418717e0((uint64_t)(buffer48), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1418717b0
