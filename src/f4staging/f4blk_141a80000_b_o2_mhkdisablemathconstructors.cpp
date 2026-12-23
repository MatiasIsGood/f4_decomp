// src/f4staging/f4blk_141a80000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a8b100
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a8b100 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (class hknpThreadSafetyCheck: the read access calls; the scoped ReadAccess type is the text's own)
class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();

	struct ReadAccess
	{
		explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
		~ReadAccess() { m_check.releaseReadAccess(); }
		hknpThreadSafetyCheck& m_check;
	};
};

struct hknpBodyId
{
	int m_value;                   // 0x00

	bool isValid() const { return m_value != 0x7fffffff; }
	int value() const { return m_value; }
};

struct hknpMotionId
{
	int m_value;                   // 0x00

	int value() const { return m_value; }
};

// src: PDB 1.10.155 (struct hknpMaterialId: the 16-bit handle value; the PDB derives it from hkHandle)
struct hknpMaterialId
{
	hkUint16 m_value;              // 0x00

	int value() const { return m_value; }
};

// src: PDB 1.10.155 (struct hknpBody: the transform, the flags, the motion id and the material id; untouched ranges are gaps named by their offset)
struct hknpBody
{
	enum Flags
	{
		IS_STATIC = 1 << 0,
		IS_DYNAMIC = 1 << 1,
		IS_KEYFRAMED = 1 << 2,
		IS_ACTIVE = 1 << 3
	};

	hkTransform m_transform;                // 0x00
	hkUint32 m_flags;                       // 0x40
	hkUint8 unknown044[0x24];                  // 0x44
	hknpMotionId m_motionId;               // 0x68
	hkUint8 unknown06C[0x4];                   // 0x6c
	hknpMaterialId m_materialId;           // 0x70
	hkUint8 unknown072[0x1e];                  // 0x72

	const hkTransform& getTransform() const { return m_transform; }
};

// src: PDB 1.10.155 (struct hknpMotion: the centre of mass, the previous step velocities and the point velocity member; untouched ranges are gaps)
struct hknpMotion
{
	hkVector4 m_centerOfMassAndMassFactor;  // 0x00
	hkUint8 unknown010[0x50];               // 0x10
	hkVector4 m_previousStepLinearVelocity;   // 0x60
	hkVector4 m_previousStepAngularVelocity;  // 0x70

	void getPointVelocity(const hkVector4& position, hkVector4& velOut) const;
};

// src: PDB 1.10.155 (class hknpSurfaceVelocity: the surface velocity virtual)
class hknpSurfaceVelocity : public hkReferencedObject
{
public:
	virtual void calcSurfaceVelocity(hkVector4Parameter positionWorld, hkVector4Parameter normalWorld,
		const hkTransform& shapeTransform, hkVector4* linearSurfaceVelocityWorldOut,
		hkVector4* angularSurfaceVelocityWorldOut) const = 0;
};

// src: PDB 1.10.155 (struct hknpMaterial: the surface velocity pointer; untouched ranges are gaps named by their offset)
struct hknpMaterial
{
	hkUint8 unknown000[0x30];                  // 0x00
	hknpSurfaceVelocity* m_surfaceVelocity; // 0x30
	hkUint8 unknown038[0x18];                  // 0x38
};

// src: PDB 1.10.155 (struct hknpMaterialLibrary: the entry array and the entry lookup)
struct hknpMaterialLibrary
{
	hkUint8 unknown000[0x28];                  // 0x00
	hknpMaterial* m_entries;                // 0x28

	const hknpMaterial& getEntry(hknpMaterialId materialId) const { return m_entries[materialId.value()]; }
};

// src: PDB 1.10.155 (class hknpWorld: the bodies, motions, material library and thread safety check; the three accessors are the text's own readers)
class hknpWorld
{
public:
	hkUint8 unknown000[0x20];                  // 0x00
	hknpBody* m_bodies;                     // 0x20
	hkUint8 unknown028[0xb8];                  // 0x28
	hknpMotion* m_motions;                  // 0xe0
	hkUint8 unknown0E8[0x4e0];                 // 0xe8
	hknpMaterialLibrary* m_materialLibrary; // 0x5c8
	hkUint8 unknown5D0[0xc0];                 // 0x5d0
	mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
		return m_bodies[bodyId.value()];
	}

	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
		return m_motions[motionId.value()];
	}

	const hknpMaterialLibrary* getMaterialLibrary() const
	{
		hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
		return m_materialLibrary;
	}
};

// src: PDB 1.10.155 (class hknpCharacterProxy: the world, the friction values, the keep distance and the recovery speed, and the contact struct; untouched ranges are gaps)
class hknpCharacterProxy
{
public:
	struct Contact
	{
		hkVector4 m_position;               // 0x00
		hkVector4 m_normal;                 // 0x10
		hkReal m_distance;                  // 0x20
		hkReal m_fraction;                  // 0x24
		hknpBodyId m_bodyB;                 // 0x28
		hkUint32 m_shapeKeyB;               // 0x2c
		hkUint32 m_shapeKeyA;               // 0x30
		hkUint32 m_collisionFilterInfoB;    // 0x34
		hkUint8 m_debugWasBodyBRemoved;     // 0x38
	};

	hkUint8 unknown000[0x38];                  // 0x00
	hknpWorld* m_world;                     // 0x38
	hkUint8 unknown040[0x80];                  // 0x40
	hkReal m_dynamicFriction;               // 0xc0
	hkReal m_staticFriction;                // 0xc4
	hkUint8 unknown0C8[0x18];                  // 0xc8
	hkReal m_keepDistance;                  // 0xe0
	hkUint8 unknown0E4[0x40];                  // 0xe4
	hkReal m_penetrationRecoverySpeed;      // 0x124
	hkUint8 unknown128[0x8];                  // 0x128
};

// src: PDB 1.10.155 (struct hkSurfaceConstraintInfo: the plane, the velocity, the friction values and the priority, size 0x40)
struct hkSurfaceConstraintInfo
{
	hkVector4 m_plane;                      // 0x00
	hkVector4 m_velocity;                   // 0x10
	hkReal m_staticFriction;                // 0x20
	hkReal m_extraUpStaticFriction;         // 0x24
	hkReal m_extraDownStaticFriction;       // 0x28
	hkReal m_dynamicFriction;               // 0x2c
	int m_priority;                         // 0x30
};

// src: PDB 1.10.155 (class hknpCharacterProxyInternals: the base and the surface constraint member)
class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
	void createSurfaceConstraint(const hknpCharacterProxy::Contact& contact, float timeTravelled,
		hkSurfaceConstraintInfo& constraint) const;
};

// src: PC_PDB_2019 0x141a8b100
void hknpCharacterProxyInternals::createSurfaceConstraint(const hknpCharacterProxy::Contact& contact, float timeTravelled,
	hkSurfaceConstraintInfo& constraint) const
{
	// The contact distance is kept relative to the keep distance.
	hkSimdReal distance; distance.setFromFloat(contact.m_distance - m_keepDistance);
	constraint.m_plane.setXYZ_W(contact.m_normal, distance);
	constraint.m_staticFriction = m_staticFriction;
	constraint.m_dynamicFriction = m_dynamicFriction;
	constraint.m_extraUpStaticFriction = 0.0f;
	constraint.m_extraDownStaticFriction = 0.0f;
	constraint.m_priority = 0;
	constraint.m_velocity.setZero();

	if (contact.m_bodyB.isValid())
	{
		const hknpBody& body = m_world->getBody(contact.m_bodyB);
		const hknpMotion& motion = m_world->getMotion(body.m_motionId);
		if (body.m_flags & (hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED))
		{
			motion.getPointVelocity(contact.m_position, constraint.m_velocity);
		}
		else
		{
			hkVector4 relPos; relPos.setSub(contact.m_position, motion.m_centerOfMassAndMassFactor);
			constraint.m_velocity.setCross(motion.m_previousStepAngularVelocity, relPos);
			constraint.m_velocity.add(motion.m_previousStepLinearVelocity);
		}

		const hknpMaterial& material = m_world->getMaterialLibrary()->getEntry(body.m_materialId);
		if (material.m_surfaceVelocity)
		{
			hkVector4 surfLinVel = hkVector4::getZero();
			hkVector4 surfAngVel = hkVector4::getZero();
			material.m_surfaceVelocity->calcSurfaceVelocity(contact.m_position, contact.m_normal, body.getTransform(),
				&surfLinVel, &surfAngVel);
			constraint.m_velocity.setAdd(surfLinVel, constraint.m_velocity);
		}

		// Move the plane by the distance its body travels in the given time.
		hkSimdReal time; time.setFromFloat(timeTravelled);
		const hkSimdReal planeVel = constraint.m_plane.dot<3>(constraint.m_velocity);
		constraint.m_plane.setW(constraint.m_plane.getW() - planeVel * time);

		const hkUint32 bodyFlags = body.m_flags;
		if (bodyFlags & hknpBody::IS_STATIC)
		{
			constraint.m_priority = 2;
		}
		else if (bodyFlags & hknpBody::IS_KEYFRAMED)
		{
			constraint.m_priority = 1;
		}
	}

	// Push the character out of penetrating contacts.
	const hkSimdReal planeDistance = constraint.m_plane.getW();
	const hkVector4fComparison penetrating = planeDistance.less(-hkSimdReal::getConstant<HK_QUADREAL_EPS>());
	hkSimdReal recoverySpeed; recoverySpeed.setFromFloat(m_penetrationRecoverySpeed);
	hkVector4 recoveryVel; recoveryVel.setSubMul(constraint.m_velocity, contact.m_normal, recoverySpeed * planeDistance);
	constraint.m_velocity.setSelect(penetrating, recoveryVel, constraint.m_velocity);
	hkSimdReal newDistance; newDistance.setSelect(penetrating, hkSimdReal::getConstant<HK_QUADREAL_0>(), planeDistance);
	hkVector4 plane = constraint.m_plane;
	plane.setW(newDistance);
	constraint.m_plane = plane;
}
}   // namespace f4m_141a8b100
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
