// src/f4staging/f4blk_141940000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14194f540
namespace f4m_14194f540 {
struct hkgpMeshBase
{
    struct Vertex;

    // A mesh triangle: list links, its three vertices, and for each edge the link to the neighbouring triangle's edge
    // (that triangle's address with the edge index, 0-2, in the low two bits; 0 when the edge is open).
    struct Triangle
    {
        Triangle* m_prev;           // 0x00
        Triangle* m_next;           // 0x08
        Vertex*   m_vertices[3];    // 0x10
        hkUlong   m_links[3];       // 0x28
    };

    // A triangle edge: the triangle and the edge index (0-2), decoded from a link.
    struct Edge
    {
        Edge(hkUlong link)
        {
            m_index = int(link & 3);
            m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        }

        Triangle* m_triangle;
        int       m_index;
    };
};

// One of the mesh's element lists (hkgpAbstractMesh keeps one for vertices and one for triangles); its insides are not
// modelled here.
struct hkgpMeshList
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void FUN_141974c90(hkgpMeshList* triangles, hkgpMeshBase::Triangle* triangle);   // returns a triangle to the list

class hkgpMesh
{
public:
    void removeTriangle(hkgpMeshBase::Triangle* t);

    hkgpMeshList m_vertices;    // 0x00
    hkgpMeshList m_triangles;   // 0x28
};

// src: PC_PDB_2019 0x14194f540
void hkgpMesh::removeTriangle(hkgpMeshBase::Triangle* t)
{
    // Unlink each edge from its neighbour, then clear the triangle's own link.
    for (int i = 0; i < 3; ++i)
    {
        hkUlong& link = t->m_links[i];
        if ((link >> 2) != 0)
        {
            hkgpMeshBase::Edge neighbour(link);
            neighbour.m_triangle->m_links[neighbour.m_index] = 0;
        }
        link = 0;
    }
    FUN_141974c90(&m_triangles, t);
}
}   // namespace f4m_14194f540

// @f4 0x14194f5c0
namespace f4m_14194f5c0 {
// src: PC_PDB_2019 0x14194f5c0

extern const __m128 DAT_142db9ea0;  // three
extern const __m128 DAT_142db9eb0;  // half

struct hkgpMeshVertex_14194f5c0
{
    char pad00[32];
    hkVector4f m_position;
};

struct hkgpMeshTriangle_14194f5c0
{
    hkgpMeshTriangle_14194f5c0* m_next;
    hkgpMeshTriangle_14194f5c0* m_prev;
    hkgpMeshVertex_14194f5c0* m_vertices[3];
};

class hkgpMesh
{
    char pad00[48];
    hkgpMeshTriangle_14194f5c0* m_firstTriangle;
public:
    void sortTrianglesByArea(float fsign);
};

// Compute length<3> with quadReciprocalSquareRoot using DAT constants directly,
// then multiply by the sign broadcast. This is hkgpMesh::sortTrianglesByArea's
// per-triangle signed area helper.
static inline hkSimdFloat32 signedTriangleArea(const hkgpMeshTriangle_14194f5c0* tri, const hkQuadFloat32& signQuad)
{
    hkVector4f e0;
    hkVector4f e1;
    hkVector4f n;
    e0.setSub(tri->m_vertices[1]->m_position, tri->m_vertices[0]->m_position);
    e1.setSub(tri->m_vertices[2]->m_position, tri->m_vertices[0]->m_position);
    n.setCross(e0, e1);

    // length<3>() with HK_ACC_MID (quadReciprocalSquareRoot) + HK_SQRT_SET_ZERO
    const __m128 half = DAT_142db9eb0;
    const __m128 three = DAT_142db9ea0;
    const __m128 sq = _mm_mul_ps(n.m_quad, n.m_quad);
    const __m128 xySum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0x00));
    const __m128 sum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0xaa), xySum);
    const __m128 zeroMask = _mm_cmple_ps(sum, _mm_setzero_ps());
    const __m128 est = _mm_rsqrt_ps(sum);
    const __m128 estSq = _mm_mul_ps(_mm_mul_ps(est, sum), est);
    const __m128 halfEst = _mm_mul_ps(est, half);
    const __m128 refined = _mm_mul_ps(_mm_mul_ps(_mm_sub_ps(three, estSq), halfEst), sum);
    const __m128 invSqrt = _mm_andnot_ps(zeroMask, refined);
    const __m128 signedLen = _mm_mul_ps(invSqrt, signQuad);
    return hkSimdFloat32::convert(signedLen);
}

void hkgpMesh::sortTrianglesByArea(float fsign)
{
    const hkQuadFloat32 signQuad = _mm_shuffle_ps(_mm_load_ss(&fsign), _mm_load_ss(&fsign), 0);
    bool changed;
    do
    {
        changed = false;
        hkgpMeshTriangle_14194f5c0* cur = m_firstTriangle;
        hkSimdFloat32 curArea = signedTriangleArea(cur, signQuad);
        for (;;)
        {
            if (!cur->m_next)
                break;
            hkgpMeshTriangle_14194f5c0* t = cur->m_next;
            hkSimdFloat32 area = signedTriangleArea(t, signQuad);
            if (area.isGreater(curArea))
            {
                hkgpMeshTriangle_14194f5c0* p = t->m_prev;
                if (p)
                {
                    hkgpMeshTriangle_14194f5c0* a = t->m_next;
                    hkgpMeshTriangle_14194f5c0* b = p->m_prev;
                    if (a)
                    {
                        a->m_prev = p;
                        p->m_next = a;
                    }
                    else
                    {
                        p->m_next = 0;
                    }
                    if (b)
                    {
                        b->m_next = t;
                        t->m_prev = b;
                    }
                    else
                    {
                        m_firstTriangle = t;
                        t->m_prev = 0;
                    }
                    p->m_prev = t;
                    t->m_next = p;
                }
                changed = true;
            }
            curArea = area;
            cur = t;
        }
    } while (changed);
}
}   // namespace f4m_14194f5c0

// @f4 0x14194fa10
namespace f4m_14194fa10 {
// hkgpMesh::projectPointOnSurface (0x14194fa10); minimal class copy, only the two members used
extern const hkSimdFloat32 DAT_143828570;
class hkgpMesh
{
public:
    hkSimdFloat32 projectPointOnSurface(float offset, const hkVector4f& projection, hkVector4f& point, int iterations) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f& p, hkVector4f& normal, hkVector4fComparison& inside) const;
};

hkSimdFloat32 hkgpMesh::projectPointOnSurface(float offset, const hkVector4f& projection, hkVector4f& point, int iterations) const
{
    hkSimdFloat32 result;
    hkVector4f normal;
    hkVector4fComparison inside;
    hkSimdFloat32 sq;
    hkSimdFloat32 off;
    off.setFromFloat(offset);
    normal.setZero();
    result.setZero();
    hkSimdFloat32 maxDist;
    maxDist = off * DAT_143828570;
    for (int i = 0; i < iterations; ++i)
    {
        sq = squaredDistanceToPoint(point, normal, inside);
        result = sq.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        result.setClamped(result, -maxDist, maxDist);
        result.setFlipSign(result, inside);
        hkSimdFloat32 delta;
        delta = off - result;
        hkVector4f t;
        t.setMul(normal, delta);
        t.mul(projection);
        hkSimdFloat32 s = t.horizontalAdd<3>();
        point.addMul(s, projection);
    }
    return result;
}
}   // namespace f4m_14194fa10
