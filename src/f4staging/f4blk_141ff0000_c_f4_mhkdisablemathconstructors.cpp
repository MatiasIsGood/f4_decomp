// src/f4staging/f4blk_141ff0000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ffcd70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ffcd70 {
// src: PC_PDB_2019 0x141ffcd70
// src: Havok 2014.1 SDK Geometry/Collide/DataStructures/Planar/Utils/hkcdPlanarGeometryWeldUtil.h:17-33 (class), Memory/hkcdPlanarGeometryPlanesCollection.h:41-49 (NUM_BOUNDS)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkcdPlanarGeometryWeldUtil
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    static void weldPlanes(const hkArray<Plane,hkContainerHeapAllocator>& planesIn, hkArray<Plane,hkContainerHeapAllocator>& weldedPlanesOut, hkArray<int,hkContainerHeapAllocator>& remapTableOut);
};

extern const hkQuadFloat32 DAT_142eac2c0;

namespace hkcdPlaneWeldUtilImpl
{
    void approximateNormal(const hkcdPlanarGeometryPrimitives::Plane& plane, hkIntVector& planeNormalOut);
    int FUN_141ffe300(const hkIntVector& ivA, const hkIntVector& ivB);
}

namespace hkAlgorithm
{
    template <typename T, typename L> void explicitStackQuickSort(T* pArr, int iSize, L cmpLess);
}

void hkcdPlanarGeometryWeldUtil::weldPlanes(const hkArray<Plane,hkContainerHeapAllocator>& planesIn, hkArray<Plane,hkContainerHeapAllocator>& weldedPlanesOut, hkArray<int,hkContainerHeapAllocator>& remapTableOut)
{
    typedef hkcdPlanarGeometryPredicates::Coplanarity Coplanarity;

    const int numAllPlanes = planesIn.getSize();
    const int numBounds = 6;

    remapTableOut.setSize(numAllPlanes, -1);
    weldedPlanesOut.setSize(numBounds);
    for (int k = numBounds - 1; k >= 0; k--)
    {
        weldedPlanesOut[k] = planesIn[k];
        remapTableOut[k] = k;
    }

    hkArray<hkIntVector> normals;
    normals.setSize(numAllPlanes + 1);
    for (int k = numAllPlanes - 1; k >= numBounds; k--)
    {
        hkIntVector v;
        hkcdPlaneWeldUtilImpl::approximateNormal(planesIn[k], v);
        hkIntVector t = v;
        t.setComponent<3>(k);
        normals[k] = t;
        v = t;
    }

    hkAlgorithm::explicitStackQuickSort(&normals[numBounds], numAllPlanes - numBounds, hkcdPlaneWeldUtilImpl::FUN_141ffe300);
    normals[numAllPlanes].setAll(-1);

    {
        hkIntVector prevNrmGroup;
        prevNrmGroup.setAll(-1);
        hkVector4Comparison mXYZ;
        mXYZ.m_mask = DAT_142eac2c0;
        int prevGroupStartIdx = numBounds;

        for (int k = numBounds; k <= numAllPlanes; k++)
        {
            const hkIntVector crtPlane = normals[k];
            hkVector4Comparison cmp = prevNrmGroup.compareEqualS32(crtPlane);
            cmp.setAndNot(mXYZ, cmp);

            if (cmp.anyIsSet())
            {
                if (k - prevGroupStartIdx)
                {
                    const int startNewPlaneIdx = weldedPlanesOut.getSize();

                    for (int i = prevGroupStartIdx; i < k; i++)
                    {
                        const int oldPlaneIdx = normals[i].getComponent<3>();
                        const Plane& pOld = planesIn[oldPlaneIdx];

                        int j = weldedPlanesOut.getSize() - 1;
                        for (; j >= startNewPlaneIdx; j--)
                        {
                            const Plane& pNew = weldedPlanesOut[j];
                            const Coplanarity coplanarRes = hkcdPlanarGeometryPredicates::coplanar(pOld, pNew);

                            if (coplanarRes != hkcdPlanarGeometryPredicates::NOT_COPLANAR)
                            {
                                const int newJ = (coplanarRes == hkcdPlanarGeometryPredicates::COINCIDENT) ? j : (hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG | j);
                                remapTableOut[oldPlaneIdx] = newJ;
                                break;
                            }
                        }

                        if (j < startNewPlaneIdx)
                        {
                            remapTableOut[oldPlaneIdx] = weldedPlanesOut.getSize();
                            weldedPlanesOut.pushBack(pOld);
                        }
                    }
                }

                prevGroupStartIdx = k;
                prevNrmGroup = crtPlane;
            }
        }
    }
}




}   // namespace f4m_141ffcd70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
