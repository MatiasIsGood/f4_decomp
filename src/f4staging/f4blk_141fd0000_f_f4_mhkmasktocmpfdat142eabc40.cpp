// src/f4staging/f4blk_141fd0000_f_f4_mhkmasktocmpfdat142eabc40.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142eabc40
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int32_t DAT_142eabc40[16 * 4];

// @f4 0x141fdfca0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141fdfca0 {
   // hkVector4fComparison_maskToComparison (16-byte aligned table)
#define HK_MASKTOCMP_F DAT_142eabc40

namespace hkAlgorithm
{
    template <typename T, typename L>
    void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int n, L cmpLess)
    {
        if (n > 1)
            quickSortRecursive(pArr, 0, n - 1, cmpLess);
    }
}

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;   // 10
};

class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    struct Vertex
    {
        hkIntVector m_data;
    };

    struct Line
    {
        int getId() const { return m_data.getComponent<3>(); }
        void setId(int id) { m_data.setComponent<3>(id); }
        static hkBool32 __cdecl FUN_141fe2130(const Line& a, const Line& b);   // Line::less

        hkIntVector m_data;
    };

    struct Edge
    {
        hkIntVector m_data;
    };

    void weldIdenticalLines();
    void remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable);

    void* m_planes;                                          // 18
    hkArray<Vertex, hkContainerHeapAllocator> m_vertices;    // 20
    hkArray<Line, hkContainerHeapAllocator> m_lines;         // 30
    hkArray<Edge, hkContainerHeapAllocator> m_edges;         // 40
};

// src: PC_PDB_2019 0x141fdfca0
void hkcdVertexGeometry::weldIdenticalLines()
{
    const int numLines = m_lines.getSize();
    hkAlgorithm::quickSort(m_lines.begin(), numLines, Line::FUN_141fe2130);

    hkArray<int, hkContainerHeapAllocator> remapTable;
    remapTable.setSize(numLines);
    if (numLines)
    {
        int prevLineIdx = 0;
        remapTable[m_lines[0].getId()] = 0;
        hkVector4fComparison mask;
        mask.set<hkVector4ComparisonMask::MASK_XY>();
        for (int crtLineIdx = 1; crtLineIdx < numLines; crtLineIdx++)
        {
            hkVector4fComparison cmp = m_lines[prevLineIdx].m_data.compareEqualS32(m_lines[crtLineIdx].m_data);
            cmp.setAndNot(mask, cmp);
            if (cmp.anyIsSet())
            {
                prevLineIdx++;
                m_lines[prevLineIdx] = m_lines[crtLineIdx];
            }
            remapTable[m_lines[crtLineIdx].getId()] = prevLineIdx;
        }
        m_lines.setSize(prevLineIdx + 1);
    }

    remapLines(remapTable);

    for (int k = m_lines.getSize() - 1; k >= 0; k--)
        m_lines[k].setId(k);
}
}   // namespace f4m_141fdfca0
#pragma pop_macro("HK_MASKTOCMP_F")
