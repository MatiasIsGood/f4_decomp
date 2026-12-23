// src/f4staging/f4blk_141950000_7_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419572c0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419572c0 {
// FUN_1419572c0: getLoopSurfaceArea  // src: Havok 2014.1.0 SDK, hkInternal.lib (hkgpMesh.obj; its symbol and variable
// records). File-static in the original unit; the shared map does not name it, so it goes under its placeholder with
// external linkage.
// Written after the Havok 2014.1.0 SDK (Common/Internal/GeometryProcessing/Topology/hkgpTopology.h and .inl).
// Surface area measure of a loop of mesh edges: collects the start and end vertex of every edge, takes the bounding box
// of those points and returns the sum of its three extents (zero for an empty loop).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PDB 1.10.155 (class, struct and member names, layouts; gaps named by their offset); private stand-ins until
// include/ has the classes
struct hkgpMeshBase
{
    struct Vertex
    {
        unsigned char unknown000[0x20];
        hkVector4f m_position;
        unsigned char unknown030[0x30];
    };

    struct Triangle
    {
        unsigned char unknown000[0x10];
        Vertex* m_vertices[3];
        unsigned char unknown028[0x48];

        Vertex& vertex(int i) const { return *m_vertices[i]; }
    };

    // src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (hkgpTopology::Edge)
    struct Edge
    {
        static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }

        Vertex& start() const { return m_triangle->vertex(m_index); }
        Vertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }

        Triangle* m_triangle;
        unsigned int m_index;
    };
};

namespace hkAabbUtil
{
    void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabbOut);
}

hkSimdReal FUN_1419572c0(const hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& loop)
{
    if (loop.getSize() != 0)
    {
        hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
        vertices.reserve(loop.getSize() * 2);
        for (int i = 0; i < loop.getSize(); i++)
        {
            // Q14: startPos and endPos are not in the PDB; binding the two positions to references first is the form that
            // matches (pushing them straight from the edge does not)
            const hkVector4f& startPos = loop[i].start().m_position;
            vertices.pushBack(startPos);
            const hkVector4f& endPos = loop[i].end().m_position;
            vertices.pushBack(endPos);
        }

        hkAabb aabb;
        hkAabbUtil::calcAabb(vertices.begin(), vertices.getSize(), aabb);

        hkVector4f lengths;
        lengths.setSub(aabb.m_max, aabb.m_min);
        return lengths.horizontalAdd<3>();
    }
    return hkSimdReal::getConstant<HK_QUADREAL_0>();
}
}   // namespace f4m_1419572c0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
