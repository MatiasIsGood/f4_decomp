// src/f4staging/f4blk_141f20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141f21020
namespace f4m_141f21020 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f21020 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f21020 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f21020
template <>
void hkArray<Elem_141f21020, Alloc_141f21020>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f21020::get(), this, newCap, static_cast<int>(sizeof(Elem_141f21020)));
    }
    m_size = n;
}
}   // namespace f4m_141f21020

// @f4 0x141f21080
namespace f4m_141f21080 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f21080 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f21080 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f21080
template <>
void hkArray<Elem_141f21080, Alloc_141f21080>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f21080::get(), this, newCap, static_cast<int>(sizeof(Elem_141f21080)));
    }
    m_size = n;
}
}   // namespace f4m_141f21080

// @f4 0x141f210e0
namespace f4m_141f210e0 {
extern const __m128i DAT_142ea1b10;

struct hkSimdInt128 {
    __m128i value;
};

struct hkSimdInt256 {
    hkSimdInt128 m_hi;
    hkSimdInt128 m_lo;
};

extern "C" void FUN_141f1deb0(hkSimdInt256* obj);
extern "C" void FUN_141f1ed40(hkSimdInt256* obj, const hkSimdInt256& a, const hkSimdInt256& b);

// src: PC_PDB_2019 0x141f210e0
void FUN_141f210e0(hkSimdInt256* obj, const hkSimdInt256& a, const hkSimdInt256& b)
{
    hkSimdInt256 negB;
    __m128i hi = _mm_load_si128(&reinterpret_cast<const __m128i*>(&b)[0]);
    __m128i lo = _mm_load_si128(&reinterpret_cast<const __m128i*>(&b)[1]);
    __m128i mask = DAT_142ea1b10;
    hi = _mm_andnot_si128(hi, mask);
    lo = _mm_andnot_si128(lo, mask);
    _mm_store_si128(&reinterpret_cast<__m128i*>(&negB)[0], hi);
    _mm_store_si128(&reinterpret_cast<__m128i*>(&negB)[1], lo);
    FUN_141f1deb0(&negB);
    FUN_141f1ed40(obj, a, negB);
}
}   // namespace f4m_141f210e0

// @f4 0x141f21c30
namespace f4m_141f21c30 {
struct BitField_141f21c30 {
    uint8_t data[16];
};

void FUN_141f21c30(const BitField_141f21c30* source, BitField_141f21c30* dest)
{
    __m128i value = _mm_load_si128((const __m128i*)source->data);
    value = _mm_srli_si128(value, 6);
    __m128i high = _mm_slli_epi64(value, 0x3b);
    __m128i low = _mm_srli_epi64(value, 5);
    __m128 highShuffled = _mm_shuffle_ps(_mm_castsi128_ps(high), _mm_setzero_ps(), 0x4e);
    __m128i result = _mm_or_si128(_mm_castps_si128(highShuffled), low);
    _mm_store_si128((__m128i*)dest->data, result);
}
}   // namespace f4m_141f21c30

// @f4 0x141f21cc0
namespace f4m_141f21cc0 {
struct hkInt64Vector4
{
    __m128i m_quad;
    char pad[16];
};

struct hkSimdInt128
{
    __m128i m_quad;
};

// src: PC_PDB_2019 0x141f21cc0
void FUN_141f21cc0(const hkInt64Vector4* self, hkSimdInt128& x)
{
    __m128d v = _mm_load_pd((const double*)&self->m_quad);
    v = _mm_shuffle_pd(v, v, 1);
    _mm_store_si128(&x.m_quad, _mm_castpd_si128(v));
}
}   // namespace f4m_141f21cc0

// @f4 0x141f21cd0
namespace f4m_141f21cd0 {
template <int N>
class hkSimdInt
{
public:
    __m128i m_quad;
};

class hkInt64Vector4
{
public:
    // src: PC_PDB_2019 0x141f21cd0
    void storeZw(hkSimdInt<128>& x) const;

private:
    __m128i m_quadLow;  // 0x00
    __m128d m_quadHigh; // 0x10
};

void hkInt64Vector4::storeZw(hkSimdInt<128>& x) const
{
    x.m_quad = _mm_castpd_si128(_mm_shuffle_pd(m_quadHigh, m_quadHigh, 1));
}
}   // namespace f4m_141f21cd0

// @f4 0x141f21e30
namespace f4m_141f21e30 {
// src: PC_PDB_2019 0x141f21e30
struct SimdDouble
{
    double value;
    double pad;
};

union BitsVec
{
    uint64_t u;
    __m128d v;
};

void FUN_141f21e30(const SimdDouble* xIn, SimdDouble* ulpOut)
{
    __declspec(align(32)) __m128d slot;
    __m128d x = _mm_load_pd((const double*)xIn);
    double low = _mm_cvtsd_f64(x);
    uint64_t bits;
    memcpy(&bits, &low, 8);
    BitsVec* p = (BitsVec*)&slot;
    p->u = bits;
    uint64_t exponent = bits & 0x7ff0000000000000ULL;
    uint64_t result = exponent - 0x0340000000000000ULL;
    if ((int64_t)result < 0)
        result = 0;
    p->u = result;
    x = _mm_load_sd((const double*)&slot);
    x = _mm_shuffle_pd(x, x, 0);
    _mm_store_pd((double*)ulpOut, x);
}
}   // namespace f4m_141f21e30
