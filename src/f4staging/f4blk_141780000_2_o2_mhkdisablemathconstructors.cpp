// src/f4staging/f4blk_141780000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141782130
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141782130 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// src: PC_PDB_2019 0x141782130
// src: Havok 2013.2 (Source/Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.inl, modified loop version)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdManifold4;
struct hkcdWeldingUtil;
// Havok/geometry/internal/algorithms/welding/hkcdweldingutil.h:21  (size 0x1)
struct hkcdWeldingUtil
{
    static void _applyModifiedNormal(hkVector4f const & newNormal, hkSimdFloat32 const & radiusA, hkcdManifold4 * __restrict manifoldBInOut);   // the target
};
// havok/source/geometry/internal/types/hkcdmanifold4.h:19  (size 0x80)
struct hkcdManifold4
{
    int m_numPoints;   // 0x0
    float m_minimumDistance;   // 0x4
    hkVector4f m_normal;   // 0x10
    hkVector4f m_weldNormal;   // 0x20
    float m_distances[4];   // 0x30
    hkVector4f m_positions[4];   // 0x40
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdWeldingUtil hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdManifold4 hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 128 ? 1 : -1];
typedef char hkl_off1_m_numPoints[offsetof(hkl_t1, m_numPoints) == 0 ? 1 : -1];
typedef char hkl_off1_m_minimumDistance[offsetof(hkl_t1, m_minimumDistance) == 4 ? 1 : -1];
typedef char hkl_off1_m_normal[offsetof(hkl_t1, m_normal) == 16 ? 1 : -1];
typedef char hkl_off1_m_weldNormal[offsetof(hkl_t1, m_weldNormal) == 32 ? 1 : -1];
typedef char hkl_off1_m_distances[offsetof(hkl_t1, m_distances) == 48 ? 1 : -1];
typedef char hkl_off1_m_positions[offsetof(hkl_t1, m_positions) == 64 ? 1 : -1];

// src: Havok 2013.2 + PC_PDB_2019 0x141782130
void hkcdWeldingUtil::_applyModifiedNormal(hkVector4f const & newNormal, hkSimdFloat32 const & radiusA, hkcdManifold4 * __restrict manifoldBInOut)
{
    hkVector4f planeB = manifoldBInOut->m_normal;
    hkSimdFloat32 product = manifoldBInOut->m_normal.dot<3>(newNormal);
    hkVector4f projDirection; projDirection.setAddMul(planeB, newNormal, -product);
    product.setAbs(product);

    hkVector4f minDist; minDist.setConstant<HK_QUADREAL_MAX>();
    const int numPoints = manifoldBInOut->m_numPoints;
    if (numPoints > 0)
    {
        hkVector4f* __restrict pOnBs = manifoldBInOut->m_positions;
        hkVector4f* __restrict dists = (hkVector4f*)manifoldBInOut->m_distances;
        for (int i = 0; numPoints > i; i += 4, ++dists)
        {
            hkVector4f d = *dists;
            hkVector4f radiusCorrectedDistance; radiusCorrectedDistance.setAdd(d, radiusA);

            pOnBs[0].setAddMul(pOnBs[0], projDirection, radiusCorrectedDistance.getComponent<0>());
            pOnBs[1].setAddMul(pOnBs[1], projDirection, radiusCorrectedDistance.getComponent<1>());
            pOnBs[2].setAddMul(pOnBs[2], projDirection, radiusCorrectedDistance.getComponent<2>());
            pOnBs[3].setAddMul(pOnBs[3], projDirection, radiusCorrectedDistance.getComponent<3>());

            radiusCorrectedDistance.mul(product);
            hkVector4f newDistances; newDistances.setSub(radiusCorrectedDistance, radiusA);
            minDist.setMin(minDist, newDistances);
            *dists = newDistances;
        }
    }

    minDist.horizontalMin<4>().store<1>(&manifoldBInOut->m_minimumDistance);
    manifoldBInOut->m_normal = newNormal;
}
}   // namespace f4m_141782130
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
