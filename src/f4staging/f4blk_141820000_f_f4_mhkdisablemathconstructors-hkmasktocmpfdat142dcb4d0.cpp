// src/f4staging/f4blk_141820000_f_f4_mhkdisablemathconstructors-hkmasktocmpfdat142dcb4d0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dcb4d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14182fdb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14182fdb0 {
#define HK_MASKTOCMP_F DAT_142dcb4d0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14182fdb0 (symbol map: hkGeometryUtils::createBox, hkgpConvexHull ctor/dtor, BuildConfig ctor,
//      build(hkVector4f const*, int, BuildConfig const&) and generateGeometry(Inputs, hkGeometry&, int, bool))

struct hkGeometry;

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };

    struct BuildConfig
    {
        BuildConfig();

        hkUint8 m_data[0x10];
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkVector4f* points, int numPoints, const BuildConfig& config = BuildConfig());
    void generateGeometry(Inputs inputs, hkGeometry& geometryOut, int material = -1, bool triangulate = true) const;

    hkUint8 m_data[0x18];
};

class hkGeometryUtils
{
public:
    static void createBox(const hkVector4f& center, const hkVector4f& halfExtents, hkGeometry* geometryOut,
                          int material);
};

void hkGeometryUtils::createBox(const hkVector4f& center, const hkVector4f& halfExtents, hkGeometry* geometryOut,
                                int material)
{
    hkAabb aabb;
    aabb.setFromCenterRadius(center, halfExtents);

    hkVector4 vertices[8];
    for (int i = 0; i < 8; ++i)
    {
        aabb.getVertex(i, vertices[i]);
    }

    hkgpConvexHull hull;
    hull.build(vertices, 8);
    hull.generateGeometry(hkgpConvexHull::SOURCE_VERTICES, *geometryOut, material, true);
}
}   // namespace f4m_14182fdb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
