// src/f4staging/f4blk_141760000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141767bd0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141767bd0 {
#define g_vectorfConstants DAT_143828450

struct hkMassProperties {
    float m_volume, m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};
struct hkMassElement {
    hkMassProperties m_properties;
    hkTransformf m_transform;
};
class hkInertiaTensorComputer {
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result);
    static void shiftInertiaFromCom(const hkVector4f&, const hkSimdFloat32&, hkMatrix3f&);
};
extern void FUN_14169cdf0(hkMatrix3f*, const hkMatrix3f&);

// src: PC_PDB_2019 0x141767bd0
hkResult hkInertiaTensorComputer::combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result) {
    hkSimdFloat32 totalMass, totalVolume;
    hkVector4f center;
    center.setZero();
    totalMass.setZero();
    totalVolume.setZero();

    for (int i = 0; i < elements.getSize(); ++i) {
        hkSimdFloat32 mass = hkSimdFloat32::fromFloat(elements[i].m_properties.m_mass);
        hkVector4f position;
        position._setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        center.addMul(mass, position);
        totalMass.add(mass);
        hkSimdFloat32 volume; volume.load<1>(&elements[i].m_properties.m_volume);
        totalVolume.add(volume);
    }
    if (!totalMass.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 invMass;
    invMass.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(totalMass);
    center.mul(invMass);
    result.m_centerOfMass = center;
    totalMass.store<1>(&result.m_mass);
    totalVolume.store<1>(&result.m_volume);
    result.m_inertiaTensor.setZero();
    for (int i = 0; i < elements.getSize(); ++i) {
        hkMatrix3f inertiaTensorInCommonSpace = elements[i].m_properties.m_inertiaTensor;
        inertiaTensorInCommonSpace.changeBasis(elements[i].m_transform.getRotation());
        hkVector4f position, shift;
        position._setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        hkSimdFloat32 mass = hkSimdFloat32::fromFloat(elements[i].m_properties.m_mass);
        shift.setSub(position, center);
        shiftInertiaFromCom(shift, mass, inertiaTensorInCommonSpace);
        FUN_14169cdf0(&result.m_inertiaTensor, inertiaTensorInCommonSpace);
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141767bd0
#pragma pop_macro("g_vectorfConstants")
