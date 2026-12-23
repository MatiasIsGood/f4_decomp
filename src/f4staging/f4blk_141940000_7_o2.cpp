// src/f4staging/f4blk_141940000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <new>

// @f4 0x141947120
namespace f4m_141947120 {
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

// src: PC_PDB_2019 0x141947120
void quadSinCos_141947120(__m128 inX, __m128& s, __m128& c) {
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
}   // namespace f4m_141947120

// @f4 0x1419472a0
namespace f4m_1419472a0 {
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9eb0;
extern const __m128 DAT_142de0df0;
extern const __m128 DAT_142de0e00;
extern const __m128 DAT_142de0e10;
extern const __m128 DAT_142de0e20;
extern const __m128 DAT_142de0e30;
extern const __m128 DAT_142de0e40;

// src: PC_PDB_2019 0x1419472a0
__m128 FUN_1419472a0(const __m128& xx)
{
    __m128 signMask = DAT_142db9e00;
    __m128 value = xx;
    __m128 absValue = _mm_andnot_ps(signMask, value);
    __m128 sign = _mm_and_ps(value, signMask);

    __m128 clamped = _mm_min_ps(DAT_142db9e80, absValue);
    __m128 smallMask = _mm_cmplt_ps(clamped, DAT_142de0df0);
    __m128 halfOneMinus = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, clamped), DAT_142db9eb0);
    __m128 root = _mm_sqrt_ps(halfOneMinus);
    __m128 highMask = _mm_cmplt_ps(DAT_142db9eb0, clamped);

    __m128 selX = _mm_or_ps(_mm_and_ps(root, highMask), _mm_andnot_ps(highMask, clamped));
    __m128 sq = _mm_mul_ps(clamped, clamped);
    __m128 selX2 = _mm_or_ps(_mm_and_ps(highMask, halfOneMinus), _mm_andnot_ps(highMask, sq));

    __m128 poly = DAT_142de0e00;
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), DAT_142de0e10);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), DAT_142de0e20);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), DAT_142de0e30);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), DAT_142de0e40);
    poly = _mm_mul_ps(poly, selX2);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX), selX);

    __m128 highResult = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(poly, poly));
    __m128 selected = _mm_or_ps(_mm_and_ps(highResult, highMask), _mm_andnot_ps(highMask, poly));
    __m128 result = _mm_or_ps(_mm_andnot_ps(smallMask, selected), _mm_and_ps(smallMask, clamped));
    return _mm_xor_ps(result, sign);
}
}   // namespace f4m_1419472a0

// @f4 0x1419473a0
namespace f4m_1419473a0 {
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e30;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128 DAT_142de0df0;
extern "C" const __m128 DAT_142de0e00;
extern "C" const __m128 DAT_142de0e10;
extern "C" const __m128 DAT_142de0e20;
extern "C" const __m128 DAT_142de0e30;
extern "C" const __m128 DAT_142de0e40;

namespace hkMath {

// src: PC_PDB_2019 0x1419473a0
__m128 quadAcos_1419473a0(__m128 xx) {
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, xx);
    __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    __m128 one = DAT_142db9e80;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, DAT_142de0df0);
    __m128 half = DAT_142db9eb0;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, DAT_142de0e00);
    p = _mm_add_ps(p, DAT_142de0e10);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142de0e20);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142de0e30);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142de0e40);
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
}   // namespace f4m_1419473a0

// @f4 0x141947950
namespace f4m_141947950 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
    uint8_t pad29[0x1f];
    Object2* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de0e58[];
extern unsigned char DAT_142de0f20[];
extern unsigned char DAT_14382a4d0[];
void* FUN_141947ad0(Object*);
void* FUN_141961080(void*);
void* FUN_141961160(void*);
void* FUN_1419757b0(void*);
void* FUN_1419758d0(void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void* FUN_141947950(Object* apArg1)
{
    apArg1->m0 = DAT_142de0f20;
    FUN_141947ad0(apArg1);
    void* value7 = apArg1->m48;
    if (apArg1->m48 != 0)
    {
        Object2* value2 = apArg1->m48;
        int value3 = apArg1->m48->mc;
        apArg1->m48->m8 = 0;
        if (value3 >= 0)
        {
            ((Object3*)DAT_14382a4d0)->vf4(value2->m0, (value3 & 0x3fffffff) * 0x40);
        }
        value2->m0 = 0;
        value2->mc = 0x80000000;
        Object4* result3 = (Object4*)TlsGetValue(DAT_145b02960);
        result3->m58->vf2(value2, 0x28);
        value7 = value2;
    }
    int value8 = apArg1->m7c;
    apArg1->m78 = 0;
    if (value8 >= 0)
    {
        ((Object3*)DAT_14382a4d0)->vf4(apArg1->m70, (value8 & 0x3fffffff) * 8);
    }
    apArg1->m70 = 0;
    apArg1->m7c = 0x80000000;
    int value10 = (&apArg1->m6c)[0];
    apArg1->m68 = 0;
    if (value10 >= 0)
    {
        ((Object3*)DAT_14382a4d0)->vf4(apArg1->m60, (value10 & 0x3fffffff) * 0x10);
    }
    apArg1->m60 = 0;
    apArg1->m6c = 0x80000000;
    int value12 = (&apArg1->m5c)[0];
    apArg1->m58 = 0;
    if (value12 >= 0)
    {
        ((Object3*)DAT_14382a4d0)->vf4(apArg1->m50, (value12 & 0x3fffffff) * 0x10);
    }
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m0 = DAT_142de0e58;
    FUN_1419757b0(&apArg1->m28);
    FUN_141961080(&apArg1->m28);
    FUN_1419758d0(&apArg1->m10);
    FUN_141961160(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141947950

// @f4 0x141947ad0
namespace f4m_141947ad0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
    uint8_t pad29[0x1f];
    Object2* m48; // +0x48
    uint8_t pad50[0x38];
    unsigned short m88; // +0x88
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];
void FUN_14194b0c0(void*);
void FUN_1419757b0(void*);
void FUN_1419758d0(void*);

void FUN_141947ad0(Object* apArg1)
{
    FUN_14194b0c0(apArg1);
    FUN_1419758d0(&apArg1->m10);
    FUN_1419757b0(&apArg1->m28);
    Object2* value4 = apArg1->m48;
    int value5 = apArg1->m48->mc;
    apArg1->m48->m8 = 0;
    if (value5 >= 0)
    {
        ((Object3*)DAT_14382a4d0)->vf4(value4->m0, (value5 & 0x3fffffff) * 0x40);
    }
    value4->m0 = 0;
    (&value4->mc)[0] = 0x80000000;
    value4->m10 = 0;
    value4->m20 = 0;
    value4->m18 = 0;
    apArg1->m88 = 0;
}
}   // namespace f4m_141947ad0

// @f4 0x141947b60
namespace f4m_141947b60 {
struct hkgpMesh {
    struct Triangle {
        Triangle* m_next;
        uint8_t pad[0x20];
        uintptr_t m_links[3];
    };
    struct Edge {
        Triangle* m_t;
        int m_i;
        Edge(Triangle* t, int i) : m_t(t), m_i(i) {}
        bool isBound() const { return (m_t->m_links[m_i] & ~uintptr_t(3)) != 0; }
    };
    uint8_t pad0[0x30];
    Triangle* m_triangles;

    // src: PC_PDB_2019 0x141947b60
    bool isClosedManifold() const;
};

bool hkgpMesh::isClosedManifold() const {
    int i;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        for (i = 0; i < 3; ++i) {
            Edge e(t, i);
            if (!e.isBound()) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141947b60

// @f4 0x141947ba0
namespace f4m_141947ba0 {
struct hkVector4f
{
    __m128 m_quad;
    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkgpMeshVertex
{
    hkgpMeshVertex* m_next;         // 0x00
    char pad08[0x18];
    hkVector4f m_position;          // 0x20
};

class hkgpMesh
{
public:
    hkAabb getBoundingBox() const;

    char pad00[0x18];
    hkgpMeshVertex* m_vertices;     // 0x18
};

// src: PC_PDB_2019 0x141947ba0
hkAabb hkgpMesh::getBoundingBox() const
{
    hkAabb aabb;
    __m128 first = m_vertices->m_position.m_quad;
    aabb.m_min.m_quad = first;
    aabb.m_max.m_quad = first;
    for (const hkgpMeshVertex* v = m_vertices; v; v = v->m_next)
    {
        aabb.m_min.setMin(aabb.m_min, v->m_position);
        aabb.m_max.setMax(aabb.m_max, v->m_position);
    }
    return aabb;
}
}   // namespace f4m_141947ba0

// @f4 0x141947bf0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141947bf0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkgpMesh : public hkReferencedObject {
    char m_vertices[24], m_triangles[24];
    void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples, m_planes;
    hkArray<void*> m_planeRoots;
    void* m_convexHull;
    bool m_hasErrors, m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength, m_epsMinTwiceTriangleArea;
public:
    void reportBadEdgeLength(const hkVector4f&, const hkVector4f&);
    bool setPlane(const hkVector4f&, const hkVector4f&, const hkVector4f&, hkVector4f&, bool);
};
extern void FUN_141951420(hkgpMesh*, const hkVector4f&, const hkVector4f&, const hkVector4f&);

// src: PC_PDB_2019 0x141947bf0
bool hkgpMesh::setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& p, bool check)
{
    bool valid = true;
    const hkSimdFloat32 minLength = hkSimdFloat32::fromFloat(m_epsMinEdgeSqLength);
    hkVector4f ab;
    ab.setSub(b, a);
    if (check && !ab.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(a, b);
        valid = false;
    }
    hkVector4f ac;
    ac.setSub(c, a);
    if (check && !ac.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(a, c);
        valid = false;
    }
    hkVector4f bc;
    bc.setSub(c, b);
    if (check && !bc.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(c, b);
        valid = false;
    }
    p.setCross(ab, ac);
    p.setW(p.length<3>());
    if (check && !p.getComponent<3>().isGreaterEqual(hkSimdFloat32::fromFloat(m_epsMinTwiceTriangleArea))) {
        FUN_141951420(this, a, b, c);
        valid = false;
    }
    hkSimdFloat32 inverse;
    inverse.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(p.getComponent<3>());
    p.mul(inverse);
    p.setW(-p.dot<3>(a));
    return valid;
}
}   // namespace f4m_141947bf0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141947e20
namespace f4m_141947e20 {
struct Payload_141947e20 {
    uint64_t unk00;   
    uint64_t unk08;   
};

struct SubBuffer_141947e20 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    Payload_141947e20 payload;       
};

struct DataHolder_141947e20 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    SubBuffer_141947e20* first;      
    SubBuffer_141947e20* second;     
    SubBuffer_141947e20* third;      
};

void FUN_141947bf0(void* context, Payload_141947e20* a, Payload_141947e20* b, Payload_141947e20* c, void* extra, bool flag);

void FUN_141947e20(void* context, const DataHolder_141947e20* holder, void* extra, bool flag)
{
    FUN_141947bf0(context, &holder->first->payload, &holder->second->payload, &holder->third->payload, extra, flag);
}
}   // namespace f4m_141947e20

// @f4 0x141947e60
namespace f4m_141947e60 {
class hkVector4f { public: __m128 m_quad; };

struct hkgpMeshBase
{
    struct Vertex
    {
        char pad[0x20];
        hkVector4f m_position;
    };
    struct Triangle
    {
        char pad00[0x10];
        Vertex* m_vertices[3];
        char pad28[0x40 - 0x28];
        hkVector4f m_plane;
    };
};

class hkgpMesh
{
public:
    bool updatePlane(hkgpMeshBase::Triangle* triangle);
    bool setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& planeOut, bool normalize = true);
};

// src: PC_PDB_2019 0x141947e60
bool hkgpMesh::updatePlane(hkgpMeshBase::Triangle* triangle)
{
    hkVector4f newplane;
    if (setPlane(triangle->m_vertices[0]->m_position, triangle->m_vertices[1]->m_position, triangle->m_vertices[2]->m_position, newplane, true))
    {
        triangle->m_plane.m_quad = newplane.m_quad;
        return true;
    }
    return false;
}
}   // namespace f4m_141947e60

// @f4 0x141947ec0
namespace f4m_141947ec0 {
// src: PC_PDB_2019 0x141947ec0
struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem); };

class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
};

struct hkContainerHeapAllocator {};

template <class T, class A> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(DAT_14382a4d0, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    T* expandBy(int n)
    {
        const int oldSize = m_size;
        reserve(oldSize + n);
        m_size += n;
        return m_data + oldSize;
    }
};

struct Vertex_141947ec0
{
    Vertex_141947ec0* m_next;
    char pad08[0x18];
    hkVector4f m_position; // +0x20
};

class hkgpMesh
{
public:
    char pad[0x18];
    Vertex_141947ec0* m_vertexFirst;  // +0x18
    int m_numVertices;                // +0x20
    int fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;
};

int hkgpMesh::fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    hkVector4f* dst = positions.expandBy(m_numVertices);
    for (const Vertex_141947ec0* v = m_vertexFirst; v; v = v->m_next)
        *dst++ = v->m_position;
    return m_numVertices;
}
}   // namespace f4m_141947ec0

// @f4 0x141947f70
namespace f4m_141947f70 {
struct hkMemoryAllocator_141947f70 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t DAT_14382a4d0[];
void __fastcall FUN_1414d7200(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle_141947f70 {
    Triangle_141947f70* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle_141947f70* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle_141947f70*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge_141947f70 {
    Triangle_141947f70* m_triangle;
    int32_t m_index;

    __forceinline Edge_141947f70() {}
    __forceinline Edge_141947f70(Triangle_141947f70* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge_141947f70 link() const {
        Triangle_141947f70* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge_141947f70(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle_141947f70* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge_141947f70 next() const {
        return Edge_141947f70(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge_141947f70 prev() const {
        return Edge_141947f70(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray_141947f70 {
    Edge_141947f70* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray_141947f70()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray_141947f70() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141947f70*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge_141947f70)));
        }
    }

    __forceinline void pushBack(const Edge_141947f70& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            FUN_1414d7200(DAT_14382a4d0, this, static_cast<int32_t>(sizeof(Edge_141947f70)));
        }
        new (&m_data[m_size]) Edge_141947f70(e);
        ++m_size;
    }
};

struct Mesh_141947f70 {
    uint8_t pad00[0x30];
    Triangle_141947f70* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open edges.
// src: PC_PDB_2019 0x141947f70
int32_t Mesh_141947f70::floodFill() {
    int32_t numParts = 0;
    for (Triangle_141947f70* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray_141947f70 stack;
    for (Triangle_141947f70* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge_141947f70(t, 0));
            stack.pushBack(Edge_141947f70(t, 1));
            stack.pushBack(Edge_141947f70(t, 2));
            t->SetPart(numParts++);
            do {
                Edge_141947f70 e = stack.m_data[stack.m_size - 1];
                Edge_141947f70 l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace f4m_141947f70
