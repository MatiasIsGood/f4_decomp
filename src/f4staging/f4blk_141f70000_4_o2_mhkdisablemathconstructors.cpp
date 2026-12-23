// src/f4staging/f4blk_141f70000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f74f50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f74f50 {
// src: rebuilt from the listing and PDB layouts
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkpLinearParametricCurve;
class hkpParametricCurve;
// havok/source/physics/constraint/data/pointtopath/hkpparametriccurve.h:16  (size 0x10)
class hkpParametricCurve : public hkReferencedObject
{
public:
};
// Havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h:17  (size 0x50)
class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    void addPoint(hkVector4f const & p);   // the target
    float m_smoothingFactor;   // 0x10
    hkBool m_closedLoop;   // 0x14
    hkVector4f m_dirNotParallelToTangentAlongWholePath;   // 0x20
    hkArray<hkVector4f,hkContainerHeapAllocator> m_points;   // 0x30
    hkArray<float,hkContainerHeapAllocator> m_distance;   // 0x40
};


void hkpLinearParametricCurve::addPoint(const hkVector4f& p)
{
    m_points.pushBack(p);
    if (m_points.getSize() == 1)
    {
        m_distance.pushBack(0.0f);
    }
    else
    {
        hkVector4f diff = p; diff.sub(m_points[m_points.getSize() - 2]);
        hkReal len = diff.length<3>().getReal();
        m_distance.pushBack(len + m_distance[m_distance.getSize() - 1]);
    }
}
}   // namespace f4m_141f74f50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
