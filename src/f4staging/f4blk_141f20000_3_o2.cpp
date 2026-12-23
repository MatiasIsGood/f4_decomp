// src/f4staging/f4blk_141f20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f23cc0
namespace f4m_141f23cc0 {
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    void computeMaxNumUsedBits(int& normalBitsOut, int& offsetBitsOut) const;

private:
    enum { NUM_BOUNDARY_PLANES = 6 };
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
};

// src: PC_PDB_2019 0x141f23cc0
void hkcdPlanarGeometryPlanesCollection::computeMaxNumUsedBits(int& normalBitsOut, int& offsetBitsOut) const
{
    hkIntVector maxUsedBits;
    maxUsedBits.setZero();
    hkIntVector highestBitIndices;
    highestBitIndices.set(63, 63, 63, 127);

    for (hkLong planeIndex = m_planes.getSize() - 1; planeIndex >= NUM_BOUNDARY_PLANES; --planeIndex)
    {
        const hkcdPlanarGeometryPrimitives::Plane& plane = m_planes.begin()[planeIndex];
        hkInt64Vector4 normal;
        plane.getExactNormal(normal);
        hkInt64Vector4 absoluteNormal;
        absoluteNormal.setAbs(normal);

        hkSimdInt<128> offset;
        plane.getExactOffset(offset);
        hkSimdInt<128> absoluteOffset;
        absoluteOffset.setAbs(offset);

        hkIntVector usedBits;
        absoluteNormal.countLeadingZeros<3>(usedBits);
        usedBits.setComponent<3>(absoluteOffset.countLeadingZeros());
        usedBits.setSubS32(highestBitIndices, usedBits);
        maxUsedBits.setMaxS32(maxUsedBits, usedBits);
    }

    normalBitsOut = maxUsedBits.horizontalMaxS32<3>();
    offsetBitsOut = maxUsedBits.getComponent<3>();
}
}   // namespace f4m_141f23cc0
