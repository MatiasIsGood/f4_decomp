// src/f4staging/f4blk_141690000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x14169e060
namespace f4m_14169e060 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e060 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e060 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e060 FUN_14169e060() const;
};

// src: reasoned; broadcasts lane 1 of row 1. Name unknown.
Vector_14169e060 Matrix_14169e060::FUN_14169e060() const
{
    Vector_14169e060 r;
    r.v = _mm_shuffle_ps(row1, row1, 0x55);
    return r;
}
}   // namespace f4m_14169e060

// @f4 0x14169e070
namespace f4m_14169e070 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e070 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e070 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e070 FUN_14169e070() const;
};

// src: reasoned; broadcasts lane 1 of row 2. Name unknown.
Vector_14169e070 Matrix_14169e070::FUN_14169e070() const
{
    Vector_14169e070 r;
    r.v = _mm_shuffle_ps(row2, row2, 0x55);
    return r;
}
}   // namespace f4m_14169e070

// @f4 0x14169e080
namespace f4m_14169e080 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e080 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e080 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e080 FUN_14169e080() const;
};

// src: reasoned; broadcasts lane 2 of row 2. Name unknown.
Vector_14169e080 Matrix_14169e080::FUN_14169e080() const
{
    Vector_14169e080 r;
    r.v = _mm_shuffle_ps(row2, row2, 0xaa);
    return r;
}
}   // namespace f4m_14169e080

// @f4 0x14169e090
namespace f4m_14169e090 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e090 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e090 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e090 FUN_14169e090() const;
};

// src: reasoned; broadcasts lane 0 of row 1. Name unknown.
Vector_14169e090 Matrix_14169e090::FUN_14169e090() const
{
    Vector_14169e090 r;
    r.v = _mm_shuffle_ps(row1, row1, 0);
    return r;
}
}   // namespace f4m_14169e090

// @f4 0x14169e0a0
namespace f4m_14169e0a0 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e0a0 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e0a0 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e0a0 FUN_14169e0a0() const;
};

// src: reasoned; broadcasts lane 0 of row 2. Name unknown.
Vector_14169e0a0 Matrix_14169e0a0::FUN_14169e0a0() const
{
    Vector_14169e0a0 r;
    r.v = _mm_shuffle_ps(row2, row2, 0);
    return r;
}
}   // namespace f4m_14169e0a0

// @f4 0x14169e0b0
namespace f4m_14169e0b0 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e0b0 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e0b0 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e0b0 FUN_14169e0b0() const;
};

// src: reasoned; broadcasts lane 0 of row 0. Name unknown.
Vector_14169e0b0 Matrix_14169e0b0::FUN_14169e0b0() const
{
    Vector_14169e0b0 r;
    r.v = _mm_shuffle_ps(row0, row0, 0);
    return r;
}
}   // namespace f4m_14169e0b0

// @f4 0x14169e0c0
namespace f4m_14169e0c0 {
// src: reasoned - compares the low vector component using the unordered less-or-equal scalar intrinsic.
bool IsLowComponentLessOrEqual(const __m128* left, const __m128* right)
{
    return _mm_ucomile_ss(*left, *right) != 0;
}
}   // namespace f4m_14169e0c0

// @f4 0x14169e0d0
namespace f4m_14169e0d0 {
struct PackedVector3 {
    __m128 x;
    __m128 y;
    __m128 z;
};

// src: reasoned name from accumulating three packed components after scaling them lane by lane.
void AccumulateScaledPackedVector3(PackedVector3* sum, const __m128* scale, const PackedVector3* increment)
{
    sum->x = _mm_add_ps(_mm_mul_ps(*scale, increment->x), sum->x);
    sum->y = _mm_add_ps(_mm_mul_ps(*scale, increment->y), sum->y);
    sum->z = _mm_add_ps(_mm_mul_ps(*scale, increment->z), sum->z);
}
}   // namespace f4m_14169e0d0

// @f4 0x14169e100
namespace f4m_14169e100 {
// hkMatrix3UtilImpl<float>::_computeTransposeMul(const hkMatrix3f&, const hkMatrix3f&, hkMatrix3f&)
// src: PC_PDB_2019 0x14169e100 (function name)
// src: Havok 2013.2.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h, hkMatrix3Util.inl (hkMatrix3UtilImpl, _computeTransposeMul)
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h, hkMatrix3Util.inl (every line used here reads the same)

template <typename FT>
class hkMatrix3UtilImpl
{
public:
    /// Sets aTb = Transpose(a) * b.
    static void __cdecl _computeTransposeMul(const typename hkRealTypes<FT>::Matrix3& a, const typename hkRealTypes<FT>::Matrix3& b, typename hkRealTypes<FT>::Matrix3& aTb);
};

template <>
void hkMatrix3UtilImpl<hkFloat32>::_computeTransposeMul(const hkRealTypes<hkFloat32>::Matrix3& a, const hkRealTypes<hkFloat32>::Matrix3& b, hkRealTypes<hkFloat32>::Matrix3& aTb)
{
    hkRealTypes<hkFloat32>::Vector c0, c1, c2;
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<0>(), a.getColumn<1>(), b.getColumn<0>(), a.getColumn<2>(), b.getColumn<0>(), c0);
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<1>(), a.getColumn<1>(), b.getColumn<1>(), a.getColumn<2>(), b.getColumn<1>(), c1);
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<2>(), a.getColumn<1>(), b.getColumn<2>(), a.getColumn<2>(), b.getColumn<2>(), c2);

    aTb.setCols(c0, c1, c2);
}
}   // namespace f4m_14169e100

// @f4 0x14169e280
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14169e280 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo
#undef g_vectorfConstants

// src: PC_PDB_2019 0x14169e280
void FUN_14169e280(hkMatrix3f* matrix, const hkMatrix3f& src)
{
    const hkMatrix3f input(src);
    const hkVector4f& col0 = input.getColumn<0>();
    const hkVector4f& col1 = input.getColumn<1>();
    const hkVector4f& col2 = input.getColumn<2>();

    hkVector4f cofactor0;
    hkVector4f cofactor1;
    hkVector4f cofactor2;
    cofactor0.setCross(col1, col2);
    cofactor1.setCross(col2, col0);
    cofactor2.setCross(col0, col1);

    const hkSimdFloat32 determinant = col0.dot<3>(cofactor0);
    hkSimdFloat32 absDeterminant;
    absDeterminant.setAbs(determinant);

    hkVector4f absCol0;
    hkVector4f absCol1;
    hkVector4f absCol2;
    absCol0.setAbs(col0);
    absCol1.setAbs(col1);
    absCol2.setAbs(col2);

    const hkSimdFloat32 tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
                                    absCol0.horizontalAdd<3>() * absCol1.horizontalAdd<3>() *
                                    absCol2.horizontalAdd<3>();
    const hkVector4fComparison isInvertible = absDeterminant.greater(tolerance);

    hkSimdFloat32 inverseDeterminant;
    inverseDeterminant.setReciprocal(determinant);
    inverseDeterminant.zeroIfFalse(isInvertible);

    matrix->getColumn<0>().setMul(cofactor0, inverseDeterminant);
    matrix->getColumn<1>().setMul(cofactor1, inverseDeterminant);
    matrix->getColumn<2>().setMul(cofactor2, inverseDeterminant);
}
}   // namespace f4m_14169e280
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14169e4a0
namespace f4m_14169e4a0 {
struct Stream_14169e4a0 {
    char data[0x30];
};

struct Options_14169e4a0 {
    uint8_t flag;
    char data[0xf];
};

void FUN_1418118c0(Stream_14169e4a0* self) throw();
void FUN_141811930(Stream_14169e4a0* self) throw();
void FUN_141811850(Options_14169e4a0* self) throw();
int FUN_141811b90(Stream_14169e4a0* self, void* a, Options_14169e4a0* options);
void FUN_14181b350(Stream_14169e4a0* self, int a, void* b, int c, bool d);

void FUN_14169e4a0(void* first, void* second)
{
    Stream_14169e4a0 stream;
    FUN_1418118c0(&stream);
    Options_14169e4a0 options;
    FUN_141811850(&options);
    options.flag = 1;
    if (FUN_141811b90(&stream, first, &options) != -1)
        FUN_14181b350(&stream, 1, second, -1, true);
    FUN_141811930(&stream);
}
}   // namespace f4m_14169e4a0

// @f4 0x14169e520
namespace f4m_14169e520 {
// Havok geometry-processing convex hull (src: RTTI ??_7hkgpConvexHull@@6B@ in its constructor and
// destructor callees). Fields below the workspace pointer are opaque to this unit.
struct hkgpConvexHull {
    void* vftable;
    unsigned int unk08;
    unsigned int pad0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// hkArray-style vertex list: { data, count, capacityAndFlags }.
struct HullPointList {
    void* data;
    int count;
    int capacity;
};

// 16-byte settings block initialized by FUN_141850 (word 0, float 0.99999, dword 0x1000100, word 0, byte 0);
// this unit only sets the first flag byte to 1 after construction.
struct HullSettings {
    unsigned char flag;
    unsigned char pad01;
    unsigned short pad02;
    float unk04;
    unsigned int unk08;
    unsigned short unk0c;
    unsigned char pad0e;
    unsigned char pad0f;
};

// Descriptor with two embedded vertex lists read by the second build step.
struct HullMeshDesc {
    unsigned char pad00[0x10];
    HullPointList list10;
    HullPointList list20;
};

void FUN_1418118c0(hkgpConvexHull* hull);
void FUN_141811850(HullSettings* settings);
int FUN_141811b90(hkgpConvexHull* hull, HullPointList* points, HullSettings* settings);
void FUN_14181b350(hkgpConvexHull* hull, int mode, HullMeshDesc* desc, int arg4, bool flag);
void FUN_141818be0(hkgpConvexHull* hull, float tolerance, bool flag);
void FUN_14181b1e0(hkgpConvexHull* hull, HullPointList* out);
void FUN_141811930(hkgpConvexHull* hull);

// Builds a convex hull over a vertex list: constructs the hull and its settings block, runs the build
// step (result -1 means the build failed and the post-processing and copy are skipped), then copies
// the hull's result into the caller's output list. The hull object is released on both paths.
void FUN_14169e520(HullPointList* points, HullMeshDesc* desc, HullPointList* out) {
    hkgpConvexHull hull;
    HullSettings settings;
    FUN_1418118c0(&hull);
    FUN_141811850(&settings);
    settings.flag = 1;
    if (FUN_141811b90(&hull, points, &settings) != -1) {
        FUN_14181b350(&hull, 1, desc, -1, true);
        FUN_141818be0(&hull, 0.99998999f, false);
        FUN_14181b1e0(&hull, out);
    }
    FUN_141811930(&hull);
}
}   // namespace f4m_14169e520

// @f4 0x14169e5d0
namespace f4m_14169e5d0 {
extern void FUN_1418922a0(void*, void*, void*);

void FUN_14169e5d0(void* a, void* b)
{
    BSSpinLock lock;
    FUN_1418922a0(&lock, a, b);
}
}   // namespace f4m_14169e5d0

// @f4 0x14169e5f0
namespace f4m_14169e5f0 {
struct StackObj30
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18;
    uint8_t pad1c[0xc];
    int m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];
void FUN_14169e4a0(void*, void*);
void FUN_1418922a0(void*, void*, void*);

void FUN_14169e5f0(void* apArg1, Object* apArg2)
{
    __int64 tmp;
    StackObj20 verts;
    StackObj30 stridedVertices;
    verts.mc = 0x80000000;
    verts.m0 = 0;
    verts.m8 = 0;
    FUN_1418922a0(&tmp, apArg1, &verts);
    int count = verts.m8;
    if (count > 0)
    {
        stridedVertices.m0 = verts.m0;
        stridedVertices.m8 = count;
        stridedVertices.mc = 0x10;
        FUN_14169e4a0(&stridedVertices, apArg2);
    }
    else
    {
        apArg2->m28 = 0;
        apArg2->m18 = 0;
    }
    unsigned int capacity = verts.mc;
    verts.m8 = 0;
    if ((int)capacity >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(verts.m0, (capacity & 0x3fffffff) * 0x10);
    }
}
}   // namespace f4m_14169e5f0

// @f4 0x14169e6a0
namespace f4m_14169e6a0 {
struct Result {char value; Result(){} };
struct Matrix { __m128 c0,c1,c2; };
extern const __m128 DAT_143828620,DAT_143828630,DAT_143828640;
Result FUN_14169f710(Matrix&,int);
Result FUN_14169e6a0(Matrix& m,__m128* o0,__m128* o1,__m128* o2){
 Result result=FUN_14169f710(m,30);
 if(result.value==0){*o0=DAT_143828620;*o1=DAT_143828630;*o2=DAT_143828640;return result;}
 *o0=m.c0;*o1=m.c1;*o2=m.c2;
 __m128 a=*o0,b=*o1;
 __m128 left=_mm_mul_ps(_mm_shuffle_ps(b,b,0xc9),a);
 __m128 right=_mm_mul_ps(_mm_shuffle_ps(a,a,0xc9),b);
 __m128 cross=_mm_sub_ps(left,right);
 cross=_mm_shuffle_ps(cross,cross,0xc9);
 __m128 product=_mm_mul_ps(cross,*o2);
 __m128 det=_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product,product,0x55),_mm_shuffle_ps(product,product,0)),_mm_shuffle_ps(product,product,0xaa));
 __m128i negative=_mm_castps_si128(_mm_cmplt_ps(det,_mm_setzero_ps()));
 __m128 sign=_mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(negative,31),31));
 *o2=_mm_xor_ps(sign,*o2);
 return result;
}
}   // namespace f4m_14169e6a0

// @f4 0x14169ef10
namespace f4m_14169ef10 {
void FUN_14169ecd0(void* apThis);

void* FUN_14169ef10(void* apThis)
{
	FUN_14169ecd0(apThis);
	return apThis;
}
}   // namespace f4m_14169ef10

// @f4 0x14169ef30
namespace f4m_14169ef30 {
struct VecArray_14169ef30 {
    __m128* data;
    int size;
    int capacity;

    void FUN_14169ef30(float w);
};

void VecArray_14169ef30::FUN_14169ef30(float w) {
    __m128 splat = _mm_load_ss(&w);
    splat = _mm_shuffle_ps(splat, splat, 0);
    __m128 zero = _mm_setzero_ps();
    __m128 hi = _mm_unpackhi_ps(zero, splat);
    __m128 offset = _mm_shuffle_ps(zero, hi, 0xc4);
    for (int i = 0; i < size; ++i) {
        data[i] = _mm_sub_ps(data[i], offset);
    }
}
}   // namespace f4m_14169ef30
