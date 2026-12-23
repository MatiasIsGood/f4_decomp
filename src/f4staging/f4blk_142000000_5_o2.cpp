// src/f4staging/f4blk_142000000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142005010
namespace f4m_142005010 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x142005010)

struct hkMemoryAllocator_142005010 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_142005010 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_142005010 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_142005010() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_142005010*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_142005010<Elem_142005010>;
}   // namespace f4m_142005010

// @f4 0x142005150
namespace f4m_142005150 {
unsigned char FUN_141ac7a30();

bool FUN_142005150()
{
    return (FUN_141ac7a30() == 0);
}
}   // namespace f4m_142005150

// @f4 0x142005180
namespace f4m_142005180 {
// src: PC_PDB_2019 0x142005180

struct hkMemoryAllocator_142005180 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_142005180 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_142005180(hkArrayBase_142005180* self, hkMemoryAllocator_142005180* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_142005180

// @f4 0x142005240
namespace f4m_142005240 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x142005240)

struct hkMemoryAllocator_142005240 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_142005240 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_142005240 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_142005240() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_142005240*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_142005240<Elem_142005240>;
}   // namespace f4m_142005240

// @f4 0x1420052b0
namespace f4m_1420052b0 {
bool FUN_1420052b0(const uint64_t* left, const uint64_t* right)
{
    return *left < *right;
}
}   // namespace f4m_1420052b0

// @f4 0x1420055e0
namespace f4m_1420055e0 {
// src: PC_PDB_2019 0x1420055e0
// hkQTransformf::setInverse(hkQTransformf const& qt)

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
    void setInverse(const hkQTransformf& qt);
};

void hkQTransformf::setInverse(const hkQTransformf& qt)
{
    __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);

    m_rotation.setInverse(qt.m_rotation, sign);

    hkVector4f t;
    t._setRotatedDir(m_rotation, qt.m_translation);
    m_translation.m_quad = _mm_xor_ps(t.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0)));
}
}   // namespace f4m_1420055e0
