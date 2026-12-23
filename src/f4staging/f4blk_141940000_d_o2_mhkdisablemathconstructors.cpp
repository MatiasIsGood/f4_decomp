// src/f4staging/f4blk_141940000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194dbc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14194dbc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkgpMeshBase
{
struct Vertex
{
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source, m_position, m_normal;
};
struct Triangle
{
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
};
}
class hkgpMesh : public hkReferencedObject
{
    typedef hkgpMeshBase::Vertex Vertex;
    typedef hkgpMeshBase::Triangle Triangle;
    template <class T> struct List
    {
        void *m_allocator;
        T *m_first;
        int m_size;
    };
    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
    const void *m_iconvexoverlap;
    void *m_trianglesTree;
    hkArray<hkVector4f> m_randSamples, m_planes;
    hkArray<Triangle *> m_planeRoots;
    class hkgpConvexHull *m_convexHull;
    bool m_hasErrors, m_hasPerVertexNormals;

  public:
    void assignVertexNormals();
};

extern const __m128 DAT_142de0df0;
extern const __m128 DAT_142de0e00;
extern const __m128 DAT_142de0e10;
extern const __m128 DAT_142de0e20;
extern const __m128 DAT_142de0e30;
extern const __m128 DAT_142de0e40;

static __forceinline hkSimdFloat32 cornerAngle(hkSimdFloat32Parameter cosine)
{
    const __m128 input = cosine.m_real;
    __m128 magnitude = _mm_andnot_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_signMask), input);
    magnitude = _mm_min_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatOne), magnitude);
    __m128 sign = _mm_and_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_signMask), input);
    __m128 smallAngle = _mm_cmplt_ps(magnitude, DAT_142de0df0);
    __m128 reducedSquared =
        _mm_mul_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf),
                   _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatOne), magnitude));
    __m128 reduced = _mm_sqrt_ps(reducedSquared);
    __m128 direct = magnitude;
    __m128 directSquared = _mm_mul_ps(direct, direct);
    __m128 reduceRange = _mm_cmpgt_ps(magnitude, *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf));
    __m128 x = _mm_or_ps(_mm_andnot_ps(reduceRange, direct), _mm_and_ps(reduceRange, reduced));
    __m128 z = _mm_or_ps(_mm_andnot_ps(reduceRange, directSquared), _mm_and_ps(reduceRange, reducedSquared));
    __m128 asinValue = _mm_mul_ps(DAT_142de0e00, z);
    asinValue = _mm_add_ps(DAT_142de0e10, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(DAT_142de0e20, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(DAT_142de0e30, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(DAT_142de0e40, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_mul_ps(asinValue, x);
    asinValue = _mm_add_ps(asinValue, x);
    __m128 reducedAsin = _mm_add_ps(asinValue, asinValue);
    reducedAsin = _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_piOver2), reducedAsin);
    asinValue = _mm_or_ps(_mm_andnot_ps(reduceRange, asinValue), _mm_and_ps(reduceRange, reducedAsin));
    asinValue = _mm_or_ps(_mm_andnot_ps(smallAngle, asinValue), _mm_and_ps(smallAngle, magnitude));
    asinValue = _mm_xor_ps(asinValue, sign);
    hkSimdFloat32 angle;
    angle.m_real = _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_piOver2), asinValue);
    return angle;
}

// src: PC_PDB_2019 0x14194dbc0
void hkgpMesh::assignVertexNormals()
{
    for (Vertex *v = m_vertices.m_first; v; v = v->m_next)
        v->m_normal.setZero();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    for (Triangle *t = m_triangles.m_first; t; t = t->m_next)
    {
        const Vertex *vertex1 = t->m_vertices[1];
        const hkVector4f p1 = vertex1->m_position;
        const Vertex *vertex0 = t->m_vertices[0];
        const hkVector4f p0 = vertex0->m_position;
        const Vertex *vertex2 = t->m_vertices[2];
        const hkVector4f &p2 = vertex2->m_position;
        const hkSimdFloat32 a = p0.distanceTo3(p1);
        const hkSimdFloat32 b = p1.distanceTo3(p2);
        const hkSimdFloat32 c = p2.distanceTo3(p0);
        const hkSimdFloat32 aSq = a * a;
        const hkSimdFloat32 bSq = b * b;
        const hkSimdFloat32 cSq = c * c;
        const hkSimdFloat32 numerator0 = aSq + cSq - bSq;
        const hkSimdFloat32 numerator1 = aSq + bSq - cSq;
        const hkSimdFloat32 numerator2 = bSq + cSq - aSq;
        const hkSimdFloat32 denominator0 = two * a * c;
        const hkSimdFloat32 denominator1 = two * a * b;
        const hkSimdFloat32 denominator2 = two * b * c;
        hkSimdFloat32 ca[3];
        ca[0] = numerator0 / denominator0;
        ca[1] = numerator1 / denominator1;
        ca[2] = numerator2 / denominator2;
        hkVector4f normal = t->m_plane;
        for (int i = 0; i < 3; ++i)
        {
            if (ca[i].isGreater(-one) && ca[i].isLess(one))
                t->m_vertices[i]->m_normal.addMul(cornerAngle(ca[i]), normal);
        }
    }
    for (Vertex *v = m_vertices.m_first; v; v = v->m_next)
    {
        if (!v->m_normal.normalizeIfNotZero<3>())
            v->m_normal.setZero();
        v->m_normal.zeroComponent<3>();
    }
    m_hasPerVertexNormals = true;
}
}   // namespace f4m_14194dbc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
