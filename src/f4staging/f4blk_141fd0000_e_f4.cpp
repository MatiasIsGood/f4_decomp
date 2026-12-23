// src/f4staging/f4blk_141fd0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fde220
namespace f4m_141fde220 {
class hkcdPlanarEntityDebugger;
class hkcdPlanarEntity : public hkReferencedObject
{
    hkRefPtr<hkcdPlanarEntityDebugger> uiUnknown10; // meaning unknown
};
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    struct Vertex
    {
        hkIntVector uiUnknown00; // meaning unknown
        hkIntVector uiUnknown10; // meaning unknown
    };
    void weldIdenticalVertices();
    void remapVertices(const hkArray<int>& remapTable);
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex> m_vertices;
};
namespace hkAlgorithm
{
    template<class T, class Comparator>
    void quickSortRecursive(T*, int, int, Comparator);
}
extern unsigned FUN_141fe20f0(const hkcdVertexGeometry::Vertex&, const hkcdVertexGeometry::Vertex&);
extern const __m128 DAT_142eabcb0;

// src: PC_PDB_2019 0x141fde220
void hkcdVertexGeometry::weldIdenticalVertices()
{
    const int count = m_vertices.getSize();
    if (count > 1)
        hkAlgorithm::quickSortRecursive(m_vertices.begin(), 0, count - 1, FUN_141fe20f0);

    hkArray<int> remapTable;
    remapTable.setSize(count);
    if (count)
    {
        int last = 0;
        remapTable[m_vertices[0].uiUnknown00.getComponent<3>()] = 0;
        const __m128 mask = DAT_142eabcb0;
        for (int i = 1; i < count; ++i)
        {
            const hkVector4fComparison equal = m_vertices[last].uiUnknown00.compareEqualS32(m_vertices[i].uiUnknown00);
            if (_mm_movemask_ps(_mm_andnot_ps(equal.m_mask, mask)))
                m_vertices[++last] = m_vertices[i];
            remapTable[m_vertices[i].uiUnknown00.getComponent<3>()] = last;
        }
        m_vertices.setSize(last + 1);
    }
    remapVertices(remapTable);
    for (int i = m_vertices.getSize() - 1; i >= 0; --i)
        m_vertices[i].uiUnknown00.setComponent<3>(i);
}
}   // namespace f4m_141fde220
