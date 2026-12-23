// src/f4staging/f4blk_141970000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141979890
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141979890 {
// src: rebuilt from the listing, PDB layout (hkgpIndexedMesh.cpp:392-395) and Havok 2014 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:59-140 (Edge: ip1mod3/ip2mod3, link, turnCw, turnCcw, operator==) and AbstractMesh/hkgpAbstractMesh.h:103 (Triangle::link). Layout copy: only the fields the function touches.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkgpIdxTriangle
{
    char m_pad[0x28];
    unsigned __int64 m_links[3];   // 0x28
    inline unsigned __int64 link(int i) const { return m_links[i]; }
};
struct hkgpIdxEdge
{
    inline hkgpIdxEdge() {}
    inline hkgpIdxEdge(hkgpIdxTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    inline hkgpIdxEdge(unsigned __int64 uid) { m_index = (unsigned)(uid & 3); uid = hkClearBits(uid, 3); m_triangle = *(hkgpIdxTriangle**)&uid; }
    static inline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
    static inline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
    inline unsigned __int64 uid() const { return (*(const unsigned __int64*)&m_triangle) + (unsigned __int64)m_index; }
    inline hkgpIdxEdge next() const { return hkgpIdxEdge(m_triangle, ip1mod3(m_index)); }
    inline hkgpIdxEdge prev() const { return hkgpIdxEdge(m_triangle, ip2mod3(m_index)); }
    inline hkgpIdxEdge link() const { return hkgpIdxEdge(m_triangle->link(m_index)); }
    inline hkgpIdxEdge turnCcw() const { return link().next(); }
    inline hkgpIdxEdge turnCw() const { return prev().link(); }
    inline bool operator==(const hkgpIdxEdge& e) const { return uid() == e.uid(); }
    inline bool operator!=(const hkgpIdxEdge& e) const { return uid() != e.uid(); }
    hkgpIdxTriangle* m_triangle;   // 0x0
    unsigned m_index;              // 0x8
};

// src: PDB (hkgpIndexedMesh::getReachableRing, PC_PDB_2019); layout copy keeps only the size
struct hkgpIndexedMesh
{
    char m_layout[0x90];
    int getReachableRing(hkgpIdxEdge edge, hkArray<hkgpIdxTriangle*, hkContainerHeapAllocator>& ring) const;
};

int hkgpIndexedMesh::getReachableRing(hkgpIdxEdge edge, hkArray<hkgpIdxTriangle*, hkContainerHeapAllocator>& ring) const
{
    int n = 0;
    const hkgpIdxEdge start(edge.m_triangle, edge.m_index); hkgpIdxEdge e; e = start;
    do
    {
        ++n;
        ring.pushBack(e.m_triangle);
        e = e.turnCw();
    } while (e.m_triangle && e != start);
    if (!e.m_triangle)
    {
        e = start.turnCcw();
        while (e.m_triangle)
        {
            ++n;
            ring.pushBack(e.m_triangle);
            e = e.turnCcw();
        }
    }
    return n;
}




}   // namespace f4m_141979890
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
