// src/f4staging/f4blk_141fb0000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fbd8b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NDEBUG")
namespace f4m_141fbd8b0 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS

inline hkVector4fComparison stretchedLinks(
    const hkVector4f* particlePositions, const unsigned short* indexAs, const unsigned short* indexBs,
    const float* restLengths, const hkSimdFloat32& stretchFactorSquared)
{
    hkVector4f delta0;
    delta0.setSub(particlePositions[indexBs[0]], particlePositions[indexAs[0]]);
    hkVector4f delta1;
    delta1.setSub(particlePositions[indexBs[1]], particlePositions[indexAs[1]]);
    hkVector4f delta2;
    delta2.setSub(particlePositions[indexBs[2]], particlePositions[indexAs[2]]);
    hkVector4f delta3;
    delta3.setSub(particlePositions[indexBs[3]], particlePositions[indexAs[3]]);
    hkVector4f distanceSquared;
    hkVector4fUtil::dot3_4vs4(delta0, delta0, delta1, delta1, delta2, delta2, delta3, delta3, distanceSquared);
    hkVector4f threshold;
    threshold.load<4, HK_IO_NATIVE_ALIGNED>(restLengths);
    threshold.mul(threshold);
    threshold.mul(stretchFactorSquared);
    return threshold.less(distanceSquared);
}

inline void releaseStretchedLinks(hkVector4f* contactPlanes, const unsigned short* indexAs, const unsigned short* indexBs, const hkVector4fComparison& release)
{
    const int bits = release.getMask();
    if (bits != 0) {
        if (bits & 1) {
            contactPlanes[indexAs[0]].setZero();
            contactPlanes[indexBs[0]].setZero();
        }
        if (bits & 2) {
            contactPlanes[indexAs[1]].setZero();
            contactPlanes[indexBs[1]].setZero();
        }
        if (bits & 4) {
            contactPlanes[indexAs[2]].setZero();
            contactPlanes[indexBs[2]].setZero();
        }
        if (bits & 8) {
            contactPlanes[indexAs[3]].setZero();
            contactPlanes[indexBs[3]].setZero();
        }
    }
}

// src: PC_PDB_2019 0x141fbd8b0
void releaseStuckLinkParticlesBatch(
    const hkVector4f* __restrict particlePositions, hkVector4f* __restrict contactPlanes,
    const unsigned short* __restrict indexAs, const unsigned short* __restrict indexBs,
    const float* __restrict restLengths, const hkSimdFloat32& stretchFactorSquared)
{
    hkVector4fComparison release0 = stretchedLinks(particlePositions, indexAs, indexBs, restLengths, stretchFactorSquared);
    hkVector4fComparison release1 = stretchedLinks(particlePositions, indexAs + 4, indexBs + 4, restLengths + 4, stretchFactorSquared);
    hkVector4fComparison release2 = stretchedLinks(particlePositions, indexAs + 8, indexBs + 8, restLengths + 8, stretchFactorSquared);
    hkVector4fComparison release3 = stretchedLinks(particlePositions, indexAs + 12, indexBs + 12, restLengths + 12, stretchFactorSquared);
    hkVector4fComparison firstHalf, secondHalf, any;
    firstHalf.setOr(release1, release0);
    secondHalf.setOr(release3, release2);
    any.setOr(secondHalf, firstHalf);
    if (!any.anyIsSet())
        return;
    releaseStretchedLinks(contactPlanes, indexAs, indexBs, release0);
    releaseStretchedLinks(contactPlanes, indexAs + 4, indexBs + 4, release1);
    releaseStretchedLinks(contactPlanes, indexAs + 8, indexBs + 8, release2);
    releaseStretchedLinks(contactPlanes, indexAs + 12, indexBs + 12, release3);
}
}   // namespace f4m_141fbd8b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NDEBUG")
