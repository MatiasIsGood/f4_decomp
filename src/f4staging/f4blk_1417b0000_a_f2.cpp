// src/f4staging/f4blk_1417b0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ba120
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417ba120 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?buildCapsuleMassProperties@hknpShapeUtil@@SA?AUhkResult@@AEBUMassConfig@hknpShape@@AEBVhkVector4f@@1MAEAUhkDiagonalizedMassProperties@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/hknpShapeUtil.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkDiagonalizedMassProperties;
class hkInertiaTensorComputer;
struct hkMassProperties;
class hkRefCountedProperties;
struct hknpCollisionDispatchType;
class hknpShape;
class hknpShapeUtil;
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct MassConfig;
	enum FlagsEnum {};
	struct MassConfig
	{
		enum Quality {};
		hknpShape::MassConfig::Quality m_quality;
		float m_inertiaFactor;
		float m_massOrNegativeDensity;
	};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpShapeUtil
{
public:
	static hkResult buildCapsuleMassProperties(hknpShape::MassConfig const & massConfig, hkVector4f const & axisStart, hkVector4f const & axisEnd, float radius, hkDiagonalizedMassProperties & massPropertiesOut);
};
struct hkDiagonalizedMassProperties
{
	void pack(hkMassProperties const & mp);
	float m_volume;
	float m_mass;
	unsigned char m_padding[8];
	hkVector4f m_centerOfMass;
	hkVector4f m_inertiaTensor;
	hkQuaternionf m_majorAxisSpace;
};
class hkInertiaTensorComputer
{
public:
	static hkResult computeCapsuleVolumeMassProperties(hkVector4f const & startAxis, hkVector4f const & endAxis, float radius, float mass, hkMassProperties & result);
};
// src: PC_PDB_2019 0x1417ba120
// hkMassProperties is only forward-declared in the layout: stand-in with the PDB size (0x50) and the fields the target zeroes.
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    hkMassProperties() { m_volume = 0.0f; m_mass = 0.0f; m_centerOfMass.setZero(); m_inertiaTensor.setZero(); }
};

hkResult hknpShapeUtil::buildCapsuleMassProperties(hknpShape::MassConfig const & massConfig, hkVector4f const & axisStart, hkVector4f const & axisEnd, float radius, hkDiagonalizedMassProperties & massPropertiesOut)
{
    hkMassProperties mp;
    hkResult result = hkInertiaTensorComputer::computeCapsuleVolumeMassProperties(axisStart, axisEnd, radius, 1.0f, mp);
    if (result == HK_SUCCESS)
    {
        massPropertiesOut.pack(mp);
        float mass = massConfig.m_massOrNegativeDensity;
        if (mass < 0.0f)
            mass = -mass * massPropertiesOut.m_volume;
        massPropertiesOut.m_inertiaTensor.mul(hkSimdFloat32::fromFloat(mass * massConfig.m_inertiaFactor));
        massPropertiesOut.m_mass = mass;
    }
    return result;
}
}   // namespace f4m_1417ba120
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417ba220
namespace f4m_1417ba220 {
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkDiagonalizedMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;

    void pack(const hkMassProperties& properties);
};

class hkInertiaTensorComputer
{
public:
    static hkResult computeTriangleSurfaceMassProperties(const hkVector4f& a, const hkVector4f& b,
                                                         const hkVector4f& c, float mass,
                                                         float thickness, hkMassProperties& properties);
};

class hknpShape
{
public:
    struct MassConfig
    {
        int m_quality;
        float m_inertiaFactor;
        float m_massOrNegativeDensity;
    };
};

class hknpShapeUtil
{
public:
    static hkResult buildTriangleMassProperties(const hknpShape::MassConfig& massConfig,
                                                const hkVector4f* vertices, float convexRadius,
                                                hkDiagonalizedMassProperties& properties);
};

// src: PC_PDB_2019 0x1417ba220
hkResult hknpShapeUtil::buildTriangleMassProperties(const hknpShape::MassConfig& massConfig,
                                                   const hkVector4f* vertices, float convexRadius,
                                                   hkDiagonalizedMassProperties& properties)
{
    hkMassProperties surface;
    surface.m_volume = 0.0f;
    surface.m_mass = 0.0f;
    surface.m_centerOfMass.setZero();
    surface.m_inertiaTensor.setZero();

    const float thickness = convexRadius > 0.0001f ? convexRadius : 0.0001f;
    const hkResult result = hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(
        vertices[0], vertices[1], vertices[2], 1.0f, thickness, surface);
    if (surface.m_volume == 0.0f)
    {
        return HK_FAILURE;
    }
    if (result == HK_SUCCESS)
    {
        properties.pack(surface);
        const float mass = massConfig.m_massOrNegativeDensity < 0.0f
                               ? -(massConfig.m_massOrNegativeDensity * properties.m_volume)
                               : massConfig.m_massOrNegativeDensity;
        hkSimdFloat32 inertiaScale;
        inertiaScale.setFromFloat(mass * massConfig.m_inertiaFactor);
        properties.m_inertiaTensor.mul(inertiaScale);
        properties.m_mass = mass;
    }
    return result;
}
}   // namespace f4m_1417ba220
