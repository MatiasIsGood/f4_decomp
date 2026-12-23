// src/f4staging/f4blk_141770000_7_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141777730
namespace f4m_141777730 {
class hknpSpaceSplitter : public hkBaseObject {
public:
    enum SpaceSplitterType { TYPE_GRID=2 };
    hknpSpaceSplitter(SpaceSplitterType);
    void setNumCells(int);
    void initSortedLinks(int);
    struct Link {unsigned char m_cellA,m_cellB;};
    hkArray<Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
    hkPadSpu<unsigned int> m_type;
    hkPadSpu<int> m_numGridCells,m_numLinks;
};
extern const hkVector4f DAT_142dc5410,DAT_142c68f30;
extern const float DAT_142c4b1a0;
class hknpGridSpaceSplitter : public hknpSpaceSplitter {
public:
    hknpGridSpaceSplitter(float cellSize,int numCells);
    virtual void onShiftWorld(const hkVector4f& origin);
    hkVector4f m_origin;
    hkSimdFloat32 m_shiftAxis0,m_shiftAxis1;
    hkVector4f m_axis0,m_axis1;
    int m_numSplits,m_splitMask;
};
// src: PC_PDB_2019 0x141777730
hknpGridSpaceSplitter::hknpGridSpaceSplitter(float cellSize,int numCells):hknpSpaceSplitter(TYPE_GRID) {
    hkSimdFloat32 cell,reciprocal;
    cell.setFromFloat(cellSize);
    reciprocal.setReciprocal<HK_ACC_23_BIT,HK_DIV_IGNORE>(cell);
    reciprocal.mul(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    hkVector4f axis0,axis1;
    axis0.setMul(reciprocal,DAT_142c68f30);
    axis1.setMul(reciprocal,DAT_142dc5410);
    m_axis1=axis1;
    m_axis0=axis0;
    m_numSplits=static_cast<int>(hkMath::sqrt(static_cast<float>(numCells))+DAT_142c4b1a0);
    m_splitMask=m_numSplits-1;
    setNumCells(numCells);
    initSortedLinks(numCells);
    m_origin=hkVector4f::getConstant<HK_QUADREAL_0>();
    onShiftWorld(hkVector4f::getConstant<HK_QUADREAL_0>());
}





}   // namespace f4m_141777730
