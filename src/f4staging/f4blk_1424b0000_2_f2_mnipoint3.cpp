// src/f4staging/f4blk_1424b0000_2_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "NiPoint3.h"

// @f4 0x1424b2160
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424b2160 {
#define NIPOINT3_SPECIAL_MEMBERS

struct BSNavmeshVertex {
    NiPoint3 location;
};

struct BSNavmeshTriangle {
    unsigned short vertices[3], triangles[3];
    float height;
    unsigned int triangleFlags;
    signed char traversalFlags;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    NiPoint3 GetClosestVertex(unsigned short apTriangle, unsigned short apGoal) const;
    NiPoint3 FUN_1424b1e70(unsigned short index) const;
    unsigned int refCount;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

extern const __m128 DAT_142c4a520;  // Positive infinity in every lane.
extern const __m128 DAT_142c68f70;  // One half in every lane.

static inline __m128 asVector(const NiPoint3& p) {
    // Only the three spatial coordinates participate in length comparisons.
    __m128 v;
    v.m128_f32[0] = p.x;
    v.m128_f32[1] = p.y;
    v.m128_f32[2] = p.z;
    return v;
}

static inline __m128 sumSquared(__m128 v) {
    __m128 square = _mm_mul_ps(v, v);
    __m128 other = _mm_shuffle_ps(square, square, 0x66);
    square = _mm_add_ss(square, other);
    other = _mm_shuffle_ps(other, other, 0x55);
    square = _mm_add_ss(square, other);
    return square;
}

static inline float length3(__m128 v) {
    __m128 square = sumSquared(v);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
}

static inline bool outside(float value, float a, float b) {
    return (value > a && value > b) || (value < a && value < b);
}

// src: PC_PDB_2019 0x1424b2160
NiPoint3 BSNavmesh::GetClosestVertex(unsigned short apTriangle, unsigned short apGoal) const {
    __m128 target = asVector(FUN_1424b1e70(apGoal));
    const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(Triangles.data)[apTriangle];
    __m128 a = asVector(static_cast<const BSNavmeshVertex*>(Vertices.data)[triangle.vertices[0]].location);
    __m128 b = asVector(static_cast<const BSNavmeshVertex*>(Vertices.data)[triangle.vertices[1]].location);
    __m128 c = asVector(static_cast<const BSNavmeshVertex*>(Vertices.data)[triangle.vertices[2]].location);

    float distA = length3(_mm_sub_ps(a, target));
    float distB = length3(_mm_sub_ps(b, target));
    float distC = length3(_mm_sub_ps(c, target));

    // Express each corner relative to the first vertex before forming the edge offsets.
    __m128 start = _mm_sub_ps(a, a);
    __m128 endB = _mm_sub_ps(b, a);
    __m128 endC = _mm_sub_ps(c, a);
    float zero = 0.0f;
    float lenB = length3(endB);
    float lenC = length3(endC);
    __m128 ab = _mm_mul_ps(_mm_sub_ps(start, endB), DAT_142c68f70);
    __m128 bc = _mm_mul_ps(_mm_sub_ps(endB, endC), DAT_142c68f70);
    __m128 ca = _mm_mul_ps(_mm_sub_ps(endC, start), DAT_142c68f70);
    float lenAB = length3(ab);
    float lenBC = length3(bc);
    float lenCA = length3(ca);

    if (outside(lenAB, zero, lenB))
        ab = _mm_mul_ps(_mm_sub_ps(endB, start), DAT_142c68f70);
    ab = _mm_add_ps(ab, a);
    float distAB = length3(_mm_sub_ps(ab, target));

    if (outside(lenBC, lenB, lenC))
        bc = _mm_mul_ps(_mm_sub_ps(endC, endB), DAT_142c68f70);
    bc = _mm_add_ps(bc, a);
    float distBC = length3(_mm_sub_ps(bc, target));

    if (outside(lenCA, zero, lenC))
        ca = _mm_mul_ps(_mm_sub_ps(start, endC), DAT_142c68f70);
    ca = _mm_add_ps(ca, a);
    float distCA = length3(_mm_sub_ps(ca, target));

    __m128 edge;
    if (distAB < distBC && distAB < distCA)
        edge = ab;
    else if (distBC < distCA)
        edge = bc;
    else
        edge = ca;

    __m128 vertex;
    if (distA < distB && distA < distC)
        vertex = a;
    else if (distB < distC)
        vertex = b;
    else
        vertex = c;

    __m128 edgeSquare = sumSquared(edge);
    edgeSquare = _mm_sqrt_ps(_mm_shuffle_ps(edgeSquare, edgeSquare, 0));
    __m128 vertexSquare = sumSquared(vertex);
    __m128 edgeMask = _mm_cmpneq_ps(edgeSquare, DAT_142c4a520);
    float edgeLength = _mm_cvtss_f32(_mm_and_ps(edgeMask, edgeSquare));
    target = _mm_sqrt_ps(_mm_shuffle_ps(vertexSquare, vertexSquare, 0));
    __m128 vertexMask = _mm_cmpneq_ps(target, DAT_142c4a520);
    float vertexLength = _mm_cvtss_f32(_mm_and_ps(vertexMask, target));
    if (edgeLength < vertexLength)
        return NiPoint3(edge.m128_f32[0], edge.m128_f32[1], edge.m128_f32[2]);
    return NiPoint3(vertex.m128_f32[0], vertex.m128_f32[1], vertex.m128_f32[2]);
}
}   // namespace f4m_1424b2160
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
