// src/f4staging/f4blk_141770000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141777900
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141777900 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019, constructor and member function symbols
class hknpSpaceSplitter : public hkBaseObject
{
public:
    enum SpaceSplitterType
    {
        SST_DYNAMIC = 1
    };

    hknpSpaceSplitter(SpaceSplitterType type);
    virtual ~hknpSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

    void setNumCells(int numCells) throw(); // Q14: Cell setup does not throw.
    void initSortedLinks(int numCells) throw(); // Q14: Link setup does not throw.

private:
    struct Link;

    // src: reasoned names for the splitter type, cell and link counts, and sorted links
    SpaceSplitterType m_type;
    int m_numCells;
    int m_numLinks;
    hkArray<Link> m_sortedLinks;
};

// src: PC_PDB_2019, class and member layout
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    hknpDynamicSpaceSplitter(int numCells);
    virtual ~hknpDynamicSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

private:
    int m_totalPopulation;
    int m_populationCount[16];
    hkVector4f m_clusterCenters[16];
};

// src: PC_PDB_2019 0x141777900
hknpDynamicSpaceSplitter::hknpDynamicSpaceSplitter(int numCells)
    : hknpSpaceSplitter(SST_DYNAMIC)
{
    m_totalPopulation = 0;
    for (int cell = 0; cell < numCells; ++cell)
    {
        m_clusterCenters[cell].set(static_cast<hkFloat32>(cell % 4) * 10.0f,
                                   static_cast<hkFloat32>(cell / 4) * 10.0f,
                                   static_cast<hkFloat32>(cell / 4) * 5.0f);
        m_populationCount[cell] = 0;
    }
    setNumCells(numCells);
    initSortedLinks(numCells);
}
}   // namespace f4m_141777900
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
