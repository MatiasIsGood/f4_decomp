// src/f4staging/f4blk_1414d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1414db330
namespace f4m_1414db330 {
struct Object;

struct Object
{
    void* m0; // +0x0
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1414db330(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2;
}
}   // namespace f4m_1414db330

// @f4 0x1414db3c0
namespace f4m_1414db3c0 {
// src: PC_PDB_2019 0x1414db3c0

extern const __m128 DAT_143828570;

class hkSimdFloat32
{
public:
    __m128 m_quad;
    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_quad(q) {}
    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& o) const {
        return _mm_mul_ps(m_quad, o.m_quad);
    }
    __forceinline hkSimdFloat32 operator-(const hkSimdFloat32& o) const {
        return _mm_sub_ps(m_quad, o.m_quad);
    }
};

class hkQuaternionf;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void setMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_mul_ps(a.m_quad, r.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.m_quad, a.m_quad));
    }
    __forceinline void addMul(const hkSimdFloat32& r, const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, r.m_quad));
    }
    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return _mm_add_ps(xy, z);
    }
    __forceinline void setCross(const hkVector4f& a, const hkVector4f& b)
    {
        __m128 a_shuf = _mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9);
        __m128 b_shuf = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9);
        __m128 p1 = _mm_mul_ps(b_shuf, a.m_quad);
        __m128 p2 = _mm_mul_ps(a_shuf, b.m_quad);
        __m128 diff = _mm_sub_ps(p1, p2);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }
    __forceinline void _setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction);
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline const hkVector4f& getImag() const { return m_vec; }
    __forceinline hkSimdFloat32 getRealPart() const {
        return _mm_shuffle_ps(m_vec.m_quad, m_vec.m_quad, 0xff);
    }
    __forceinline void setInverse(const hkQuaternionf& q, __m128i sign) {
        m_vec.m_quad = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(sign, 0x40)), q.m_vec.m_quad);
    }
};

__forceinline void hkVector4f::_setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkVector4f& u = quat.getImag();
    const hkSimdFloat32 s = quat.getRealPart();

    hkVector4f result;
    result.setMul(direction, s * s - DAT_143828570);
    result.addMul(u, u.dot3(direction));

    hkVector4f cross;
    cross.setCross(u, direction);
    result.addMul(cross, s);

    setAdd(result, result);
}

class hkQTransformf
{
public:
    hkQuaternionf m_rotation;    // 0x00 (16 bytes)
    hkVector4f m_translation;    // 0x10 (16 bytes)
    void _setInverse(const hkQTransformf& qt);
};

void hkQTransformf::_setInverse(const hkQTransformf& qt)
{
    __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);

    m_rotation.setInverse(qt.m_rotation, sign);

    hkVector4f t;
    t._setRotatedDir(m_rotation, qt.m_translation);
    m_translation.m_quad = _mm_xor_ps(t.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0)));
}
}   // namespace f4m_1414db3c0

// @f4 0x1414db550
namespace f4m_1414db550 {
// hkTransformf: 3x4 rotation matrix (48 B) followed by a 16-byte translation vector.
struct hkTransformf {
    float rotation[12];   // +0x00 .. +0x2f
    __m128 translation;   // +0x30
};

// hkQTransformf: quaternion at +0, translation at +0x10.
struct hkQTransformf {
    __m128 m_rotation;    // +0x00
    __m128 m_translation; // +0x10
};

extern void FUN_14169aa80(hkQTransformf* self, const hkTransformf* otherTransform);

// src: PC_PDB_2019 0x1414db550
void FUN_1414db550(hkQTransformf* self, const hkTransformf* otherTransform)
{
    FUN_14169aa80(self, otherTransform);
    self->m_translation = otherTransform->translation;
}
}   // namespace f4m_1414db550

// @f4 0x1414db580
namespace f4m_1414db580 {
struct Vec4_1414db580 {
    float x;
    float y;
    float z;
    float w;
};

struct Object_1414db580 {
    uint8_t unk00[0x30];
    Vec4_1414db580 unk30;   
};

void FUN_1416a3850(Object_1414db580* self);

void FUN_1414db580(Object_1414db580* self, void* unused, const Vec4_1414db580* value)
{
    FUN_1416a3850(self);
    __m128 v = *(__m128*)value;
    *(__m128*)&self->unk30 = v;
}
}   // namespace f4m_1414db580
