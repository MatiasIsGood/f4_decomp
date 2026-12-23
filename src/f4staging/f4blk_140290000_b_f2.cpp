// src/f4staging/f4blk_140290000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x14029b800
namespace f4m_14029b800 {
typedef unsigned short VertexIndex;
typedef unsigned __int64 FaceKey;
struct Point3 {
    float x, y, z;
    void operator=(const Point3 &rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
    }
};
struct Point4 {
    float x, y, z, w;
};
struct TexCoord {
    float u, v;
};
struct BoneIndices {
    unsigned char components[4];
};
extern const Point4 DAT_143848ca0;
extern const Point3 DAT_145c08da0;
extern const TexCoord DAT_145c08fd8;
struct __declspec(align(16)) VertexDirection {
    Point3 direction;
    float w;
    VertexDirection &operator=(const VertexDirection &rhs) {
        _mm_store_ps(&direction.x, _mm_load_ps(&rhs.direction.x));
        return *this;
    }
    VertexDirection() {}
    explicit VertexDirection(const Point3 &p) { direction = p; }
    bool near(const Point3 &p, float epsilon) const {
        VertexDirection other(p);
        __m128 delta = _mm_sub_ps(_mm_load_ps(&direction.x), _mm_load_ps(&other.direction.x));
        __m128 magnitude = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), delta), delta);
        return (_mm_movemask_ps(_mm_cmple_ps(magnitude, _mm_set1_ps(epsilon))) & 7) == 7;
    }
};
struct TriangleVertex {
    Point4 color, boneWeights;
    VertexDirection position, normal, tangent, bitangent;
    __declspec(align(16)) TexCoord uv, uv2;
    __declspec(align(16)) BoneIndices bones;
    __declspec(align(16)) VertexIndex sourceIndex, meshIndex;
    __declspec(align(16)) float attribute;

    TriangleVertex() {
        color = DAT_143848ca0;
        {
            Point4 zero = {0.0f, 0.0f, 0.0f, 0.0f};
            boneWeights = zero;
        }
        bitangent.direction = DAT_145c08da0;
        tangent = bitangent;
        normal = bitangent;
        position = bitangent;

        uv = uv2 = DAT_145c08fd8;
        memset(bones.components, 0, sizeof(bones.components));
        memset(&attribute, 0, sizeof(attribute));
    }
};
struct EdgeTriangles {
    FaceKey faces[64];
    VertexIndex low, high, vertex, count;
};
struct TriangleMeshBuffer {
    Point3 positions[2048], normals[2048], tangents[2048], bitangents[2048];
    TexCoord uv[2048], uv2[2048];
    Point4 colors[2048], boneWeights[2048];
    BoneIndices bones[2048];
    float attributes[2048];
    VertexIndex indices[6144], sourceIndices[2048];
    unsigned char vertexWorkspace[0x3a000 - 0x38000];
    EdgeTriangles edges[6144];
    VertexIndex triangleGroups[2048], indexCount, vertexCount;
    unsigned meshState, edgeCount;
};
struct SplittingPlane {
    Point3 normal;
    float distance;
};
extern SplittingPlane *FUN_141baacc0(SplittingPlane *, const Point3 &, const Point3 &);
extern float FUN_14029a810(const SplittingPlane &, const TriangleVertex &, const TriangleVertex &,
                           TriangleVertex &);
extern void FUN_14029b0b0(TriangleVertex &, TriangleVertex &, TriangleVertex &, TriangleMeshBuffer &,
                          unsigned char);
extern void FUN_1402acca0(TriangleVertex *);
static inline FaceKey faceOf(const TriangleVertex &a, const TriangleVertex &b, const TriangleVertex &c) {
    return (((FaceKey(c.sourceIndex) << 16) | b.sourceIndex) << 16) | a.sourceIndex;
}
static inline VertexIndex lower(VertexIndex a, VertexIndex b) { return a < b ? a : b; }
static inline VertexIndex higher(VertexIndex a, VertexIndex b) { return a > b ? a : b; }
static inline void reuseEdge(TriangleMeshBuffer &mesh, unsigned i, const TriangleVertex &a,
                             const TriangleVertex &b, TriangleVertex &result, FaceKey face) {
    if (mesh.edges[i].low == lower(a.sourceIndex, b.sourceIndex) &&
        mesh.edges[i].high == higher(a.sourceIndex, b.sourceIndex)) {
        result.meshIndex = mesh.edges[i].vertex;
        if (mesh.edges[i].count) {
            mesh.edges[i].faces[mesh.edges[i].count] = face;
            ++mesh.edges[i].count;
        }
    }
}
static inline void reusePosition(TriangleMeshBuffer &mesh, VertexIndex i, TriangleVertex &result,
                                 float &fraction, float epsilon, const TriangleVertex &a,
                                 const TriangleVertex &b, const TriangleVertex &c) {
    if (result.position.near(mesh.positions[mesh.edges[i].vertex], epsilon)) {
        result.meshIndex = mesh.edges[i].vertex;
        if (mesh.edges[i].count) {
            mesh.edges[i].faces[mesh.edges[i].count] = faceOf(a, b, c);
            ++mesh.edges[i].count;
        }
        fraction = FLT_MAX;
    }
}

void FUN_14029b800(const __m128 &origin, const __m128 &normal, TriangleVertex &a, TriangleVertex &b,
                   TriangleVertex &c, TriangleMeshBuffer &mesh) {
    __m128 point = origin, direction = normal;
    SplittingPlane plane;
    FUN_141baacc0(&plane, *reinterpret_cast<const Point3 *>(&direction),
                  *reinterpret_cast<const Point3 *>(&point));
    TriangleVertex ab, bc, ca;
    ab.sourceIndex = bc.sourceIndex = ca.sourceIndex = 0xffff;
    ab.meshIndex = bc.meshIndex = ca.meshIndex = 0xffff;
    const FaceKey face = faceOf(a, b, c);
    for (unsigned i = 0; i < mesh.edgeCount; ++i) {
        reuseEdge(mesh, i, a, b, ab, face);
        reuseEdge(mesh, i, b, c, bc, face);
        reuseEdge(mesh, i, c, a, ca, face);
    }
    float u = FLT_MAX, v = FLT_MAX, w = FLT_MAX;
    if (ab.meshIndex == 0xffff)
        u = FUN_14029a810(plane, a, b, ab);
    if (bc.meshIndex == 0xffff)
        v = FUN_14029a810(plane, b, c, bc);
    if (ca.meshIndex == 0xffff)
        w = FUN_14029a810(plane, c, a, ca);
    for (VertexIndex i = 0; i < mesh.edgeCount; ++i) {
        const float epsilon = 0.01f;
        reusePosition(mesh, i, ab, u, epsilon, a, b, c);
        reusePosition(mesh, i, bc, v, epsilon, a, b, c);
        reusePosition(mesh, i, ca, w, epsilon, a, b, c);
    }
    FUN_14029b0b0(a, ab, ca, mesh, 4);
    FUN_14029b0b0(ab, b, bc, mesh, 4);
    FUN_14029b0b0(ca, bc, c, mesh, 4);
    FUN_14029b0b0(ab, bc, ca, mesh, 4);
    if (u != FLT_MAX) {
        mesh.edges[mesh.edgeCount].low = lower(a.sourceIndex, b.sourceIndex);
        mesh.edges[mesh.edgeCount].high = higher(a.sourceIndex, b.sourceIndex);
        mesh.edges[mesh.edgeCount].vertex = ab.meshIndex;
        if (u >= 0 && u <= 1) {
            mesh.edges[mesh.edgeCount].faces[mesh.edges[mesh.edgeCount].count] = faceOf(a, b, c);
            ++mesh.edges[mesh.edgeCount].count;
        }
        ++mesh.edgeCount;
    }
    if (v != FLT_MAX) {
        mesh.edges[mesh.edgeCount].low = lower(b.sourceIndex, c.sourceIndex);
        mesh.edges[mesh.edgeCount].high = higher(b.sourceIndex, c.sourceIndex);
        mesh.edges[mesh.edgeCount].vertex = bc.meshIndex;
        if (v >= 0 && v <= 1) {
            mesh.edges[mesh.edgeCount].faces[mesh.edges[mesh.edgeCount].count] = faceOf(a, b, c);
            ++mesh.edges[mesh.edgeCount].count;
        }
        ++mesh.edgeCount;
    }
    if (w != FLT_MAX) {
        mesh.edges[mesh.edgeCount].low = lower(c.sourceIndex, a.sourceIndex);
        mesh.edges[mesh.edgeCount].high = higher(c.sourceIndex, a.sourceIndex);
        mesh.edges[mesh.edgeCount].vertex = ca.meshIndex;
        if (w >= 0 && w <= 1) {
            mesh.edges[mesh.edgeCount].faces[mesh.edges[mesh.edgeCount].count] = faceOf(a, b, c);
            ++mesh.edges[mesh.edgeCount].count;
        }
        ++mesh.edgeCount;
    }
    FUN_1402acca0(&ca);
    FUN_1402acca0(&bc);
    FUN_1402acca0(&ab);
}
}   // namespace f4m_14029b800
