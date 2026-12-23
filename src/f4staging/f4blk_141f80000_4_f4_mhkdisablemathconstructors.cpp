// src/f4staging/f4blk_141f80000_4_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f84cd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f84cd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f84cd0
struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    const hkClass* getClassType() const;
    hkResult appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform);

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

// src: PC_PDB_2019 0x141833c70
class hkGeometryUtils
{
public:
    static void createPlaneGeometry(const hkVector4f& plane, const hkVector4f& perpendicular,
                                    const hkVector4f& center, const hkVector4f& extents,
                                    hkGeometry& geometry);
};

// src: RTTI for the class, with the shape type inferred from the base size.
class hclShape : public hkReferencedObject
{
protected:
    int m_type;
};

// src: PC_PDB_2019 0x141f84cd0
class hclConvexPlanesShape : public hclShape
{
public:
    void getDisplayGeometry(hkGeometry& geometry) const;

private:
    hkArray<hkVector4f> m_planeEquations;
    hkTransformf m_localFromWorld;
    hkTransformf m_worldFromLocal;
    hkAabb m_objAabb;
    hkVector4f m_geomCentroid;
};

// src: PC_PDB_2019 0x141f84cd0
void hclConvexPlanesShape::getDisplayGeometry(hkGeometry& geometry) const
{
    hkVector4f ext;
    m_objAabb.getHalfExtents(ext);
    ext.setAll(ext.horizontalMax<3>());

    for (int i = 0; i < m_planeEquations.getSize(); ++i)
    {
        const hkVector4f& plane = m_planeEquations[i];
        hkVector4f perp;
        hkVector4Util::calculatePerpendicularVector(plane, perp);

        hkVector4f negatedPlane;
        negatedPlane.setNeg<4>(plane);
        const hkSimdFloat32 distance = negatedPlane.dot<3>(m_geomCentroid) + negatedPlane.getComponent<3>();
        hkVector4f cent;
        cent.setMul(plane, distance);
        cent.setAdd(cent, m_geomCentroid);

        hkGeometry planeGeometry;
        hkGeometryUtils::createPlaneGeometry(plane, perp, cent, ext, planeGeometry);
        geometry.appendGeometry(planeGeometry, 0);
    }
}
}   // namespace f4m_141f84cd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
