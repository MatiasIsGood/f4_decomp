// src/f4staging/f4blk_141830000_0_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418306b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418306b0 {
// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:495 + PC_PDB_2019 0x1418306b0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometry;
class hkGeometryUtils;

// src: Havok 2013.2 Common/Internal/Collide/Sweep/hk1AxisSweep.h + PC_PDB_2019
class hk1AxisSweep
{
public:
    struct AabbInt;
};

// src: Havok 2013.2 Common/Base/Algorithm/Sort/hkRadixSort.h + PC_PDB_2019
class hkRadixSort
{
public:
    struct SortData32;
};

// src: Havok 2013.2 Common/Base/Types/Geometry/hkGeometry.h:18 + PC_PDB_2019
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const; // HK_DECLARE_POD_TYPE()

        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };

    virtual ~hkGeometry();   // slot 0 (+0x0)
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> m_triangles;   // 0x20
};

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.h:18 + PC_PDB_2019
class hkGeometryUtils
{
public:
    static void _weldVertices(struct hkGeometry& meshGeometry, hkReal threshold, hkBool keepVertexOrder, hkArray<int>& vertexRemapOut, hkArray<int>& triangleRemapOut, hkArray<hkVector4>& uniqueVerts, hkArrayBase<hk1AxisSweep::AabbInt>& sweepAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& sortedAabbs);
};

// src: Havok 2013.2 hkGeometryUtils.cpp:257 (anonymous-namespace hkWeldVertices)
void FUN_1418352c0(const hkArray<hkVector4>& vertsIn, hkArray<hkVector4>& uniqueVerts, hkArray<int>& remap, hkArrayBase<hk1AxisSweep::AabbInt>& vertAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& tempAabbs, hkReal tol);
// src: Havok 2013.2 hkGeometryUtils.cpp:326 (anonymous-namespace hkTriangle_isDegenerate)
bool FUN_141835570(const hkGeometry::Triangle& a);

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:495-571
void hkGeometryUtils::_weldVertices(struct hkGeometry& meshGeometry, hkReal threshold, hkBool keepVertexOrder, hkArray<int>& vertexRemapOut, hkArray<int>& triangleRemapOut, hkArray<hkVector4>& uniqueVerts, hkArrayBase<hk1AxisSweep::AabbInt>& sweepAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& sortedAabbs)
{
    const int originalNumVertices = meshGeometry.m_vertices.getSize();
    const int originalNumTriangles = meshGeometry.m_triangles.getSize();

    // Delete any duplicate vertices, building the map from old to new indices
    {
        vertexRemapOut.setSize(originalNumVertices);
        FUN_1418352c0(meshGeometry.m_vertices, uniqueVerts, vertexRemapOut, sweepAabbs, sortData, sortedAabbs, threshold);

        if (keepVertexOrder)
        {
            hkArray<hkVector4> orderedVerts; orderedVerts.reserve(uniqueVerts.getSize());
            hkArray<int> extraMap;
            extraMap.setSize(uniqueVerts.getSize(), -1);

            for (int i = 0; i < vertexRemapOut.getSize(); ++i)
            {
                const int originalIndex = i;
                const int remapedIndex = vertexRemapOut[i];
                int newIndex = extraMap[remapedIndex];
                if (newIndex == -1) // new vert
                {
                    newIndex = orderedVerts.getSize();
                    extraMap[remapedIndex] = newIndex;
                    orderedVerts.pushBack(uniqueVerts[remapedIndex]);
                }
                vertexRemapOut[originalIndex] = newIndex;
            }

            meshGeometry.m_vertices = orderedVerts;
        }
        else
        {
            meshGeometry.m_vertices = uniqueVerts;
        }
    }

    // Remap each triangle's vertex indices
    {
        for (int i = 0; i < originalNumTriangles; ++i)
        {
            hkGeometry::Triangle& triangle = meshGeometry.m_triangles[i];
            triangle.m_a = vertexRemapOut[triangle.m_a];
            triangle.m_b = vertexRemapOut[triangle.m_b];
            triangle.m_c = vertexRemapOut[triangle.m_c];
        }
    }

    triangleRemapOut.setSize(originalNumTriangles);

    // Copy down nondegenerate triangles in place
    {
        hkArray<hkGeometry::Triangle>& triangles = meshGeometry.m_triangles;
        hkGeometry::Triangle* nonDegenerate = triangles.begin();
        for (int i = 0; i < originalNumTriangles; ++i)
        {
            hkGeometry::Triangle* begin = triangles.begin();
            const hkGeometry::Triangle& triangle = begin[i];

            int remappedIndex = -1; // -1 implies the triangle is degenerate

            if (!FUN_141835570(triangle))
            {
                // Copy if not degenerate
                remappedIndex = (int)(nonDegenerate - begin);
                *nonDegenerate++ = triangle;
            }

            triangleRemapOut[i] = remappedIndex;
        }
        triangles.setSize((int)(nonDegenerate - triangles.begin()));
    }
}
}   // namespace f4m_1418306b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
