// src/f4staging/f4blk_141820000_a_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14182a170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182a170 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182a170, hkgpConvexHullImpl::generateVertexAdjacencyGraph, hkgpConvexHullInternals.h:2184-2210);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:454 (hkArray<int>& edgesOut, hkArray<int>& vertexOffsetsOut, const).
// Error text/ids/line from the game's own strings (the hkErrStream expansion is the one the prelude uses for HK_ERROR).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Triangle : public Item
    {
        Vertex* m_vertices[3];            // 0x10
        unsigned __int64 m_links[3];      // 0x28
        __int64 m_planeBytes[4];          // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // config, hull, mesh header
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x1e8 - 0x58];
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    void generateVertexAdjacencyGraph(hkArray<int>& edgesOut, hkArray<int>& vertexOffsetsOut) const;
};

void hkgpConvexHullImpl::generateVertexAdjacencyGraph(hkArray<int>& edgesOut, hkArray<int>& vertexOffsetsOut) const
{
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    hkArray<hkArray<int> > links;
    links.setSize(m_vertices.m_numUsed);
    for (const Triangle* t = static_cast<const Triangle*>(m_triangles.m_used); t; t = static_cast<const Triangle*>(t->m_next))
    {
        for (int i = 0; i < 3; ++i)
        {
            hkArray<int>& l = links[t->m_vertices[i]->m_index];
            const int next = (9 >> (i << 1)) & 3;
            l.pushBack(t->m_vertices[next]->m_index);
        }
    }

    edgesOut.clear();
    edgesOut.reserve(m_triangles.m_numUsed * 3 + m_vertices.m_numUsed);
    const int n = m_vertices.m_numUsed;
    vertexOffsetsOut.reserve(n);
    vertexOffsetsOut.setSizeUnchecked(n);

    for (int i = 0, offset = 0; i < links.getSize(); ++i)
    {
        edgesOut.pushBack(links[i].getSize());
        for (int j = 0; j < links[i].getSize(); ++j)
        {
            edgesOut.pushBack(links[i][j]);
        }
        vertexOffsetsOut[i] = offset;
        offset = offset + 1 + links[i].getSize();
    }
}
}   // namespace f4m_14182a170
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
