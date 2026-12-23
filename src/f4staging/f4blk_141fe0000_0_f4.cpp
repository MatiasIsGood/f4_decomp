// src/f4staging/f4blk_141fe0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fe0fb0
namespace f4m_141fe0fb0 {
extern const hkVector4fComparison DAT_142eabcb0;
class hkcdPlanarEntity : public hkReferencedObject {
public:
    class Debugger;
    Debugger* m_debugger;
};
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    struct Vertex;
    struct Line;
    struct Edge {
        hkIntVector m_data;
        int getId() const { return m_data.getComponent<3>(); }
        bool hasSameConnectivity(const Edge& other,const hkVector4fComparison& xyzMask) const {
            hkVector4fComparison different;
            different.setAndNot(xyzMask,m_data.compareEqualS32(other.m_data));
            return !different.anyIsSet();
        }
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
    hkArray<Line, hkContainerHeapAllocator> m_lines;
    hkArray<Edge, hkContainerHeapAllocator> m_edges;
    void weldIdenticalEdges();
    void remapEdges(const hkArray<int, hkContainerHeapAllocator>& remapTable);
};
extern unsigned int FUN_141fe2170(const hkcdVertexGeometry::Edge&,const hkcdVertexGeometry::Edge&);
namespace hkAlgorithm {
    template<class T, class Predicate> void quickSortRecursive(T* data,int first,int last,Predicate predicate);
}
// src: PC_PDB_2019 0x141fe0fb0
void hkcdVertexGeometry::weldIdenticalEdges() {
    const int numEdges=m_edges.getSize();
    if (numEdges>1)
        hkAlgorithm::quickSortRecursive(m_edges.begin(),0,numEdges-1,FUN_141fe2170);
    hkArray<int, hkContainerHeapAllocator> remapTable;
    remapTable.setSize(numEdges);
    if (numEdges) {
        int lastUnique=0;
        remapTable[m_edges[0].getId()]=0;
        const hkVector4fComparison xyzMask=DAT_142eabcb0;
        for (int edgeIndex=1;edgeIndex<numEdges;++edgeIndex) {
            if (!m_edges[lastUnique].hasSameConnectivity(m_edges[edgeIndex],xyzMask))
                m_edges[++lastUnique]=m_edges[edgeIndex];
            remapTable[m_edges[edgeIndex].getId()]=lastUnique;
        }
        m_edges.setSize(lastUnique+1);
    }
    remapEdges(remapTable);
    for (int edgeIndex=m_edges.getSize()-1;edgeIndex>=0;--edgeIndex)
        m_edges[edgeIndex].m_data.setComponent<3>(edgeIndex);
}

}   // namespace f4m_141fe0fb0
