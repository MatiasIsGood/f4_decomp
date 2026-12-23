// src/f4staging/f4blk_141f80000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f8e360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f8e360 {
#define HK_DISABLE_MATH_CONSTRUCTORS

enum hclShapeType : int;

class hclShape : public hkReferencedObject
{
protected:
    hkEnum<hclShapeType, int> m_type;
};

class hclTaperedCapsuleShape : public hclShape
{
    hkVector4f m_small, m_big, m_coneApex, m_coneAxis;
    hkVector4f m_lVec, m_dVec, m_tanThetaVecNeg;
    float m_smallRadius, m_bigRadius, m_l, m_d;
    float m_cosTheta, m_sinTheta, m_tanTheta, m_tanThetaSqr;

public:
    void getClosestPoint(const hkVector4f& P, const hkSimdFloat32& particleRadius, hkUint16 particleIndex,
                         hkVector4f& pointOnSurface, hkVector4f& normal, hkSimdFloat32& signedDistance) const;
};

// src: PC_PDB_2019 0x141f8e360
void hclTaperedCapsuleShape::getClosestPoint(
    const hkVector4f& P, const hkSimdFloat32& particleRadius, hkUint16 particleIndex,
    hkVector4f& pointOnSurface, hkVector4f& normal, hkSimdFloat32& signedDistance) const
{
    hkVector4f fromApex, tangent, radial;
    fromApex.setSub(P, m_coneApex);
    const hkSimdFloat32 axial = fromApex.dot<3>(m_coneAxis);
    tangent.setCross(fromApex, m_coneAxis);
    radial.setCross(m_coneAxis, tangent);
    const hkSimdFloat32 radius = radial.normalizeWithLength<3>();
    const hkSimdFloat32 offset(m_d);
    const hkSimdFloat32 start = offset - radius * hkSimdFloat32(m_tanTheta);

    if (axial.isLessEqual(start))
    {
        hkVector4f direction;
        direction.setSub(P, m_small);
        const hkSimdFloat32 capRadius = hkSimdFloat32::fromFloat(m_smallRadius);
        const hkSimdFloat32 length = direction.normalizeWithLength<3>();
        pointOnSurface.setAddMul(m_small, direction, capRadius);
        normal = direction;
        signedDistance = length - capRadius;
    }
    else if (axial.isGreaterEqual(start + hkSimdFloat32(m_l)))
    {
        hkVector4f direction;
        const hkSimdFloat32 capRadius(m_bigRadius);
        direction.setSub(P, m_big);
        const hkSimdFloat32 length = direction.normalizeWithLength<3>();
        pointOnSurface.setAddMul(m_big, direction, capRadius);
        normal = direction;
        signedDistance = length - capRadius;
    }
    else
    {
        signedDistance = -(axial * hkSimdFloat32(m_tanTheta) - radius) * hkSimdFloat32(m_cosTheta);
        hkVector4f direction;
        direction.setMul(radial, hkSimdFloat32(m_cosTheta));
        direction.subMul(m_coneAxis, hkSimdFloat32(m_sinTheta));
        direction.normalize<3>();
        pointOnSurface.setAddMul(P, direction, -signedDistance);
        normal = direction;
    }
}
}   // namespace f4m_141f8e360
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
