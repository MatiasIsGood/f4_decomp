#include "f4_common.h"

extern const unsigned int DAT_142dc4250[4];

// The packed-vector bias and the SSE refinement constants live in the game's
// read-only data; bind them to their data symbols for this unit.
namespace hkMath
{
	extern const __declspec(align(16)) int DAT_142db9ea0[4];
	extern const __declspec(align(16)) int DAT_142db9eb0[4];
}

#define hkPackedUnitVector_m_offset DAT_142dc4250
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

#include "hkPlanarPrelude.h"

struct hkMassProperties
{
	float m_volume;
	float m_mass;
	hkVector4f m_centerOfMass;
	hkMatrix3f m_inertiaTensor;
};

struct hkCompressedMassProperties
{
	hkPackedVector3 m_centerOfMass;
	hkPackedVector3 m_inertia;
	hkPackedUnitVector<4> m_majorAxisSpace;
	float m_mass;
	float m_volume;

	void unpack(hkMassProperties& props) const;
};

// Unpacks the stored mass properties into their runtime form.
void hkCompressedMassProperties::unpack(hkMassProperties& props) const // src: PC_PDB_2019 0x14174e640
{
	hkVector4f inertia;
	m_inertia.unpack(inertia);

	hkQuaternionf q;
	m_majorAxisSpace.unpack(&q.m_vec);
	q.normalize();

	hkRotationf r;
	r.set(q);

	hkRotationf scaled;
	scaled.getColumn<0>().setMul(inertia.getComponent<0>(), r.getColumn<0>());
	scaled.getColumn<1>().setMul(inertia.getComponent<1>(), r.getColumn<1>());
	scaled.getColumn<2>().setMul(inertia.getComponent<2>(), r.getColumn<2>());
	props.m_inertiaTensor.setMulInverse(scaled, r);

	props.m_volume = m_volume;
	m_centerOfMass.unpack(props.m_centerOfMass);
	props.m_mass = m_mass;
}
