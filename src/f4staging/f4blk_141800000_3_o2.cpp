// src/f4staging/f4blk_141800000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141803180
namespace f4m_141803180 {
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9e90;
extern const __m128 DAT_142dcaef0;
extern const __m128 DAT_142dcaf00;
extern const __m128 DAT_142dcaf10;
extern const __m128 DAT_142dcaf20;
extern const __m128 DAT_142dcaf30;
extern const __m128 DAT_142dcaf40;
extern const __m128 DAT_142dcaf50;
extern const __m128 DAT_142dcaf60;

namespace hkMath
{
	// src: PC_PDB_2019 0x141803180
	__m128 __cdecl quadAtan(const __m128& inX)
	{
		__m128 x = inX;

		__m128 sign = _mm_and_ps(DAT_142db9e00, x);
		__m128 xabs = _mm_andnot_ps(DAT_142db9e00, x);

		const __m128 rb = _mm_rcp_ps(x);
		const __m128 rbr = _mm_mul_ps(x, rb);
		const __m128 d = _mm_sub_ps(DAT_142db9e90, rbr);
		__m128 inv_x = _mm_mul_ps(rb, d);
		inv_x = _mm_xor_ps(inv_x, DAT_142db9e00);

		__m128 select = _mm_cmpgt_ps(xabs, DAT_142db9e80);

		sign = _mm_or_ps(sign, DAT_142db9e30);
		__m128 bias = _mm_and_ps(sign, select);

		x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

		__m128 z = _mm_mul_ps(x, x);
		__m128 zm = _mm_mul_ps(z, x);
		bias = _mm_add_ps(bias, x);

		__m128 y = _mm_add_ps(_mm_mul_ps(z, DAT_142dcaef0), DAT_142dcaf00);
		__m128 z0 = _mm_add_ps(z, DAT_142dcaf10);
		__m128 z1 = _mm_add_ps(z, DAT_142dcaf30);
		__m128 z2 = _mm_add_ps(z, DAT_142dcaf50);
		__m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), DAT_142dcaf20);
		__m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), DAT_142dcaf40);
		__m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), DAT_142dcaf60);
		y = _mm_mul_ps(zm, y);
		y0 = _mm_mul_ps(y1, y0);
		y2 = _mm_mul_ps(y, y2);
		y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

		return y0;
	}
}
}   // namespace f4m_141803180

// @f4 0x1418033f0
namespace f4m_1418033f0 {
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

// src: PC_PDB_2019 0x1418033f0
void quadSinCos_1418033f0(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, DAT_142db9e00);

    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(xmm1, x);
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
    __m128 tmp = DAT_142db9eb0;
    tmp = _mm_mul_ps(tmp, z);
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

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, DAT_142db9e80);
    ys = _mm_min_ps(ys, DAT_142db9e80);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace f4m_1418033f0

// @f4 0x141803570
namespace f4m_141803570 {
// src: PC_PDB_2019 0x141803570 (hkMath::quadAsin, a copy inlined into hkGeometryProcessing.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 DAT_142db9e00;   // sign mask (0x80000000)
extern const __m128 DAT_142db9e30;   // pi / 2
extern const __m128 DAT_142db9e80;   // 1.0f
extern const __m128 DAT_142db9eb0;   // 0.5f
extern const __m128 DAT_142dcaf70;   // linearLimit
extern const __m128 DAT_142dcaf80;   // coeff4
extern const __m128 DAT_142dcaf90;   // coeff3
extern const __m128 DAT_142dcafa0;   // coeff2
extern const __m128 DAT_142dcafb0;   // coeff1
extern const __m128 DAT_142dcafc0;   // coeff0

namespace hkMath
{
    __m128 quadAsin_141803570(__m128 xx);
}

__m128 hkMath::quadAsin_141803570(__m128 xx)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, xx);
    const __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    x = _mm_min_ps(DAT_142db9e80, x);

    const __m128 linearMask = _mm_cmplt_ps(x, DAT_142dcaf70);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, x), DAT_142db9eb0);
    const __m128 bigMask = _mm_cmplt_ps(DAT_142db9eb0, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(DAT_142dcaf80, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dcaf90), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dcafa0), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dcafb0), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dcafc0), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace f4m_141803570

// @f4 0x141803670
namespace f4m_141803670 {
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e30;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128 DAT_142dcaf70;
extern "C" const __m128 DAT_142dcaf80;
extern "C" const __m128 DAT_142dcaf90;
extern "C" const __m128 DAT_142dcafa0;
extern "C" const __m128 DAT_142dcafb0;
extern "C" const __m128 DAT_142dcafc0;

namespace hkMath {

// src: PC_PDB_2019 0x141803670
__m128 quadAcos_141803670(__m128 xx) {
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, xx);
    __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    __m128 one = DAT_142db9e80;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, DAT_142dcaf70);
    __m128 half = DAT_142db9eb0;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, DAT_142dcaf80);
    p = _mm_add_ps(p, DAT_142dcaf90);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcafa0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcafb0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcafc0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = DAT_142db9e30;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_141803670

// @f4 0x141803990
namespace f4m_141803990 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern "C" hkResult FUN_1414d7140(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

struct hkVector4f
{
    float m_quad[4];
};

struct hkGeometry
{
    char pad00[0x10];
    hkVector4f* m_vertices;
    int m_vertexCount;
    int m_vertexCapacity;
    int* m_triangles;
    int m_triangleCount;
    int m_triangleCapacity;
};

namespace hkGeometryProcessing
{
    struct SurfaceSampler
    {
        struct Element
        {
            hkVector4f m_position;
            int m_index;
        };

        Element* m_elements;
        int m_elementCount;
        int m_elementCapacity;
        float m_domain;

        void addElement(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index);
        void addGeometry(const hkGeometry& geometry, int baseIndex);
    };
}

extern "C" void FUN_141803a50(hkGeometryProcessing::SurfaceSampler* sampler, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index);

// src: PC_PDB_2019 0x141803990
void hkGeometryProcessing::SurfaceSampler::addGeometry(const hkGeometry& geometry, int baseIndex)
{
    int required = m_elementCount + geometry.m_triangleCount;
    int capacity = m_elementCapacity & 0x3fffffff;
    if (capacity < required)
    {
        int doubled = capacity + capacity;
        hkResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, this, required < doubled ? doubled : required, 8);
    }

    for (int i = 0; i < geometry.m_triangleCount; ++i)
    {
        int* triangle = geometry.m_triangles + i * 4;
        FUN_141803a50(
            this,
            geometry.m_vertices[triangle[0]],
            geometry.m_vertices[triangle[1]],
            geometry.m_vertices[triangle[2]],
            i + baseIndex);
    }
}
}   // namespace f4m_141803990

// @f4 0x141803f40
namespace f4m_141803f40 {
struct hkGeometryProcessing
{
	static hkSimdFloat32 squaredDistanceFromPointToLine(hkVector4f const& p, hkVector4f const& p0, hkVector4f const& p1, hkSimdFloat32& toi);
};

// src: PC_PDB_2019 0x141803f40
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToLine(hkVector4f const& p, hkVector4f const& p0, hkVector4f const& p1, hkSimdFloat32& toi)
{
	hkVector4f diff;
	diff.setSub(p0, p);
	hkVector4f dir;
	dir.setSub(p1, p0);
	hkSimdFloat32 ratio = diff.dot<3>(dir) / dir.lengthSquared<3>();
	hkSimdFloat32 zero;
	zero.setZero();
	toi = zero - ratio;
	toi.setClamped(toi, zero, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkVector4f closest;
	closest.setAddMul(diff, dir, toi);
	return closest.lengthSquared<3>();
}
}   // namespace f4m_141803f40
