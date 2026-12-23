// src/f4staging/f4blk_1416a0000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a1380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416a1380 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace
{
class MinBoundingSphereFinder
{
public:
    void FindRecurse(hkVector4f* vertices, int numVertices, int supportSize);

    // src: PC_PDB_2019
    struct SimplexBoundingSphere
    {
        hkVector4f m_center;
        hkVector4f m_origin;
        hkSimdFloat32 m_radiusSquared;
        hkVector4f m_supportVertices[4];
        hkVector4f m_supportEdges[4];
    };

private:
    // src: Reasoned from the sphere stack and active support size.
    hkVector4f* m_vertices;
    int m_numVertices;
    int m_supportSize;
    SimplexBoundingSphere m_spheres[5];
};
}

void FUN_1416a24f0(MinBoundingSphereFinder::SimplexBoundingSphere* destination,
                   const MinBoundingSphereFinder::SimplexBoundingSphere* source);
void FUN_1416a14c0(MinBoundingSphereFinder::SimplexBoundingSphere* sphere, const hkVector4f& vertex);

namespace
{
// src: PC_PDB_2019 0x1416a1380
void MinBoundingSphereFinder::FindRecurse(hkVector4f* vertices, int numVertices, int supportSize)
{
    if (supportSize > 0)
    {
        SimplexBoundingSphere& sphere = m_spheres[supportSize];
        FUN_1416a24f0(&sphere, &m_spheres[supportSize - 1]);
        FUN_1416a14c0(&sphere, vertices[-1]);
    }

    m_supportSize = supportSize;
    if (supportSize >= 4)
        return;

    for (int index = 0; index < numVertices; ++index)
    {
        const SimplexBoundingSphere& sphere = m_spheres[m_supportSize];
        hkVector4f offset;
        offset.setSub(vertices[index], sphere.m_center);
        if (offset.lengthSquared<3>().isGreaterEqual(sphere.m_radiusSquared))
        {
            const hkVector4f vertex = vertices[index];
            for (int previous = index; previous > 0; --previous)
                vertices[previous] = vertices[previous - 1];

            vertices[0] = vertex;
            FindRecurse(vertices + 1, index, supportSize + 1);
        }
    }
}
}
}   // namespace f4m_1416a1380
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
