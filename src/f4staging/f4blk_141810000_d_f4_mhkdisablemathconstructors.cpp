// src/f4staging/f4blk_141810000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14181dbd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14181dbd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
    struct Vertex {
        Vertex *m_next;
        Vertex *m_prev;
        hkVector4f m_source;
        int m_x[3];
    };
    struct Triangle {
        Triangle *m_next;
        Triangle *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        struct {
            int m_c[3];
            hkInt64 m_d;
            int m_index;
        } m_plane;
        // Each pair of bits encodes the next vertex around the triangle.
        const Vertex *end(unsigned i) const { return m_vertices[(hkLong(9) >> (i << 1)) & 3]; }
        const Triangle *neighbor(int edge) const {
            return reinterpret_cast<const Triangle *>(m_links[edge] & ~hkUlong(3));
        }
    };
    struct PositionAsTransform {};
    template <class Transform> void buildBevelPlanes(float maxCosAngle, hkArray<hkVector4f> &bevelPlanes) const;
    struct {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs, m_internalInputs,
            m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    } m_config;
    void *m_hull;
    struct Mesh {
        void *vtable;
        int referenceInfo[2];
        struct VertexList {
            void *allocator;
            Vertex *first;
            int count;
        } vertices;
        struct TriangleList {
            void *allocator;
            Triangle *first;
            int count;
        } triangles;
    } m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume, m_surface;
    int m_dimensions, m_pid;
    unsigned m_uid;
    bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
    hkVector4f worldPosition(const Vertex &v) const {
        hkIntVector i;
        i.load<3>(reinterpret_cast<const unsigned *>(v.m_x));
        hkVector4f point;
        i.convertS32ToF32(point);
        point.zeroComponent<3>();
        hkVector4f pos;
        pos.setAddMul(m_origin, point, m_scaleInv);
        return pos;
    }
};

extern const char DAT_142dcb200[];
// src: PC_PDB_2019 0x14181dbd0
template <>
void hkgpConvexHullImpl::buildBevelPlanes<hkgpConvexHullImpl::PositionAsTransform>(
    float maxCosAngle, hkArray<hkVector4f> &bevelPlanes) const {
    if (!m_hasIndexing) {
        char text[512];
        hkErrStream message(text, sizeof(text));
        message << "No index available (" << m_uid
                << ") hkgpConvexHull::buildIndices need to be called before this "
                   "operation.";
        if (hkError::messageError(0x79f9d886, text, DAT_142dcb200, 358))
            __debugbreak();
    }
    if (m_dimensions != 3)
        return;
    hkSimdFloat32 limit;
    limit.setFromFloat(maxCosAngle);
    for (const Triangle *tri = m_mesh.triangles.first; tri; tri = tri->m_next) {
        for (int i = 0; i < 3; ++i) {
            const Vertex *start = tri->m_vertices[i], *end = tri->end(i);
            const Triangle *other = tri->neighbor(i);
            bool reverse = false;
            for (int axis = 0; axis < 3; ++axis) {
                const int x = start->m_x[axis];
                if (x < end->m_x[axis])
                    break;
                if (x > end->m_x[axis]) {
                    reverse = true;
                    break;
                }
            }
            // A closed three-dimensional hull has a neighbor across every edge.
            if (reverse && other)
                continue;
            const int index = tri->m_plane.m_index;

            if (index == other->m_plane.m_index)
                continue;
            const hkVector4f &a = m_planes[index];
            const hkVector4f &b = m_planes[tri->neighbor(i)->m_plane.m_index];
            if (a.dot<3>(b).isLess(limit)) {
                hkVector4f plane;
                plane.setAdd(a, b);
                if (plane.normalizeIfNotZero<3>()) {
                    plane.setW(plane.dot<3>(worldPosition(*start)));
                    if (m_config.m_ensurePlaneEnclosing) {
                        for (Vertex *v = m_mesh.vertices.first; v; v = v->m_next) {
                            hkSimdFloat32 d;
                            d.setMax(plane.getW(), plane.dot<3>(worldPosition(*v)));
                            plane.setW(d);
                        }
                    }
                    plane.setW(-plane.getW());
                    bevelPlanes.pushBack(plane);
                }
            }
        }
    }
}
}   // namespace f4m_14181dbd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
