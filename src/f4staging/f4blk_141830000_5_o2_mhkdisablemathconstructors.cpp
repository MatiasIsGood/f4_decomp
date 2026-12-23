// src/f4staging/f4blk_141830000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418352c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418352c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkRadixSort
{
public:
    struct SortData32;
};
class hk1AxisSweep
{
public:
    // src: reasoned (Havok hk1AxisSweep: sweep key at +0xC after the min bounds; copy is two inline quads)
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[3];
        hkUint32 m_key;
        hkUint32 m_max[3];
        hkUint32 m_padding;
        void set(const hkAabb& aabb, int key);
        void operator=(const AabbInt& other) { hkString::memCpy16NonEmpty(this, &other, 2); }
    };
    static void sortAabbs(AabbInt* aabbs, int count, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<AabbInt>& tempAabbs);
};
namespace
{
// src: PC_PDB_2019 0x1418352c0
void hkWeldVertices(const hkArray<hkVector4f>& vertsIn, hkArray<hkVector4f>& uniqueVerts,
    hkArray<int>& remap, hkArrayBase<hk1AxisSweep::AabbInt>& vertAabbs,
    hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& tempAabbs, float tol)
{
    const int count = vertsIn.getSize();
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(tol);
    remap.setSize(count);
    hkVector4f halfTolerance;
    halfTolerance.setAll(tolerance);
    halfTolerance.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    vertAabbs.setSizeUnchecked(count + 4);
    for (int i = 0; i < count; ++i)
    {
        hkAabb aabb;
        aabb.m_min.setSub(vertsIn[i], halfTolerance);
        aabb.m_max.setAdd(vertsIn[i], halfTolerance);
        vertAabbs[i].set(aabb, i);
    }
    hk1AxisSweep::AabbInt terminator;
    // Only the leading bound is inspected on an end marker.
    terminator.m_min[0] = ~0u;
    hk1AxisSweep::AabbInt* end = vertAabbs.begin() + count;
    end[0] = terminator;
    end[1] = terminator;
    end[2] = terminator;
    end[3] = terminator;
    hk1AxisSweep::sortAabbs(vertAabbs.begin(), count, sortData, tempAabbs);
    const hkSimdFloat32 toleranceSquared = tolerance * tolerance;
    for (int i = 0; i < count; ++i)
    {
        const hkUint32 root = vertAabbs[i].m_key;
        if (root != hkUint32(-1))
        {
            const hkVector4f& vertex = vertsIn[root];
            remap[root] = uniqueVerts.getSize();
            uniqueVerts.pushBack(vertex);
            for (int j = i + 1; j < count; ++j)
            {
                if (vertAabbs[j].m_min[0] > vertAabbs[i].m_max[0])
                    break;
                const hkUint32 other = vertAabbs[j].m_key;
                if (other != hkUint32(-1))
                {
                    hkVector4f delta;
                    delta.setSub(vertex, vertsIn[other]);
                    if (delta.lengthSquared<3>().isLessEqual(toleranceSquared))
                    {
                        remap[other] = remap[root];
                        vertAabbs[j].m_key = hkUint32(-1);
                    }
                }
            }
        }
    }
}
}
}   // namespace f4m_1418352c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
