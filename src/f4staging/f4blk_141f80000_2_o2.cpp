// src/f4staging/f4blk_141f80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f82920
namespace f4m_141f82920 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142e87e38[];extern void* DAT_142c4a7c0[];
struct ArrayOwner{void* vtable;unsigned long long unk08,unk10;ArrayStorage first,second,third;void FUN_141f82920();};
void ArrayOwner::FUN_141f82920(){vtable=DAT_142e87e38;third.release(64);second.release(1);first.release(2);vtable=DAT_142c4a7c0;}
}   // namespace f4m_141f82920

// @f4 0x141f82a00
namespace f4m_141f82a00 {
extern "C" void FUN_1418118c0(void* self);
extern "C" void FUN_141f83180(void* self, void* a, void* b, uint8_t c);
extern "C" void FUN_141811930(void* self);

extern "C" void FUN_141f82a00(void* a, void* b, uint8_t c)
{
    uint8_t buf[0x30];
    FUN_1418118c0(buf);
    FUN_141f83180(buf, a, b, c);
    FUN_141811930(buf);
}
}   // namespace f4m_141f82a00

// @f4 0x141f82a60
namespace f4m_141f82a60 {
// Builds a temporary 0x30-byte object, fills it from a_source/a_arg (FUN_141f83180), hands it to a_target
// (FUN_14181b1e0) and destroys it.

struct Temp141f82a60
{
	void FUN_1418118c0() throw();
	void FUN_141811930() throw();
	void FUN_141f83180(void* a_source, void* a_arg, bool a_flag) throw();
	void FUN_14181b1e0(void* a_target) throw();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
};

void FUN_141f82a60(void* a_source, void* a_arg, void* a_target, bool a_flag)
{
	Temp141f82a60 temp;
	temp.FUN_1418118c0();
	temp.FUN_141f83180(a_source, a_arg, a_flag);
	temp.FUN_14181b1e0(a_target);
	temp.FUN_141811930();
}
}   // namespace f4m_141f82a60

// @f4 0x141f82d50
namespace f4m_141f82d50 {
struct Mat4_141f82d50
{
    __m128 r0, r1, r2, r3;
};

struct Out_141f82d50
{
    char pad[0x50];
    char sub[0x40];     // 0x50
    Mat4_141f82d50 m;   // 0x90
};

void FUN_1416550a0(Out_141f82d50* out, void* src, uint32_t size) throw();
void FUN_141507990(void* dst, const Mat4_141f82d50* m) throw();

Out_141f82d50* FUN_141f82d50(void* src, const Mat4_141f82d50* m, Out_141f82d50* out)
{
    FUN_1416550a0(out, src, 0x120);
    out->m = *m;
    FUN_141507990(out->sub, m);
    return out;
}
}   // namespace f4m_141f82d50

// @f4 0x141f82dc0
namespace f4m_141f82dc0 {
// A ray-clipping volume: the two traversal paths (grid and cell list) share
// its transform, bounds and cell storage. The grid side length sits at 0x110.
struct ClipVolume {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint16_t gridSide110;
};

void FUN_141f83280(ClipVolume* volume, const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out);
void FUN_141f83650(ClipVolume* volume, const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out);

// Clips the ray against the volume, choosing the grid walk for volumes wider
// than one cell and the flat cell list otherwise.
void FUN_141f82dc0(ClipVolume* volume, const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out) {
    if (volume->gridSide110 > 1) {
        FUN_141f83280(volume, origin, extent, unkR9, unkStack1, unkStack2, out);
    } else {
        FUN_141f83650(volume, origin, extent, unkR9, unkStack1, unkStack2, out);
    }
}
}   // namespace f4m_141f82dc0

// @f4 0x141f82e80
namespace f4m_141f82e80 {
int FUN_1420107e0(const __m128* point, const __m128* a, const __m128* b, const __m128* c);

// True when the point transformed by the matrix has no positive component.
inline bool IsTransformedNonPositive(const __m128* point, const __m128* matrix)
{
    __m128 v = *point;
    __m128 result = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), matrix[1]);
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), matrix[0]));
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), matrix[2]));
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xFF), matrix[3]));
    if (_mm_movemask_ps(_mm_cmple_ps(result, _mm_setzero_ps())) == 0xF)
        return true;
    return false;
}

// True when the point passes the triangle test against any face of the tetrahedron abcd, or, failing that, when the
// point transformed by the matrix has no positive component.
bool FUN_141f82e80(const __m128* point, const __m128* a, const __m128* b, const __m128* c, const __m128* d,
                   const __m128* matrix)
{
    if (FUN_1420107e0(point, a, b, c))
        return true;
    if (FUN_1420107e0(point, b, c, d))
        return true;
    if (FUN_1420107e0(point, c, d, a))
        return true;
    if (FUN_1420107e0(point, a, b, d))
        return true;
    return IsTransformedNonPositive(point, matrix);
}
}   // namespace f4m_141f82e80

// @f4 0x141f82f60
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f82f60 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf  DAT_142db9eb0

extern const __declspec(align(16)) int DAT_142db9ea0[4];
extern const __declspec(align(16)) int DAT_142db9eb0[4];

// src: PC_PDB_2019 0x141f82f60
void _getPlaneEquation(
    const hkVector4f* v0, const hkVector4f* v1, const hkVector4f* v2,
    const hkVector4f* inPoint, hkVector4f* planeEquation)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 second = _mm_sub_ps(v1->m_quad, v0->m_quad);
    __m128 first = _mm_sub_ps(v2->m_quad, v1->m_quad);

    __m128 shFirst = _mm_shuffle_ps(first, first, 0xc9);
    __m128 shSecond = _mm_shuffle_ps(second, second, 0xc9);
    __m128 c0 = _mm_mul_ps(shFirst, second);
    __m128 c1 = _mm_mul_ps(shSecond, first);
    __m128 cross = _mm_shuffle_ps(_mm_sub_ps(c0, c1), _mm_sub_ps(c0, c1), 0xc9);

    __m128 sq = _mm_mul_ps(cross, cross);
    __m128 s0 = _mm_shuffle_ps(sq, sq, 0);
    __m128 s1 = _mm_shuffle_ps(sq, sq, 0x55);
    __m128 s2 = _mm_shuffle_ps(sq, sq, 0xaa);
    __m128 len2 = _mm_add_ps(_mm_add_ps(s1, s0), s2);

    __m128 negLen = _mm_sub_ps(zero, len2);
    __m128 r = _mm_rsqrt_ps(len2);
    __m128 maskLE = _mm_cmple_ps(len2, zero);
    __m128 maskGT = _mm_cmplt_ps(negLen, zero);
    __m128 y = _mm_mul_ps(_mm_mul_ps(r, len2), r);
    __m128 scale = _mm_mul_ps(r, *(__m128*)DAT_142db9eb0);
    __m128 refine = _mm_mul_ps(_mm_sub_ps(*(__m128*)DAT_142db9ea0, y), scale);

    __m128 normal = _mm_and_ps(_mm_mul_ps(_mm_andnot_ps(maskLE, refine), cross), maskGT);
    __m128 inv = _mm_andnot_ps(maskGT, cross);
    normal = _mm_or_ps(normal, inv);
    planeEquation->m_quad = normal;

    __m128 prod = _mm_mul_ps(v0->m_quad, normal);
    __m128 d0 = _mm_shuffle_ps(prod, prod, 0);
    __m128 d1 = _mm_shuffle_ps(prod, prod, 0x55);
    __m128 d2 = _mm_shuffle_ps(prod, prod, 0xaa);
    __m128 negDot = _mm_sub_ps(zero, _mm_add_ps(_mm_add_ps(d1, d0), d2));
    _mm_store_ss((float*)((char*)&planeEquation->m_quad + 12), negDot);

    // Apply the inPoint sign flip through the SDK helpers.
    hkSimdFloat32 dist = planeEquation->dot4xyz1(*inPoint);
    planeEquation->setFlipSign(*planeEquation, -dist);
}
}   // namespace f4m_141f82f60
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
