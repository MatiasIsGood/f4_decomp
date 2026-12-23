// src/f4staging/f4blk_141950000_0_f5_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142de0cf0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142de0cf0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141950600
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141950600 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142de0cf0
#define g_vectorfConstants DAT_143828450

struct hkgpMeshBase {
    struct Vertex {
        Vertex *m_next, *m_prev;
        hkVector4f m_source, m_position, m_normal;
    };
    struct Triangle {
        Triangle *m_next, *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;

        // The low two bits of each link identify the edge on the neighboring triangle.
        Triangle* neighbor(int edgeIndex, unsigned& index) const {
            hkUlong link = m_links[edgeIndex];
            index = unsigned(link) & 3;
            return reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        }
    };
    struct Edge {
        Triangle* m_triangle;
        unsigned m_index;
        Edge(Triangle* tri, unsigned index) : m_triangle(tri), m_index(index) {}
        Vertex* start() const { return m_triangle->m_vertices[int(m_index)]; }
        // Each pair of bits selects the next or previous vertex in cyclic order.
        Vertex* end() const { return m_triangle->m_vertices[(hkLong(9) >> hkLong(m_index << 1)) & 3]; }
        Vertex* apex() const { return m_triangle->m_vertices[(hkLong(18) >> hkLong(m_index << 1)) & 3]; }
        Edge link() const {
            Edge other(0, 0);
            other.m_triangle = m_triangle->neighbor(int(m_index), other.m_index);
            return other;
        }
        bool isMaster() const {
            const Vertex *a = start(), *b = end();
            for (int i = 0; i < 3; ++i) {
                if (a->m_position(i) < b->m_position(i)) return true;
                if (a->m_position(i) > b->m_position(i)) {
                    if (link().m_triangle) return false;
                    break;
                }
            }
            return true;
        }
    };
};

struct hkgpJobQueue;
template<class Item> struct MeshList {
    void* m_allocator;
    Item* m_first;
    int m_size;
};
class hkgpMesh : public hkReferencedObject {
    typedef hkgpMeshBase::Triangle Triangle;
    typedef hkgpMeshBase::Edge Edge;
    MeshList<hkgpMeshBase::Vertex> m_vertices;
    MeshList<Triangle> m_triangles;
public:
    void generateConcaveEdges(float offset, hkArray<hkVector4f>& edgesOut,
                              unsigned useWeight, hkgpJobQueue* jq) const;
};

namespace hkgpMeshInternals {
struct Segment {
    hkVector4f m_vertices[2], m_normals[2], m_offsets[2];
    hkSimdFloat32 m_offsetsValues[2];
    bool m_valid[2], m_planar;
    int m_depth;
};
struct ConcaveEdgeJob {
    struct Handle { ConcaveEdgeJob* m_job; };
    const hkgpMesh* m_mesh;
    hkArray<Segment> m_segments;
    hkArray<hkVector4f> m_edges;
    ConcaveEdgeJob(const hkgpMesh* mesh) : m_mesh(mesh) {}
    void run();
    static void* operator new(hk_size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
    }
    static void operator delete(void* p, hk_size_t size) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, int(size));
    }
};
}

struct hkgpJobQueue {
    struct IJob {
        virtual ~IJob();
        virtual void run() = 0;
        int m_id, m_multiplicity;
        hkInplaceArray<int, 8> m_dependencies;
        IJob(int count) : m_id(-1), m_multiplicity(count) {}
        static void* operator new(hk_size_t size) {
            return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
        }
    };
    template<class T> struct Box : IJob {
        T m_job;
        Box(const T& job, int count) : IJob(count), m_job(job) {}
        virtual ~Box();
        virtual void run();
    };
    template<class T> void appendJob(const T& job, int multiplicity);
private:
    friend class hkgpMesh;
    void push(IJob* job);
public:
    void waitForCompletion();
};

static __forceinline hkSimdFloat32 signedVolume6(const hkVector4f& a, const hkVector4f& b,
                                               const hkVector4f& c, const hkVector4f& d) {
    hkMatrix3f basis;
    basis.getColumn<0>().setSub(b, a);
    basis.getColumn<1>().setSub(c, a);
    basis.getColumn<2>().setSub(d, a);
    return basis.getDeterminant();
}

// src: PC_PDB_2019 0x141950600
void hkgpMesh::generateConcaveEdges(float offset, hkArray<hkVector4f>& edgesOut,
                                    unsigned useWeight, hkgpJobQueue* jq) const {
    using namespace hkgpMeshInternals;
    hkVector4fComparison weighted;
    weighted.set(useWeight ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);
    hkArray<ConcaveEdgeJob*> jobs;
    ConcaveEdgeJob* job = 0;
    for (Triangle* tri = m_triangles.m_first; tri; tri = tri->m_next) {
        if (!tri->m_plane.isNormalized<3>()) continue;
        for (int i = 0; i < 3; ++i) {
            Edge e(tri, i);
            if (!e.isMaster()) continue;
            Triangle* other = e.link().m_triangle;
            hkVector4f normal = tri->m_plane;
            if (!other || !other->m_plane.isNormalized<3>()) continue;
            const hkVector4f adjacent = other->m_plane;
            if (adjacent.dot<3>(normal) > hkSimdFloat32::fromFloat(0.9999f)) continue;
            normal.add(adjacent);

            const hkVector4f a = e.start()->m_position;
            const hkVector4f b = e.end()->m_position;
            const hkVector4f c = e.apex()->m_position;
            const hkVector4f d = e.link().apex()->m_position;
            const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
            const hkSimdFloat32 determinant = signedVolume6(a, b, c, d);
            if (determinant < epsilon) continue;
            if (!normal.normalizeIfNotZero<3>()) continue;

            hkVector4f direction;
            direction.setSub(e.end()->m_position, e.start()->m_position);
            if (!job) {
                job = new ConcaveEdgeJob(this);
                jobs.pushBack(job);
            }

            // The job computes the offset vectors and validates the endpoints.
            Segment segment;
            segment.m_vertices[0] = e.start()->m_position;
            segment.m_vertices[1] = e.end()->m_position;
            segment.m_normals[0] = normal;
            segment.m_normals[1] = normal;
            hkSimdFloat32 startWeight, endWeight;
            startWeight.setSelect(weighted, e.start()->m_source.getComponent<3>(),
                                  hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            endWeight.setSelect(weighted, e.end()->m_source.getComponent<3>(),
                                  hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            hkSimdFloat32 distance = hkSimdFloat32::fromFloat(offset);
            segment.m_offsetsValues[0].setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), startWeight * distance);
            segment.m_offsetsValues[1].setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), endWeight * distance);
            segment.m_depth = 0;
            job->m_segments.pushBack(segment);

            const hkVector4f startNormal = e.start()->m_normal;
            if (direction.dot<3>(startNormal).isLessZero()) {
                Segment corner;
                corner.m_offsetsValues[0] = segment.m_offsetsValues[0];
                corner.m_offsetsValues[1] = segment.m_offsetsValues[1];
                corner.m_vertices[0] = e.start()->m_position;
                corner.m_vertices[1] = e.start()->m_position;
                corner.m_normals[0] = startNormal;
                corner.m_normals[1] = normal;
                corner.m_depth = 0;
                job->m_segments.pushBack(corner);
            }

            const hkVector4f endNormal = e.end()->m_normal;
            if (direction.dot<3>(endNormal).isGreaterZero()) {
                Segment corner;
                corner.m_offsetsValues[0] = segment.m_offsetsValues[0];
                corner.m_offsetsValues[1] = segment.m_offsetsValues[1];
                corner.m_vertices[0] = e.end()->m_position;
                corner.m_vertices[1] = e.end()->m_position;
                corner.m_normals[0] = endNormal;
                corner.m_normals[1] = normal;
                corner.m_depth = 0;
                job->m_segments.pushBack(corner);
            }

            if (job->m_segments.getSize() >= 64) {
                if (jq) {
                    ConcaveEdgeJob::Handle handle = {job};
                    jq->appendJob(handle, 1);
                } else job->run();
                job = 0;
            }
        }
    }

    if (job) {
        if (jq) {
            ConcaveEdgeJob::Handle handle = {job};
            jq->push(new hkgpJobQueue::Box<ConcaveEdgeJob::Handle>(handle, 1));
        } else job->run();
    }
    if (jq) jq->waitForCompletion();
    for (int i = 0; i < jobs.getSize(); ++i) {
        edgesOut.append(jobs[i]->m_edges);
        delete jobs[i];
    }
}
}   // namespace f4m_141950600
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
