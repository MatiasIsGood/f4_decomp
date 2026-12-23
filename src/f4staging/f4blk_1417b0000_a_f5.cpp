// src/f4staging/f4blk_1417b0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ba360
namespace f4m_1417ba360 {
struct hkMassProperties {
    hkReal m_volume;            // +0x00
    hkReal m_mass;              // +0x04
    hkVector4f m_centerOfMass;  // +0x10
    hkMatrix3f m_inertiaTensor; // +0x20..+0x4f

    hkMassProperties() : m_volume(0.0f), m_mass(0.0f) {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkMassElement {
    hkMassProperties m_properties; // +0x00..+0x4f
    hkTransformf m_transform;      // +0x50..+0x8f

    hkMassElement() {
        m_transform.setIdentity();
    }
};

class hkDiagonalizedMassProperties {
public:
    void pack(const hkMassProperties& mp);
};

class hkInertiaTensorComputer {
public:
    static hkResult computeTriangleSurfaceMassProperties(
        const hkVector4f& v0, const hkVector4f& v1, const hkVector4f& v2,
        hkReal mass, hkReal surfaceThickness, hkMassProperties& result);
    static hkResult combineMassProperties(
        const hkArray<hkMassElement>& elements, hkMassProperties& result);
};

hkResult FUN_1417ba360(
    void*,
    const hkVector4f* verts,
    hkReal surfaceThickness,
    hkDiagonalizedMassProperties* out)
{
    hkInplaceArray<hkMassElement, 2> elements(2);
    if (hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(verts[0], verts[1], verts[2], 1.0f, surfaceThickness, elements[0].m_properties) == HK_FAILURE) {
        return HK_FAILURE;
    }
    if (hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(verts[2], verts[3], verts[0], 1.0f, surfaceThickness, elements[1].m_properties) == HK_FAILURE) {
        return HK_FAILURE;
    }
    hkMassProperties combined;
    hkInertiaTensorComputer::combineMassProperties(elements, combined);
    out->pack(combined);
    if (combined.m_volume == 0.0f) {
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417ba360
