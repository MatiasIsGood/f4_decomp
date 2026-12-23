// src/f4staging/f4blk_141ff0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ffd750
namespace f4m_141ffd750 {
struct hkKeyPair;

class hk1AxisSweep
{
public:
    struct AabbInt
    {
        hkIntVector uiUnknown00; // meaning unknown
        hkIntVector uiUnknown10; // meaning unknown

        void set(const hkAabb&, int);
    };

    static void sortAabbs(AabbInt*, int);
    static void collide(const AabbInt*, int, hkArray<hkKeyPair>&);
};

class hkcdPlanarGeometryWeldUtil
{
public:
    static void getPotentiallyCollidingPoints(hkArray<hkIntVector>& m_points,
        unsigned int tolerance, hkArray<hkKeyPair>& pairs);
};

// src: PC_PDB_2019 0x141ffd750
void hkcdPlanarGeometryWeldUtil::getPotentiallyCollidingPoints(
    hkArray<hkIntVector>& m_points, unsigned int tolerance, hkArray<hkKeyPair>& pairs)
{
    hkVector4 extent;
    extent.setAll(hkSimdReal::fromFloat(static_cast<float>(tolerance)));
    hkArray<hk1AxisSweep::AabbInt> boxes(m_points.getSize() + 4);
    int i = 0;
    const int count = m_points.getSize();
    for (; i < count; ++i)
    {
        hkVector4 point;
        m_points[i].convertU32ToF32(point);
        hkAabb tmpAabb;
        tmpAabb.m_min.setSub(point, extent);
        tmpAabb.m_max.setAdd(point, extent);
        boxes[i].set(tmpAabb, i);
    }
    boxes[i].uiUnknown00.m_quad.m128i_u32[0] = 0xffffffff;
    boxes[i + 1].uiUnknown00.m_quad.m128i_u32[0] = 0xffffffff;
    boxes[i + 2].uiUnknown00.m_quad.m128i_u32[0] = 0xffffffff;
    boxes[i + 3].uiUnknown00.m_quad.m128i_u32[0] = 0xffffffff;
    hk1AxisSweep::sortAabbs(boxes.begin(), boxes.getSize() - 4);
    hk1AxisSweep::collide(boxes.begin(), boxes.getSize() - 4, pairs);
}
}   // namespace f4m_141ffd750
