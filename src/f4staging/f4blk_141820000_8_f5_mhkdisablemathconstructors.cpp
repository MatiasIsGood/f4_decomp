// src/f4staging/f4blk_141820000_8_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141828550
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141828550 {
// F4Decomp nm_cc60df91a5b24dd39f02, rechecked on 2026-12-12.2.
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char DAT_142dcb368[], DAT_142dcb390[], DAT_142dcb3a8[];
extern const char DAT_142dcb200[]; // source file name used by the warnings
int __cdecl FUN_1416ddfb0(int id, const char *description, const char *file, int line);

namespace hkAlgorithm
{
template <typename T> class less
{
  public:
    __forceinline hkBool32 operator()(const T &a, const T &b) const { return a < b; }
};
template <typename T, typename L> void quickSortRecursive(T *pArr, int d, int h, L cmpLess);
template <typename T, typename L> inline void quickSort(T *pArr, int numElements, L cmpLess)
{
    if (numElements > 1)
    {
        quickSortRecursive(pArr, 0, numElements - 1, cmpLess);
    }
}
template <typename T> inline void quickSort(T *pArr, int numElements) { quickSort(pArr, numElements, less<T>()); }
} // namespace hkAlgorithm

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    __forceinline hkGeometry() {}
    virtual ~hkGeometry();
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkStridedVertices
{
    __forceinline hkStridedVertices(const hkArray<hkVector4f, hkContainerHeapAllocator> &v)
    {
        m_vertices = reinterpret_cast<const float *>(v.begin());
        m_numVertices = v.getSize();
        m_striding = sizeof(hkVector4f);
    }
    const float *m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull
{
  public:
    enum Inputs
    {
        INTERNAL_VERTICES = 0
    };
    struct BuildConfig
    {
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };
    int getDimensions() const;
    int getNumVertices() const;
    BuildConfig &getConfiguration();
    const hkVector4f &getProjectionPlane() const;
    void generateGeometry(Inputs inputs, hkGeometry &geometry, int materialBase, bool b) const;
    int build(const hkStridedVertices &vertices, const BuildConfig &config);
    int buildPlanar(const hkStridedVertices &vertices, const hkVector4f &plane, const BuildConfig &config);
};

extern const __m128 DAT_142dcb490;
extern const float DAT_142c68f04, DAT_142d34dc8, DAT_142c89518, DAT_142cbf224, DAT_142c48d60;
struct hkgpCgo
{
    struct Tracker;
    struct IProgress;
    struct ClusterData;
    struct Config
    {
        __forceinline Config()
        {
            m_semantic = 0;
            m_combinator = 0;
            _mm_store_ps(&m_maxAngle, DAT_142dcb490);
            m_updateThreshold = 0;
            m_degenerateTolerance = DAT_142c68f04;
            m_inverseOrientation = false;
            m_proportionalShrinking = false;
            m_multiPass = false;
            m_multiThreaded = true;
            m_protectNakedBoundaries = false;
            m_protectMaterialBoundaries = false;
            m_decimateComponents = false;
            m_tracker = nullptr;
            m_minDistance = DAT_142d34dc8;
            m_minConvergence = DAT_142c89518;
            m_maxDistance = DAT_142cbf224;
            m_project = true;
            m_buildClusters = true;
            m_useAccumulatedError = false;
            m_useLegacySolver = false;
        }
        int m_semantic;
        int m_combinator;
        float m_maxDistance;
        float m_maxShrink;
        __declspec(align(16)) float m_maxAngle;
        float m_minEdgeRatio, m_maxAngleDrift, m_weldDistance;
        float m_updateThreshold;
        float m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
        hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
        Tracker *m_tracker;
        int m_solverAccuracy;
        float m_minDistance;
        float m_minConvergence;
        hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
    };
    static_assert(sizeof(Config) == 80, "optimizer config");
    static void optimize(const Config &config, hkGeometry &geometry, IProgress *progress,
                         hkArray<ClusterData, hkContainerHeapAllocator> *clusters);
};

class hkgpConvexHullImpl
{
  public:
    struct PositionAsTransform
    {
    };
    struct WorldPosition;

    struct Vertex;
    struct VertexBlock;

    struct Vertex
    {
        Vertex *m_next;
        Vertex *m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    static_assert(sizeof(Vertex) == 64, "hull vertex");
    struct PooledVertex : Vertex
    {
        VertexBlock *m_block;
    };

    struct VertexBlock
    {
        char m_items[0xa08];
        VertexBlock *m_prev;
        VertexBlock *m_next;
        int m_used;
    };

    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;
    };
    struct Triangle
    {
        Triangle *m_next;
        Triangle *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    static_assert(sizeof(Triangle) == 104, "hull face");

    struct Edge
    {
        __forceinline Edge() {}
        __forceinline Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
        __forceinline Vertex *start() const { return m_triangle->m_vertices[m_index]; }
        __forceinline Vertex *end() const { return m_triangle->m_vertices[(9 >> (unsigned(m_index) * 2)) & 3]; }
        __forceinline Vertex *apex() const { return m_triangle->m_vertices[(0x12 >> (unsigned(m_index) * 2)) & 3]; }
        __forceinline Edge next() const { return Edge(m_triangle, (9 >> (unsigned(m_index) * 2)) & 3); }
        __forceinline Edge prev() const { return Edge(m_triangle, (0x12 >> (unsigned(m_index) * 2)) & 3); }
        __forceinline Edge link() const
        {
            const hkUlong l = m_triangle->m_links[m_index];
            Edge r;
            r.m_index = int(l) & 3;
            r.m_triangle = reinterpret_cast<Triangle *>(l & ~hkUlong(3));
            return r;
        }
        __forceinline bool isValid() const { return m_triangle != nullptr; }
        __forceinline bool operator!=(const Edge &o) const
        {
            return (hkUlong(m_triangle) + unsigned(m_index)) != (hkUlong(o.m_triangle) + unsigned(o.m_index));
        }
        Triangle *m_triangle;
        int m_index;
    };

    struct SortedEdge
    {
        __forceinline bool operator<(const SortedEdge &o) const { return m_volume < o.m_volume; }
        Edge m_edge;
        float m_volume;
    };

    struct VertexIterator
    {
        __forceinline VertexIterator(Vertex *v) : m_item(v) {}
        __forceinline operator const void *() const { return m_item ? this : nullptr; }
        __forceinline void next()
        {
            if (m_item)
                m_item = m_item->m_next;
        }
        Vertex *m_item;
    };

    struct VertexPool
    {
        void FUN_14182ce30(Vertex *v);
        __forceinline void release(Vertex *v)
        {
            Vertex *next = v->m_next;
            Vertex *prev = v->m_prev;
            if (next)
                next->m_prev = prev;
            if (prev)
                prev->m_next = next;
            else
                m_used = next;
            --m_size;
            VertexBlock *block = static_cast<PooledVertex *>(v)->m_block;
            if (--block->m_used == 0)
            {
                if (block->m_prev)
                    block->m_prev->m_next = block->m_next;
                else
                    m_blocks = block->m_next;
                if (block->m_next)
                    block->m_next->m_prev = block->m_prev;
                hkContainerHeapAllocator().get(this).blockFree(block, sizeof(VertexBlock));
            }
        }
        VertexBlock *m_blocks;
        Vertex *m_used;
        int m_size;
    };

    struct TrianglePool
    {
        void *m_blocks;
        Triangle *m_used;
        int m_size;
    };

    struct Mesh
    {
        void *m_a;
        void *m_b;
        VertexPool m_vertices;
        TrianglePool m_triangles;
    };

    bool decimateVertices(int numVerticesToKeep, bool containment, bool useCgo);
    int build(const hkVector4f *points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl *domain);
    hkBool ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);
    template <typename T> void buildIndices();
    template <typename T> hkResult buildMassProperties();
    void refitDomainFromSources();

    __forceinline void getVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &out) const
    {
        hkVector4f *p = out.expandBy(m_mesh.m_vertices.m_size);
        for (const Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
        {
            *p++ = v->m_source;
        }
    }

    __forceinline float computeVolume(const Edge &e) const;
    __forceinline void decimate3D(int &numVerticesToKeep, bool containment, bool &result,
                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);
    __forceinline void decimate2D(int &numVerticesToKeep, bool containment, bool &result,
                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
    __declspec(align(16)) char m_pad0[0x110 - 0x60];
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    char m_pad1[0x1e0 - 0x140];
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

struct hkgpConvexHullImpl::WorldPosition
{
    __forceinline WorldPosition(const hkVector4f &s, const hkVector4f &o) : m_scale(s), m_origin(o) {}
    static __forceinline void getInts(const Vertex *v, hkIntVector &q) { q.set(v->m_x[0], v->m_x[1], v->m_x[2], 0); }
    static __forceinline void getInts(const int *x, hkIntVector &q) { q.set(x[0], x[1], x[2], 0); }
    static __forceinline hkIntVector ints(const Vertex *v)
    {
        hkIntVector iv;
        iv.set(v->m_x[0], v->m_x[1], v->m_x[2], 0);
        return iv;
    }
    __forceinline void convert(hkIntVector iv, hkVector4f &out) const
    {
        hkVector4f f;
        iv.convertS32ToF32(f);
        f.zeroComponent<3>();
        out.setAddMul(m_origin, f, m_scale);
    }
    __forceinline void get(const Vertex *v, hkVector4f &out) const
    {
        const hkIntVector iv = ints(v);
        convert(iv, out);
    }
    __forceinline hkVector4f at(const hkIntVector &iv) const
    {
        hkVector4f r;
        convert(iv, r);
        return r;
    }
    const hkVector4f &m_scale;
    const hkVector4f &m_origin;
};

__forceinline float hkgpConvexHullImpl::computeVolume(const Edge &e) const
{
    const Vertex *v0 = e.end();
    const Vertex *v1 = e.start();
    const WorldPosition transform(m_scaleInv, m_origin);
    hkVector4f o0;
    transform.get(v0, o0);
    hkIntVector q1;
    transform.getInts(v1, q1);
    hkIntVector q2;
    transform.getInts(e.apex()->m_x, q2);
    hkIntVector q3;
    transform.getInts(e.link().apex(), q3);
    hkVector4f d1;
    d1.setSub(transform.at(q1), o0);
    hkVector4f d2;
    d2.setSub(transform.at(q2), o0);
    hkVector4f d3;
    d3.setSub(transform.at(q3), o0);
    hkMatrix3f m;
    m.setCols(d1, d2, d3);
    const hkSimdFloat32 det = m.getDeterminant();
    return det.getReal();
}

__forceinline void hkgpConvexHullImpl::decimate3D(int &numVerticesToKeep, bool containment, bool &result,
                                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources)
{
    if (numVerticesToKeep < 4)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << DAT_142dcb368 << numVerticesToKeep << DAT_142dcb390;
            FUN_1416ddfb0(0xc25bdde6, assertBuf, DAT_142dcb200, 0x659);
        }
        numVerticesToKeep = 4;
    }
    if (m_mesh.m_vertices.m_size > numVerticesToKeep)
    {
        const bool hasIndexing = m_hasIndexing;
        hkArray<hkVector4f, hkContainerHeapAllocator> backupVertices;
        const bool hasMassProperties = m_hasMassProperties;
        const hkResult r0 = backupVertices.reserve(m_mesh.m_vertices.m_size);
        hkArray<SortedEdge, hkContainerHeapAllocator> edges;
        const hkResult r1 = edges.reserveExactly(m_mesh.m_vertices.m_size);
        while (m_mesh.m_vertices.m_size > numVerticesToKeep)
        {
            backupVertices.clear();
            getVertexPositions(backupVertices);
            edges.clear();
            for (Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
            {
                v->m_scratch = 0.0f;
            }
            for (Triangle *t = m_mesh.m_triangles.m_used; t; t = t->m_next)
            {
                for (int i = 0; i < 3; ++i)
                {
                    Edge e(t, i);
                    if (e.start()->m_scratch == 0.0f)
                    {
                        float volume = 0.0f;
                        Edge it;
                        it = Edge(e.m_triangle, e.m_index);
                        do
                        {
                            volume += computeVolume(it);
                            it = it.prev().link();
                        } while (it.isValid() && it != e);
                        if (!it.isValid())
                        {
                            it = e.link().next();
                            while (it.isValid())
                            {
                                volume += computeVolume(it);
                                it = it.link().next();
                            }
                        }
                        SortedEdge &sorted = edges.expandOne();
                        sorted.m_edge = e;
                        sorted.m_volume = volume;
                        e.start()->m_scratch = 1.0f;
                    }
                }
            }
            for (Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
            {
                v->m_scratch = 0.0f;
            }
            hkAlgorithm::quickSort(edges.begin(), edges.getSize());
            const int numToRemove = m_mesh.m_vertices.m_size - numVerticesToKeep;
            int numRemoved;
            for (numRemoved = 0; numRemoved < numToRemove; ++numRemoved)
            {
                edges[numRemoved].m_edge.start()->m_scratch += 1.0f;
                const Edge e(edges[numRemoved].m_edge.m_triangle, edges[numRemoved].m_edge.m_index);
                Edge it;
                it = Edge(e.m_triangle, e.m_index);
                bool shared = false;
                do
                {
                    Vertex *v = it.end();
                    v->m_scratch += 1.0f;
                    if (v->m_scratch > 1.0f)
                        shared = true;
                    it = it.prev().link();
                } while (it.isValid() && it != e);
                if (!it.isValid())
                {
                    it = e.link().next();
                    while (it.isValid())
                    {
                        Vertex *v = it.end();
                        v->m_scratch += 1.0f;
                        if (v->m_scratch > 1.0f)
                            shared = true;
                        it = it.link().next();
                    }
                }
                if (shared)
                {
                    break;
                }
            }
            for (int j = 0; j < numRemoved; ++j)
            {
                m_mesh.m_vertices.release((edges.begin()[j]).m_edge.start());
            }
            hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
            getVertexPositions(vertices);
            if (build(vertices.begin(), vertices.getSize(), false, nullptr) == -1)
            {
                build(backupVertices.begin(), backupVertices.getSize(), false, nullptr);
                result = false;
                break;
            }
        }
        if (result && containment)
        {
            buildIndices<PositionAsTransform>();
            ensureContainment(sources);
        }
        if (hasIndexing)
        {
            buildIndices<PositionAsTransform>();
        }
        if (hasMassProperties)
        {
            buildMassProperties<PositionAsTransform>();
        }
    }
}

__forceinline void hkgpConvexHullImpl::decimate2D(int &numVerticesToKeep, bool containment, bool &result,
                                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources)
{
    if (numVerticesToKeep < 3)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << DAT_142dcb368 << numVerticesToKeep << DAT_142dcb3a8;
            FUN_1416ddfb0(0xc25bdde7, assertBuf, DAT_142dcb200, 0x6ab);
        }
        numVerticesToKeep = 3;
    }
    if (m_mesh.m_vertices.m_size > numVerticesToKeep)
    {
        const bool hasMassProperties = m_hasMassProperties;
        const bool hasIndexing = m_hasIndexing;
        hkArray<Vertex *, hkContainerHeapAllocator> vertices;
        do
        {
            hkSimdFloat32 minArea = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            int best = -1;
            for (VertexIterator it(m_mesh.m_vertices.m_used); it; it.next())
            {
                vertices.pushBack(it.m_item);
            }
            const int n = vertices.getSize();
            for (int i = 0, j = n - 1, k = n - 2; i < vertices.getSize(); k = j, j = i, ++i)
            {
                const hkVector4f &a = vertices.begin()[k]->m_source;
                hkVector4f e0;
                e0.setSub(vertices[j]->m_source, a);
                hkVector4f e1;
                e1.setSub(vertices[i]->m_source, a);
                hkVector4f normal;
                normal.setCross(e0, e1);
                const hkSimdFloat32 area = normal.length<3>();
                if (area.isLess(minArea))
                {
                    minArea = area;
                    best = j;
                }
            }
            m_mesh.m_vertices.FUN_14182ce30(vertices[best]);
            vertices.clear();
        } while (m_mesh.m_vertices.m_size > numVerticesToKeep);
        refitDomainFromSources();
        if (result && containment)
        {
            ensureContainment(sources);
        }
        if (hasIndexing)
        {
            buildIndices<PositionAsTransform>();
        }
        if (hasMassProperties)
        {
            buildMassProperties<PositionAsTransform>();
        }
    }
}

// src: PC_PDB_2019 0x141828550
bool hkgpConvexHullImpl::decimateVertices(int numVerticesToKeep, bool containment, bool useCgo)
{
    if (useCgo)
    {
        hkgpConvexHull *current = m_hull;
        const bool hasIndexing = m_hasIndexing;
        const bool hasMassProperties = m_hasMassProperties;
        const int dimensions = current->getDimensions();
        if (current->getNumVertices() > numVerticesToKeep)
        {
            if (dimensions >= 2)
            {
                hkGeometry geometry;
                current->generateGeometry(hkgpConvexHull::INTERNAL_VERTICES, geometry, 0, false);
                hkgpCgo::Config cgoConfig;
                cgoConfig.m_maxVertices = numVerticesToKeep;
                if (containment)
                {
                    cgoConfig.m_maxShrink = 0.0f;
                }
                else
                {
                    cgoConfig.m_maxShrink = DAT_142c48d60;
                }
                cgoConfig.m_solverAccuracy = 0x40;
                hkgpCgo::optimize(cgoConfig, geometry, nullptr, nullptr);
                hkgpConvexHull *hull = m_hull;
                const hkgpConvexHull::BuildConfig &original = hull->getConfiguration();
                hkgpConvexHull::BuildConfig hullConfig;
                memcpy(&hullConfig, &original, 4);
                memcpy(&hullConfig.m_minCosAngle, &original.m_minCosAngle, 4);
                hkUint32 flags;
                memcpy(&flags, &original.m_setSourceIndices, 4);
                memcpy(&hullConfig.m_internalInputs, &original.m_internalInputs, 4);
                memcpy(&hullConfig.m_setSourceIndices, &flags, 4);
                hullConfig.m_buildIndices = !!hasIndexing;
                hullConfig.m_buildMassProperties = !!hasMassProperties;
                if (dimensions < 3)
                {
                    const hkVector4f plane = hull->getProjectionPlane();
                    return hull->buildPlanar(geometry.m_vertices, plane, hullConfig) != -1;
                }
                else
                {
                    return hull->build(geometry.m_vertices, hullConfig) != -1;
                }
            }
            return false;
        }
        return true;
    }
    else
    {
        bool result = m_dimensions != -1;
        hkArray<hkVector4f, hkContainerHeapAllocator> sources;
        if (containment)
        {
            getVertexPositions(sources);
        }

        switch (m_dimensions)
        {
        case 3:
            decimate3D(numVerticesToKeep, containment, result, sources);
            break;
        case 2:
            decimate2D(numVerticesToKeep, containment, result, sources);
            break;
        }
        return result;
    }
}
}   // namespace f4m_141828550
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
