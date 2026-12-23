// src/f4staging/f4blk_141970000_5_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141975e50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141975e50 {
// src: PC_PDB_2019 0x141975e50
// layouts: PDB facts (hklayout), reduced to the types this function touches
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkAabb;
class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool isPointInside(const hkVector4f& p, hkBool b, float t) const;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};
struct hkgpMeshBase
{
    struct Triangle;
    struct Edge
    {
        Triangle* m_triangle;
        unsigned int m_index;
        Edge() : m_triangle(0), m_index(0) {}
    };
};
extern hkgpMeshBase::Edge DAT_145b07e60;
extern unsigned DAT_145b07e70;
static __forceinline const hkgpMeshBase::Edge& defaultEdge()
{
    if (!(DAT_145b07e70 & 1))
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}
class hkgpMesh : public hkReferencedObject
{
public:
    class IConvexOverlap
    {
    public:
        class IConvexShape
        {
        public:
            virtual ~IConvexShape() {}
            virtual hkAabb getBoundingBox() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const = 0;
        };
        virtual ~IConvexOverlap();
    };
    struct Location
    {
        struct Region
        {
            enum eType { UNKNOWN };
            eType m_type;
            hkgpMeshBase::Edge m_feature;
            Region() : m_type(UNKNOWN), m_feature(defaultEdge()) {}
        };
        hkVector4f m_normal, m_pseudoNormal, m_coordinates, m_projection;
        hkSimdFloat32 m_squaredDistance, m_inside;
        Region m_region;
        hkSimdFloat32 getSignedDistance() const
        {
            hkSimdFloat32 d = m_squaredDistance.sqrt();
            d.mul(m_inside);
            return d;
        }
        Location() : m_region()
        {
            m_normal.setZero();
            m_pseudoNormal.setZero();
            m_coordinates.setZero();
            m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
        }
    };
    struct ExternShape : public IConvexOverlap::IConvexShape
    {
        const hkVector4f* m_vertices;
        int m_numVertices;
        ExternShape(const hkVector4f* v, int n) : m_vertices(v), m_numVertices(n) {}
        virtual hkAabb getBoundingBox() const;
        virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const;
    };
    hkgpConvexHull* getConvexHull() const;
    bool computeOffsetPoint(const hkSimdFloat32& a, const hkVector4f& b, hkVector4f& c, int d, bool e) const;
    void locate(const hkVector4f& p, Location& l, hkBool b) const;
    bool checkOverlap(IConvexOverlap::IConvexShape* s, float m, bool b) const;
    char m_pad[0x30];
    const hkgpMesh::IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f,hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;
    hkArray<hkgpMeshBase::Triangle*,hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};
struct hkgpMeshInternals : public hkgpMesh
{
    struct Segment
    {
        hkVector4f m_vertices[2];
        hkVector4f m_normals[2];
        hkVector4f m_offsets[2];
        hkSimdFloat32 m_offsetsValues[2];
        bool m_valid[2];
        bool m_planar;
        int m_depth;
    };
    struct ConcaveEdgeJob
    {
        void run();
        const hkgpMesh* m_mesh;
        hkArray<hkgpMeshInternals::Segment,hkContainerHeapAllocator> m_segments;
        hkArray<hkVector4f,hkContainerHeapAllocator> m_edges;
    };
};

static_assert(sizeof(hkgpMesh::Location) == 128 && sizeof(hkgpMesh::ExternShape) == 24, "mesh queries");
static_assert(sizeof(hkgpMeshInternals::Segment) == 144 && sizeof(hkgpMeshInternals::ConcaveEdgeJob) == 40, "segment job");

void hkgpMeshInternals::ConcaveEdgeJob::run()
{
    const hkgpConvexHull* hull = m_mesh->getConvexHull();
    if (!m_segments.getSize()) return;
    for (int i = 0; i < m_segments.getSize(); ++i)
    {
        Segment& s = m_segments[i];
        for (int j = 0; j < 2; ++j)
        {
            s.m_offsets[j] = s.m_vertices[j];
            s.m_valid[j] = m_mesh->computeOffsetPoint(s.m_offsetsValues[j], s.m_normals[j], s.m_offsets[j], 8, true);
        }
    }
    do
    {
        Segment s = m_segments.back();
        m_segments.popBack();
        if (s.m_valid[0] && s.m_valid[1])
        {
            hkVector4f m;
            m.setInterpolate(s.m_offsets[0], s.m_offsets[1], hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            bool inside = true;
            if (hull) inside = bool(hull->isPointInside(m, true, 0.0f));
            if (!inside)
                continue;
            hkSimdFloat32 mf;
            mf.setAdd(s.m_offsetsValues[0], s.m_offsetsValues[1]);
            mf.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            hkSimdFloat32 thr; thr.setFromFloat(0.99f); thr.mul(mf);
            bool skip;
            {
                hkgpMesh::Location l;
                m_mesh->locate(m, l, true);
                hkSimdFloat32 twice; twice.setAdd(mf, mf);
                skip = !(l.getSignedDistance().isGreater(thr) && l.getSignedDistance().isLess(twice));
            }
            if (!skip)
            {
                hkVector4f vtx[4] = {s.m_vertices[0], s.m_vertices[1], s.m_offsets[0], s.m_offsets[1]};
                hkgpMesh::ExternShape es(vtx, 4);
                hkSimdFloat32 neg; neg.setZero(); neg.sub(mf);
                if (!m_mesh->checkOverlap(&es, neg.getReal() * 0.01f, true))
                {
                    m_edges.append(s.m_offsets, 2);
                    continue;
                }
            }
        }
        if (s.m_depth < 5)
        {
            hkVector4f mn;
            hkSimdFloat32 mf;
            hkVector4f mv;
            mv.setInterpolate(s.m_vertices[0], s.m_vertices[1], hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            mn.setInterpolate(s.m_normals[0], s.m_normals[1], hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            mf.setAdd(s.m_offsetsValues[0], s.m_offsetsValues[1]);
            mf.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            if (mn.normalize3IfNotZero() == HK_SUCCESS)
            {
                hkVector4f mo(mv);
                const hkSimdFloat32 midpointDistance = mf;
                const hkVector4f midpointNormal = mn;
                bool mp = m_mesh->computeOffsetPoint(mf, mn, mo, 8, true);
                Segment& a = m_segments.expandOne();
                a = s;
                a.m_vertices[1] = mv; a.m_normals[1] = midpointNormal; a.m_offsets[1] = mo; a.m_offsetsValues[1] = midpointDistance; a.m_valid[1] = mp; a.m_depth++;
                Segment& b = m_segments.expandOne();
                b = s;
                b.m_vertices[0] = mv; b.m_normals[0] = midpointNormal; b.m_offsets[0] = mo; b.m_offsetsValues[0] = midpointDistance; b.m_valid[0] = mp; b.m_depth++;
            }
        }
    } while (m_segments.getSize());
}
}   // namespace f4m_141975e50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
