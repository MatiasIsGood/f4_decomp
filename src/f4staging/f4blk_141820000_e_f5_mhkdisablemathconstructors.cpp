// src/f4staging/f4blk_141820000_e_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14182e2e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182e2e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char DAT_142dcb198[], DAT_142dcb1b0[], DAT_142dcb200[];
class hkFourTransposedPointsf;

class hkgpConvexHull {
public:
    struct SimplifyConfig {
        int m_maxVertices;
        hkBool m_ensureContainment;
        float m_minArea, m_minEdgeLength;
        hkBool m_removeUnreferencedVertices, m_forceRebuild;
    };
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
        unsigned __int64 m_links[3];
    };
    template<class T> struct MeshList {
        void *m_allocator;
        T *m_first;
        int m_count;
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

    bool decimateVertices(int numVerticesToKeep, bool containment, bool useCgo);
    int build(const hkVector4f *points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl *domain);
    template<class Transform> void buildIndices();
    template<class Transform> hkResult buildMassProperties();
    template<class Count, class Index> int generateIndexedFaces(hkArray<Count>& vpf, hkArray<Index>& vi,
                                                                bool useSourceIndex, bool maximizeArea);
    hkResult simplify(const hkgpConvexHull::SimplifyConfig& config);

    __forceinline void getPositions(hkArray<hkVector4f>& points) const {
        hkVector4f *out = points.expandBy(m_mesh.m_vertices.m_count);
        for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
            *out++ = v->m_source;
    }
};

// src: PC_PDB_2019 0x14182e2e0
hkResult hkgpConvexHullImpl::simplify(const hkgpConvexHull::SimplifyConfig& config) {
    const bool hadMassProperties = m_hasMassProperties;
    const bool hadIndexing = m_hasIndexing;
    bool rebuild = config.m_forceRebuild;
    switch (m_dimensions) {
    case 0:
    case 1:
    case 2:
        break;
    case 3: {
        if (config.m_maxVertices >= 4) {
            int count = m_mesh.m_vertices.m_count;
            decimateVertices(config.m_maxVertices, config.m_ensureContainment, false);
            rebuild = m_mesh.m_vertices.m_count != count;
        }

        if (config.m_minArea > 0) {
            const hkSimdFloat32 area = hkSimdFloat32::fromFloat(config.m_minArea);
            const hkSimdFloat32 threshold = area + area;
            Triangle *face;
            do {
                hkSimdFloat32 smallest = threshold;
                face = 0;
                for (Triangle *t = m_mesh.m_triangles.m_first; t; t = t->m_next) {
                    hkVector4f ab, ac, normal;
                    ab.setSub(t->m_vertices[1]->m_source, t->m_vertices[0]->m_source);
                    ac.setSub(t->m_vertices[2]->m_source, t->m_vertices[0]->m_source);
                    normal.setCross(ab, ac);
                    hkSimdFloat32 magnitude = normal.length<3>();
                    if (magnitude.isLess(smallest)) {
                        smallest = magnitude;
                        face = t;
                    }
                }
                if (face) {
                    Vertex **verts = face->m_vertices;
                    int longest = 0;
                    hkSimdFloat32 length = verts[0]->m_source.distanceToSquared(verts[1]->m_source);
                    for (int i = 1; i < 3; ++i) {
                        hkSimdFloat32 d = verts[i]->m_source.distanceToSquared(verts[(i + 1) % 3]->m_source);
                        if (d.isGreater(length)) {
                            length = d;
                            longest = i;
                        }
                    }
                    if (longest == 0)
                        verts[2]->m_index = -1;
                    else if (longest == 1)
                        verts[0]->m_index = -1;
                    else
                        verts[1]->m_index = -1;
                    hkArray<hkVector4f> points;
                    points.reserve(m_mesh.m_vertices.m_count);
                    for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
                        if (v->m_index != -1)
                            points.pushBack(v->m_source);
                    if (build(points.begin(), points.getSize(), false, 0) == 3)
                        buildIndices<PositionAsTransform>();
                    rebuild = true;
                }
            } while (face && m_dimensions == 3);
        }

        if (config.m_removeUnreferencedVertices && m_dimensions == 3) {
            if (!m_hasIndexing) {
                char buffer[512];
                hkErrStream stream(buffer, sizeof(buffer));
                stream << DAT_142dcb198 << m_uid << DAT_142dcb1b0;
                if (hkError::messageError(0x79f9d886, buffer, DAT_142dcb200, 358))
                    __debugbreak();
            }
            hkArray<int> verticesPerFace, vertexIndices, usedIndices;
            do {
                verticesPerFace.clear();
                vertexIndices.clear();
                usedIndices.clear();
                generateIndexedFaces(verticesPerFace, vertexIndices, false, false);
                for (int i = 0; i < vertexIndices.getSize(); ++i)
                    if (usedIndices.indexOf(vertexIndices[i]) == -1)
                        usedIndices.pushBack(vertexIndices[i]);
                if (usedIndices.getSize() >= m_mesh.m_vertices.m_count)
                    break;
                rebuild = true;
                hkArray<hkVector4f> old_points, new_points;
                getPositions(old_points);
                new_points.setSize(usedIndices.getSize());
                for (int i = 0; i < usedIndices.getSize(); ++i)
                    new_points[i] = old_points[usedIndices[i]];
                if (build(new_points.begin(), new_points.getSize(), false, 0) == 3)
                    buildIndices<PositionAsTransform>();
            } while (m_dimensions == 3);
        }
        if (rebuild && m_dimensions == 3) {
            hkArray<hkVector4f> points;
            getPositions(points);
            build(points.begin(), points.getSize(), false, 0);
            if (hadIndexing)
                buildIndices<PositionAsTransform>();
            if (hadMassProperties) {
                // Q14: A named result shares the slot vacated by the indexing flag.
                const hkResult massResult = buildMassProperties<PositionAsTransform>();
            }
        }
        break;
    }
    default:
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_14182e2e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
