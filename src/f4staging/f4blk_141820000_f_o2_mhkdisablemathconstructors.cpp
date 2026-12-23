// src/f4staging/f4blk_141820000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14182f9b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182f9b0 {
// src: rebuilt from the listing and PDB layouts (hkGeometryUtils.cpp is not in the SDK)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometry;
class hkGeometryUtils;
class hkGeometryUtils
{
public:
    struct GridInput;
    struct GridInput
    {
        int m_numVertsX;   // 0x0
        int m_numVertsY;   // 0x4
        hkVector4f m_origin;   // 0x10
        hkVector4f m_stepX;   // 0x20
        hkVector4f m_stepY;   // 0x30
    };
    static void createGrid(hkGeometryUtils::GridInput const & input, hkGeometry * out, int defaultMaterial);   // the target
};
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};


void hkGeometryUtils::createGrid(const hkGeometryUtils::GridInput& input, hkGeometry* out, int defaultMaterial)
{
    hkVector4f posX = input.m_origin;
    const int baseVertex = out->m_vertices.getSize();
    out->m_vertices.reserve(baseVertex + input.m_numVertsX * input.m_numVertsY);
    out->m_triangles.reserve(out->m_triangles.getSize() + 2 * (input.m_numVertsY - 1) * (input.m_numVertsX - 1));

    for (int x = 0; x < input.m_numVertsX; x++)
    {
        hkVector4f pos = posX;
        for (int y = 0; y < input.m_numVertsY; y++)
        {
            *out->m_vertices.expandByUnchecked(1) = pos;
            if (x > 0 && y > 0)
            {
                const int numY = input.m_numVertsY;
                const int idx = baseVertex + x * numY + y;
                hkGeometry::Triangle* t0 = out->m_triangles.expandByUnchecked(1);
                t0->m_material = defaultMaterial; t0->m_a = idx; t0->m_b = idx - 1;
                const int prev = idx - numY;
                t0->m_c = prev - 1;
                hkGeometry::Triangle* t1 = out->m_triangles.expandByUnchecked(1);
                t1->m_a = prev - 1; t1->m_b = prev; t1->m_c = idx; t1->m_material = defaultMaterial;
            }
            pos.add(input.m_stepY);
        }
        posX.add(input.m_stepX);
    }
}
}   // namespace f4m_14182f9b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
