// src/f4staging/f4blk_141570000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>

// @f4 0x14157b010
namespace f4m_14157b010 {
extern "C" const __m128 DAT_142db9da0;
extern "C" const __m128 DAT_142db9db0;
extern "C" const __m128 DAT_142db9dc0;
extern "C" const __m128 DAT_142db9dd0;
extern "C" const __m128 DAT_142db9de0;
extern "C" const __m128 DAT_142db9df0;
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142db9e50;
extern "C" const __m128 DAT_142db9e60;
extern "C" const __m128 DAT_142db9e70;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128i DAT_142db9ec0;

namespace hkMath {

__forceinline __m128 quadCosInl_14157b010(const __m128& inX) {
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = DAT_142db9dd0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9de0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9df0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, DAT_142db9eb0);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, DAT_142db9e80);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x14157b010
namespace hkMath {
float cos_14157b010(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_14157b010(rr));
}

}  // namespace hkMath
}   // namespace f4m_14157b010

// @f4 0x14157b1b0
namespace f4m_14157b1b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x9f];
    unsigned char mb0; // +0xb0
};

void FUN_1415de050(void*, void*);
void FUN_1415df270(void*, unsigned char);

void FUN_14157b1b0(Object* apArg1, unsigned char apArg2)
{
    FUN_1415df270(&apArg1->m60->mb0, apArg2);
    if (apArg2 != 0)
    {
        FUN_1415de050(&apArg1->m60->m10, &apArg1->m60->mb0);
    }
}
}   // namespace f4m_14157b1b0

// @f4 0x14157b230
namespace f4m_14157b230 {
// src: PC_PDB_2019 0x14157b230
// hknpCompressedMeshShape::createShapeKeyMask
extern "C" DWORD DAT_145b02960;
class hkLifoAllocator { public: virtual void* allocateFromNewSlab(int); virtual void* allocate(int); };
struct hkThreadTls { char p[0x58]; hkLifoAllocator* m_lifoAllocator; };
struct hkContainerHeapAllocator {};
template<class T,class A> class hkArray {
public:
  T* m_data; int m_count; int m_cap;
  hkArray() throw() : m_data(0), m_count(0), m_cap(0x80000000) {}
};
class hkcdStaticMeshTreeBase { public: void initializeFilter(hkArray<unsigned int,hkContainerHeapAllocator>&) const; };
struct hknpCompressedMeshShapeData { char p[0x10]; hkcdStaticMeshTreeBase m_tree; };
class hknpShapeKeyMask;
class hknpCompressedMeshShape {
  char p[0x58];
public:
  hknpCompressedMeshShapeData* m_data;
  virtual hknpShapeKeyMask* createShapeKeyMask() const;
};
class hknpShapeKeyMask { public: virtual ~hknpShapeKeyMask(); };
namespace hknpCompressedMeshShapeInternals {
class KeyMask : public hknpShapeKeyMask {
public:
  static void* operator new(size_t n) throw() {
    hkThreadTls* t = (hkThreadTls*)TlsGetValue(DAT_145b02960);
    return t->m_lifoAllocator->allocate(0x20);
  }
  KeyMask(const hknpCompressedMeshShape* s) throw() {
    m_shape = s;
    s->m_data->m_tree.initializeFilter(m_array);
  }
private:
  const hknpCompressedMeshShape* m_shape;
  hkArray<unsigned int,hkContainerHeapAllocator> m_array;
};
}
hknpShapeKeyMask* hknpCompressedMeshShape::createShapeKeyMask() const {
  return new hknpCompressedMeshShapeInternals::KeyMask(this);
}
}   // namespace f4m_14157b230
