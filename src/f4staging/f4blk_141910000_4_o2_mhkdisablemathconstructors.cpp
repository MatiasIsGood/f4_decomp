// src/f4staging/f4blk_141910000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x141914f40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141914f40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141914f40
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 0x141914f40
struct hknpManifoldCollisionCache
{
    std::aligned_storage<80, 16>::type m_manifoldData; // src: opaque base layout
};

// src: PC_PDB_2019 0x141914f40
struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache
{
    hkPackedUnitVector<3> m_normal;
    unsigned short m_faceIndices;
    unsigned char m_bestQuad[4];
    unsigned char m_angularTim;
    unsigned char m_angularTimPadding;
    unsigned char m_startPointIndex;
    unsigned short m_contactCacheLinearTim;
};

// src: PC_PDB_2019 0x141914f40
int findBestQuad(unsigned char* __restrict selectedVertices, int numSelectedVertices,
    int* __restrict selectedMaskInOut, int closestPoint, const hkSimdFloat32& collisionAccuracy,
    const hkcdVertex* __restrict vertices, int numVertices, const hkSimdFloat32* __restrict distances,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, const hkVector4f& planeA,
    const hkTransformf& transformA)
{
    const int startPointIndex = selectedVertices[closestPoint];
    const int prevStartPointIndex = manifoldCache->m_startPointIndex;
    int prevSelectedMask;
    memcpy(&prevSelectedMask, manifoldCache->m_bestQuad, sizeof(prevSelectedMask));
    if (prevStartPointIndex != 0xff && (*selectedMaskInOut & prevSelectedMask) == prevSelectedMask)
    {
        hkSimdFloat32 distance;
        distance.setAdd(distances[startPointIndex], collisionAccuracy);
        if (distances[prevStartPointIndex].isLess(distance))
        {
            *selectedMaskInOut = prevSelectedMask;
            int indexMask = 1;
            int index = 0;
            for (int i = 0; i < 4; ++index, indexMask <<= 1)
            {
                if (prevSelectedMask & indexMask)
                {
                    selectedVertices[i++] = static_cast<unsigned char>(index);
                }
            }
            return prevStartPointIndex;
        }
    }

    hkMath::swap(selectedVertices[0], selectedVertices[closestPoint]);
    const hkVector4f p0 = vertices[startPointIndex];
    int furthestPoint = -1;
    hkSimdFloat32 maxDist = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 1; i < numSelectedVertices; ++i)
    {
        hkVector4f diff;
        diff.setSub(vertices[selectedVertices[i]], p0);
        const hkSimdFloat32 distance = diff.lengthSquared<3>();
        if (distance.isGreater(maxDist))
        {
            maxDist = distance;
            furthestPoint = i;
        }
    }

    // Q14: Initialize the extrema before swapping in the farthest vertex.
    int minIndex = -1;
    int maxIndex = -1;
    hkMath::swap(selectedVertices[1], selectedVertices[furthestPoint]);
    const hkSimdFloat32 minDistance = distances[startPointIndex];
    // Q14: Read the tangent vertex index into a separate byte temporary.
    unsigned char tangentPoint;
    memcpy(&tangentPoint, selectedVertices + 1, sizeof(tangentPoint));
    hkVector4f diff;
    diff.setSub(vertices[tangentPoint], p0);
    hkVector4f tangent;
    tangent.setCross(diff, planeA);

    hkSimdFloat32 minValue = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 maxValue = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 2; i < numSelectedVertices; ++i)
    {
        const int index = selectedVertices[i];
        hkVector4f p0pi;
        p0pi.setSub(vertices[index], p0);
        const hkSimdFloat32 tangentDot = p0pi.dot<3>(tangent);
        const hkSimdFloat32 value = tangentDot / (distances[index] - minDistance + collisionAccuracy);
        if (value.isLess(minValue))
        {
            minValue = value;
            minIndex = index;
        }
        if (value.isGreater(maxValue))
        {
            maxValue = value;
            maxIndex = index;
        }
    }

    selectedVertices[2] = static_cast<unsigned char>(minIndex);
    selectedVertices[3] = static_cast<unsigned char>(maxIndex);
    *selectedMaskInOut = (1 << selectedVertices[0]) | (1 << selectedVertices[3]) |
        (1 << selectedVertices[2]) | (1 << selectedVertices[1]);
    return startPointIndex;
}
}   // namespace f4m_141914f40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
