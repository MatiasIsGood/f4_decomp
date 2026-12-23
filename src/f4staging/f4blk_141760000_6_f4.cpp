// src/f4staging/f4blk_141760000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417668e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("s_alloc")
namespace f4m_1417668e0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatOne DAT_142db9e80
#define hkSse_signMask DAT_142db9e00
#define hkSse_piOver2 DAT_142db9e30
#define s_alloc DAT_14382a4d0

#undef s_alloc
#undef hkSse_piOver2
#undef hkSse_signMask
#undef hkSse_floatOne
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

// src: PC_PDB_2019 hkMassProperties
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    __forceinline hkMassProperties() : m_volume(0), m_mass(0)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};
// src: PC_PDB_2019 hkMassElement
struct hkMassElement
{
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkMassProperties m_properties;
    hkTransformf m_transform;
    __forceinline hkMassElement()
    {
        m_transform.setIdentity();
    }
};
// src: PC_PDB_2019 hkInertiaTensorComputer
class hkInertiaTensorComputer
{
  public:
    static hkResult combineMassProperties(const hkArray<hkMassElement> &, hkMassProperties &);
    static hkResult computeCylinderVolumeMassProperties(const hkVector4f &, const hkVector4f &, float, float,
                                                        hkMassProperties &);
};
static_assert(sizeof(hkMassProperties) == 80, "mass properties size");
static_assert(sizeof(hkMassElement) == 144, "mass element size");
static_assert(offsetof(hkMassElement, m_transform) == 80, "mass element transform");

// src: PC_PDB_2019 0x1417668e0
hkResult hkInertiaTensorComputer::computeCylinderVolumeMassProperties(const hkVector4f &startAxis,
                                                                      const hkVector4f &endAxis, float radius,
                                                                      float mass, hkMassProperties &result)
{
    const hkSimdFloat32 totalMass(mass);
    if (!totalMass.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 cylinderRadius(radius);
    if (!cylinderRadius.isGreaterZero())
        return HK_FAILURE;
    hkVector4f axis;
    axis.setSub(endAxis, startAxis);
    hkSimdFloat32 height = axis.length<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    if (!height.isGreaterZero())
        return HK_FAILURE;
    axis.normalize<3>();
    hkTransformf capsuleToLocal;
    hkSimdFloat32 z = axis.getComponent<2>();
    hkSimdFloat32 absZ;
    absZ.setAbs(z);
    if (absZ.isLess(hkSimdFloat32::fromFloat(0.99999f)))
    {
        hkVector4f rotAxis;
        rotAxis.setCross(hkVector4f::getConstant<HK_QUADREAL_0010>(), axis);
        rotAxis.normalize<3>();
        hkSimdFloat32 rotAngle = hkVector4Util::aCos(z);
        hkQuaternionf q;
        q.setAxisAngle(rotAxis, rotAngle);
        capsuleToLocal.getRotation().set(q);
    }
    else
    {
        capsuleToLocal.getRotation().setIdentity();
    }
    capsuleToLocal.getTranslation().setAdd(startAxis, endAxis);
    capsuleToLocal.getTranslation().mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    const hkSimdFloat32 volume =
        cylinderRadius * hkSimdFloat32::getConstant<HK_QUADREAL_PI>() * cylinderRadius * height;
    hkSimdFloat32 massOfCylinder = totalMass;
    hkInplaceArray<hkMassElement, 1> elements;
    elements.setSize(1);
    hkMassElement &element = elements[0];
    hkMassProperties &cylinder = element.m_properties;
    element.m_transform = capsuleToLocal;
    const hkSimdFloat32 quarter = hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>();
    cylinderRadius.mul(cylinderRadius);
    height.mul(height);
    height.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
    height.add(cylinderRadius);
    height.mul(quarter);
    cylinderRadius.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f moments;
    moments.set(height, height, cylinderRadius, quarter);
    cylinder.m_inertiaTensor.setIdentity();
    cylinder.m_inertiaTensor.getColumn<1>().mul(moments);
    cylinder.m_inertiaTensor.getColumn<2>().mul(moments);
    cylinder.m_inertiaTensor.getColumn<0>().mul(moments);
    cylinder.m_inertiaTensor.mul(massOfCylinder);
    cylinder.m_volume = volume.getReal();
    cylinder.m_mass = massOfCylinder.getReal();
    cylinder.m_centerOfMass.setZero();
    return combineMassProperties(elements, result);
}
}   // namespace f4m_1417668e0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("s_alloc")
