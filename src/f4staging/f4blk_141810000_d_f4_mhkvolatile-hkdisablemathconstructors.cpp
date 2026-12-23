// src/f4staging/f4blk_141810000_d_f4_mhkvolatile-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14181df70
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14181df70 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450
#define HKVOLATILE_SPECIAL_MEMBERS

namespace hkAlgorithm {
    template<class T> class less {};
    template<class T, class Compare> void quickSortRecursive(T*, int, int, Compare);
    template<class T, class Compare> inline void quickSort(T *data, int count, Compare compare) {
        if (count > 1)
            quickSortRecursive(data, 0, count - 1, compare);
    }
}

class hkFourTransposedPointsf;

class hkgpConvexHull {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
};

class hkgpConvexHullImpl {
public:
    struct PositionAsTransform;
    struct Vertex {
        Vertex *m_next, *m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle {
        Triangle *m_next, *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        struct Plane {
            int m_c[3];
            hkInt64 m_d;
            int m_index;
        } m_plane;
        int m_id, m_index;
    };
    struct SortedTriangle {
        Triangle *m_triangle;
        float m_area;
    };
    struct Edge {
        Triangle *m_triangle;
        int m_index;
        static Edge unpack(hkUlong link) {
            Edge e;
            e.m_index = int(link) & 3;
            e.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
            return e;
        }
        Edge next() const {
            Edge e = { m_triangle, (9 >> (m_index * 2)) & 3 };
            return e;
        }
        Edge prev() const {
            Edge e = { m_triangle, (18 >> (m_index * 2)) & 3 };
            return e;
        }
        Edge across() const { return unpack(m_triangle->m_links[m_index]); }
    };
    template<class T> struct MeshList {
        void *m_allocator;
        T *m_first;
        int m_count;
        T *last() const {
            T *p = m_first;
            if (p)
                while (p->m_next) p = p->m_next;
            return p;
        }
    };
    struct Mesh : hkReferencedObject {
        MeshList<Vertex> m_vertices;
        MeshList<Triangle> m_triangles;
    };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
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

    static hkIntVector coordinates(const Vertex& v) {
        hkIntVector i;
        i.load<3>(reinterpret_cast<const unsigned*>(v.m_x));
        return i;
    }
    hkVector4f worldPosition(const Vertex& v) const { return worldPosition(coordinates(v)); }
    hkVector4f worldPosition(const hkIntVector& i) const {
        hkVector4f point;
        i.convertS32ToF32(point);
        point.zeroComponent<3>();
        hkVector4f pos;
        pos.setAddMul(m_origin, point, m_scaleInv);
        return pos;
      }
    template<class Transform> const hkVector4f& getCentroid() const;
    template<class Transform> void buildIndices();
};

// src: PC_PDB_2019 0x14181df70
template<> void hkgpConvexHullImpl::buildIndices<hkgpConvexHullImpl::PositionAsTransform>() {
    if (m_hasIndexing)
        return;

    hkArray<SortedTriangle> sorted;
    hkPointerMap<Triangle*, int> indices;
    hkArray<hkVector4f> planes;
    if (m_mesh.m_triangles.m_count) {
        sorted.reserveExactly(m_mesh.m_triangles.m_count);
        for (Triangle *t = m_mesh.m_triangles.m_first; t; t = t->m_next) {
            SortedTriangle& entry = *sorted.expandByUnchecked(1);
            entry.m_triangle = t;
            hkIntVector ic = coordinates(*t->m_vertices[2]);
            hkIntVector ib = coordinates(*t->m_vertices[1]);
            hkIntVector ia = coordinates(*t->m_vertices[0]);
            hkVector4f c = worldPosition(ic);
            hkVector4f b = worldPosition(ib);
            hkVector4f a = worldPosition(ia);
            hkVector4f ab, ac, normal;
            ab.setSub(b, a);
            ac.setSub(c, a);
            normal.setCross(ab, ac);
            entry.m_area = normal.length<3>().getReal();
        }
        hkAlgorithm::quickSort(sorted.begin(), sorted.getSize(), hkAlgorithm::less<SortedTriangle>());
        int index = 0;
        indices.reserve(m_mesh.m_triangles.m_count);
        planes.setSize(m_mesh.m_triangles.m_count);
        for (Triangle *t = m_mesh.m_triangles.m_first; t; t = t->m_next, ++index) {
            indices.insert(t, index);
            hkIntVector ic = coordinates(*t->m_vertices[2]);
            hkIntVector ib = coordinates(*t->m_vertices[1]);
            hkIntVector ia = coordinates(*t->m_vertices[0]);
            hkVector4f c = worldPosition(ic);
            hkVector4f b = worldPosition(ib);
            hkVector4f a = worldPosition(ia);
            hkVector4f ab, ac, plane;
            ab.setSub(b, a);
            ac.setSub(c, a);
            plane.setCross(ab, ac);
            plane.normalizeIfNotZero<3>();
            plane.setPlaneConstant(a);
            planes[index] = plane;
            t->m_index = index;
            t->m_plane.m_index = -1;
        }
    }
    int vertexIndex = 0;
    for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
        v->m_index = vertexIndex++;

    m_planes.clear();
    if (m_dimensions == 3) {
        hkArray<Edge> stack;
        for (int i = 0; i < sorted.getSize(); ++i) {
            Triangle *t = sorted[i].m_triangle;
            if (t->m_plane.m_index != -1)
                continue;
            const hkVector4f& plane = planes[indices.getWithDefault(t, -1)];
            t->m_plane.m_index = m_planes.getSize();
            m_planes.pushBack(plane);
            stack.clear();
            stack.pushBack(Edge::unpack(t->m_links[0]));
            stack.pushBack(Edge::unpack(t->m_links[1]));
            stack.pushBack(Edge::unpack(t->m_links[2]));
            while (stack.getSize()) {
                Edge edge = stack.back();
                stack.popBack();
                Triangle *neighbor = edge.m_triangle;
                if (neighbor->m_plane.m_index != -1)
                    continue;
                const hkVector4f& other = planes[indices.getWithDefault(neighbor, -1)];
                if (other.isNormalized<3>() &&
                    !(plane.dot<3>(other).getReal() >= m_config.m_minCosAngle))
                    continue;
                neighbor->m_plane.m_index = t->m_plane.m_index;
                stack.pushBack(edge.next().across());
                stack.pushBack(edge.prev().across());
            }
        }
    } else if (m_dimensions == 2) {
        hkVector4f center = getCentroid<PositionAsTransform>();
        Vertex *prev = m_mesh.m_vertices.last();
        for (Vertex *v = m_mesh.m_vertices.m_first; v; prev = v, v = v->m_next) {
            hkVector4f a = worldPosition(*prev);
            hkVector4f b = worldPosition(*v);
            hkVector4f edge;
            edge.setSub(b, a);
            hkVector4f& plane = m_planes.expandOne();
            plane.setCross(m_projectionPlane, edge);
            plane.normalizeIfNotZero<3>();
            plane.setW(-a.dot<3>(plane));
            plane.setFlipSign(plane, plane.dot4xyz1(center).signBitClear());
        }
    } else if (m_dimensions == 1) {
        hkVector4f a = worldPosition(*m_mesh.m_vertices.m_first);
        hkVector4f b = worldPosition(*m_mesh.m_vertices.last());
        hkVector4f plane;
        plane.setSub(b, a);
        plane.normalize<3>();
        plane.setPlaneConstant(b);
        m_planes.pushBack(plane);
        plane.setNeg<4>(plane);
        plane.setPlaneConstant(a);
        m_planes.pushBack(plane);
    }
    if (m_config.m_ensurePlaneEnclosing) {
        for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next) {
            for (int i = 0; i < m_planes.getSize(); ++i) {
                hkSimdFloat32 distance = m_planes[i].dot<3>(v->m_source) + m_planes[i].getComponent<3>();
                if (distance.isGreaterZero())
                    m_planes[i].setW(m_planes[i].getComponent<3>() - distance);
            }
        }
    }
    if (m_planes.getSize())
        m_planes.optimizeCapacity(0, true);
    m_hasIndexing = true;
}
}   // namespace f4m_14181df70
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
