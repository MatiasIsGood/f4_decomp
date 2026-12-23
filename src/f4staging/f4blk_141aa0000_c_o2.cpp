// src/f4staging/f4blk_141aa0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141aac060
namespace f4m_141aac060 {
// Empty stub: returns immediately without touching any state.
void FUN_141aac060() {
}
}   // namespace f4m_141aac060

// @f4 0x141aac070
namespace f4m_141aac070 {
void FUN_141927fd0();

void FUN_141aac070(void)
{
    FUN_141927fd0();
    return;
}
}   // namespace f4m_141aac070

// @f4 0x141aac080
namespace f4m_141aac080 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141aac080(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aac080

// @f4 0x141aac0d0
namespace f4m_141aac0d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141927fd0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141aac0d0(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aac0d0

// @f4 0x141aac230
namespace f4m_141aac230 {
// src: PC_PDB_2019 0x141aac230
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i DAT_142db9ec0[1];
extern const __m128d DAT_142db9ed0[1];
extern const __m128d DAT_142db9ee0[1];
extern const __m128d DAT_142db9ef0[1];
extern const __m128d DAT_142db9f00[1];
extern const __m128d DAT_142db9f10[1];
extern const __m128d DAT_142db9f20[1];
extern const __m128d DAT_142db9f30[1];
extern const __m128d DAT_142db9f40[1];
extern const __m128d DAT_142db9f50[1];
extern const __m128d DAT_142db9f60[1];
extern const __m128d DAT_142db9f70[1];
extern const __m128d DAT_142db9f80[1];
extern const __m128d DAT_142dba070[1];
extern const __m128d DAT_142dba080[1];
extern const __m128d DAT_142dba090[1];
extern const __m128d DAT_142dba0a0[1];
extern const __m128d DAT_142dba0b0[1];
extern const __m128d DAT_142dba0c0[1];
extern const __m128d DAT_142dba0d0[1];
}

namespace hkMath {

__m128d twoSin(const __m128d& inX)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)DAT_142dba0d0, inX);
	__m128d sign_bit = _mm_and_pd( *(__m128d*)DAT_142dba0d0, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)DAT_142dba070);

	__m128i one = *(__m128i*)DAT_142db9ec0;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);

	__m128i emm0 = _mm_and_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d swap_sign_bit = _mm_castsi128_pd(emm0);
	sign_bit = _mm_xor_pd(sign_bit, swap_sign_bit);



	__m128d xmm1 = *(__m128d*)DAT_142dba080;
	__m128d xmm2 = *(__m128d*)DAT_142dba090;
	__m128d xmm3 = *(__m128d*)DAT_142dba0a0;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)DAT_142db9f30;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f40);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f50);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f60);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f70);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f80);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)DAT_142dba0b0);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)DAT_142dba0c0);


	__m128d y2 = *(__m128d*)DAT_142db9ed0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9ee0);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9ef0);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f00);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f10);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f20);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);








	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);
	y2 = _mm_and_pd(poly_mask, y2);
	y = _mm_andnot_pd(poly_mask, y);
	y = _mm_or_pd(y,y2);

	y = _mm_min_pd(y, *(__m128d*)DAT_142dba0c0);


	y = _mm_xor_pd(y, sign_bit);

	return y;
}
}  // namespace hkMath
}   // namespace f4m_141aac230

// @f4 0x141aac400
namespace f4m_141aac400 {
// src: PC_PDB_2019 0x141aac400
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i DAT_142db9ec0[1];
extern const __m128d DAT_142db9ed0[1];
extern const __m128d DAT_142db9ee0[1];
extern const __m128d DAT_142db9ef0[1];
extern const __m128d DAT_142db9f00[1];
extern const __m128d DAT_142db9f10[1];
extern const __m128d DAT_142db9f20[1];
extern const __m128d DAT_142db9f30[1];
extern const __m128d DAT_142db9f40[1];
extern const __m128d DAT_142db9f50[1];
extern const __m128d DAT_142db9f60[1];
extern const __m128d DAT_142db9f70[1];
extern const __m128d DAT_142db9f80[1];
extern const __m128d DAT_142dba070[1];
extern const __m128d DAT_142dba080[1];
extern const __m128d DAT_142dba090[1];
extern const __m128d DAT_142dba0a0[1];
extern const __m128d DAT_142dba0b0[1];
extern const __m128d DAT_142dba0c0[1];
extern const __m128d DAT_142dba0d0[1];
}

namespace hkMath {

__m128d twoCos(const __m128d& inX)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)DAT_142dba0d0, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)DAT_142dba070);

	__m128i one = *(__m128i*)DAT_142db9ec0;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);
	emm2 = _mm_sub_epi32(emm2, two);

	__m128i emm0 = _mm_andnot_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d sign_bit = _mm_castsi128_pd(emm0);



	__m128d xmm1 = *(__m128d*)DAT_142dba080;
	__m128d xmm2 = *(__m128d*)DAT_142dba090;
	__m128d xmm3 = *(__m128d*)DAT_142dba0a0;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)DAT_142db9f30;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f40);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f50);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f60);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f70);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f80);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)DAT_142dba0b0);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)DAT_142dba0c0);


	__m128d y2 = *(__m128d*)DAT_142db9ed0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9ee0);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9ef0);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f00);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f10);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f20);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);








	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);
	y2 = _mm_and_pd(poly_mask, y2);
	y = _mm_andnot_pd(poly_mask, y);
	y = _mm_or_pd(y,y2);

	y = _mm_min_pd(y, *(__m128d*)DAT_142dba0c0);


	y = _mm_xor_pd(y, sign_bit);

	return y;
}
}  // namespace hkMath
}   // namespace f4m_141aac400

// @f4 0x141aac5b0
namespace f4m_141aac5b0 {
// src: PC_PDB_2019 0x141aac5b0
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i DAT_142db9ec0[1];
extern const __m128d DAT_142db9ed0[1];
extern const __m128d DAT_142db9ee0[1];
extern const __m128d DAT_142db9ef0[1];
extern const __m128d DAT_142db9f00[1];
extern const __m128d DAT_142db9f10[1];
extern const __m128d DAT_142db9f20[1];
extern const __m128d DAT_142db9f30[1];
extern const __m128d DAT_142db9f40[1];
extern const __m128d DAT_142db9f50[1];
extern const __m128d DAT_142db9f60[1];
extern const __m128d DAT_142db9f70[1];
extern const __m128d DAT_142db9f80[1];
extern const __m128d DAT_142dba070[1];
extern const __m128d DAT_142dba080[1];
extern const __m128d DAT_142dba090[1];
extern const __m128d DAT_142dba0a0[1];
extern const __m128d DAT_142dba0b0[1];
extern const __m128d DAT_142dba0c0[1];
extern const __m128d DAT_142dba0d0[1];
}

namespace hkMath {

void twoSinCos(const __m128d& inX, __m128d& s, __m128d& c)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)DAT_142dba0d0, inX);
	__m128d sign_bit_sin = _mm_and_pd( *(__m128d*)DAT_142dba0d0, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)DAT_142dba070);

	__m128i one = *(__m128i*)DAT_142db9ec0;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);

	__m128i emm4 = emm2;
	emm4 = _mm_sub_epi32(emm4, two);
	emm4 = _mm_andnot_si128(emm4, four);
	emm4 = _mm_slli_epi32(emm4, 29);
	emm4 = _mm_move_epi64(emm4);
	emm4 = _mm_shuffle_epi32(emm4, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d sign_bit_cos = _mm_castsi128_pd(emm4);


	__m128i emm0 = _mm_and_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));



	__m128d xmm1 = *(__m128d*)DAT_142dba080;
	__m128d xmm2 = *(__m128d*)DAT_142dba090;
	__m128d xmm3 = *(__m128d*)DAT_142dba0a0;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)DAT_142db9f30;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f40);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f50);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f60);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f70);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)DAT_142db9f80);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)DAT_142dba0b0);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)DAT_142dba0c0);


	__m128d y2 = *(__m128d*)DAT_142db9ed0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9ee0);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9ef0);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f00);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f10);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)DAT_142db9f20);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);


	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);


	__m128d ysin2 = _mm_and_pd(poly_mask, y2);
	__m128d ysin1 = _mm_andnot_pd(poly_mask, y);
	y2 = _mm_sub_pd(y2,ysin2);
	y = _mm_sub_pd(y, ysin1);

	xmm1 = _mm_add_pd(ysin1,ysin2);
	xmm2 = _mm_add_pd(y,y2);


	xmm1 = _mm_min_pd(xmm1, *(__m128d*)DAT_142dba0c0);
	xmm2 = _mm_min_pd(xmm2, *(__m128d*)DAT_142dba0c0);


	s = _mm_xor_pd(xmm1, sign_bit_sin);
	c = _mm_xor_pd(xmm2, sign_bit_cos);
}
}  // namespace hkMath
}   // namespace f4m_141aac5b0

// @f4 0x141aac7d0
namespace f4m_141aac7d0 {
// src: PC_PDB_2019 0x141aac7d0
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128d DAT_142dba060[1];
extern const __m128d DAT_142dba0c0[1];
extern const __m128d DAT_142dba0d0[1];
extern const __m128d DAT_142e06be0[1];
extern const __m128d DAT_142e06bf0[1];
extern const __m128d DAT_142e06c00[1];
extern const __m128d DAT_142e06c10[1];
extern const __m128d DAT_142e06c20[1];
extern const __m128d DAT_142e06c30[1];
extern const __m128d DAT_142e06c40[1];
extern const __m128d DAT_142e06c50[1];
extern const __m128d DAT_142e06c60[1];
extern const __m128d DAT_142e06c70[1];
extern const __m128d DAT_142e06c80[1];
extern const __m128d DAT_142e06c90[1];
extern const __m128d DAT_142e06ca0[1];
extern const __m128d DAT_142e06cb0[1];
extern const __m128d DAT_142e06cc0[1];
extern const __m128d DAT_142e06cd0[1];
extern const __m128d DAT_142e06ce0[1];
extern const __m128d DAT_142e06cf0[1];
extern const __m128d DAT_142e06d00[1];
extern const __m128d DAT_142e06d10[1];
extern const __m128d DAT_142e06d20[1];
extern const __m128d DAT_142e06d30[1];
extern const __m128d DAT_142e06d40[1];
}

namespace hkMath {

__m128d twoAsin(const __m128d& xx)
{


	__m128d a = _mm_andnot_pd( *(__m128d*)DAT_142dba0d0, xx); a = _mm_min_pd(*(__m128d*)DAT_142dba0c0,a);
	__m128d sign = _mm_and_pd(*(__m128d*)DAT_142dba0d0, xx);


	__m128d lessLimit = _mm_cmplt_pd(a,*(__m128d*)DAT_142e06be0);

	__m128d selectGT = _mm_cmpgt_pd(a, *(__m128d*)DAT_142e06bf0);


	__m128d zGT;
	{
		__m128d zz = _mm_sub_pd(*(__m128d*)DAT_142dba0c0, a);

		__m128d polR = _mm_mul_pd(*(__m128d*)DAT_142e06c10, zz);
		polR = _mm_add_pd(polR, *(__m128d*)DAT_142e06c20);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)DAT_142e06c30);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)DAT_142e06c40);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)DAT_142e06c50);
		polR = _mm_mul_pd(polR, zz);

		__m128d polS = zz;
		polS = _mm_add_pd(polS, *(__m128d*)DAT_142e06c60);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)DAT_142e06c70);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)DAT_142e06c80);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)DAT_142e06c90);

		__m128d p = _mm_div_pd(polR,polS);
		zz = _mm_sqrt_pd(_mm_add_pd(zz,zz));
		zGT = _mm_sub_pd(*(__m128d*)DAT_142dba060, zz);
		zz = _mm_sub_pd(_mm_mul_pd(zz,p),*(__m128d*)DAT_142e06c00);
		zGT = _mm_sub_pd(zGT,zz);
		zGT = _mm_add_pd(zGT, *(__m128d*)DAT_142dba060);
	}


	__m128d zLT;
	{
		__m128d zz = _mm_mul_pd(a,a);

		__m128d polP = _mm_mul_pd(*(__m128d*)DAT_142e06ca0, zz);
		polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06cb0);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06cc0);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06cd0);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06ce0);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06cf0);
		polP = _mm_mul_pd(polP, zz);

		__m128d polQ = zz;
		polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d00);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d10);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d20);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d30);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d40);

		zLT = _mm_div_pd(polP,polQ);
		zLT = _mm_mul_pd(a,zLT);
		zLT = _mm_add_pd(a,zLT);
	}

	__m128d z;





	z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT),_mm_and_pd(selectGT, zGT));
	z = _mm_or_pd(_mm_andnot_pd(lessLimit, z),_mm_and_pd(lessLimit, a));


	z = _mm_xor_pd(z, sign);

	return z;
}
}  // namespace hkMath
}   // namespace f4m_141aac7d0

// @f4 0x141aacfd0
namespace f4m_141aacfd0 {
class hkSimdDouble64
{
public:
    void setFromFloat(const double& x) { m_real = _mm_load1_pd(&x); }

    __m128d m_real;
};

class hkVector4d
{
public:
    __m128d m_quad[2];
};

class hkQuaterniond
{
public:
    void setAxisAngle(const hkVector4d& axis, double angle);
    void setAxisAngle(const hkVector4d& axis, const hkSimdDouble64& angle);
    hkVector4d m_vec;
};

// src: PC_PDB_2019 0x141aacfd0
void hkQuaterniond::setAxisAngle(const hkVector4d& axis, double angle)
{
    hkSimdDouble64 a;
    a.setFromFloat(angle);
    setAxisAngle(axis, a);
}
}   // namespace f4m_141aacfd0
