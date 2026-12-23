// src/f4staging/f4blk_1414b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414b40e0
namespace f4m_1414b40e0 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b40e0
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpMotionId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b40e0
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpMotionId m_motionId;   // 0x68
	char m_unknown06c[0x24];
};

// src: reasoned: fields at the offsets the body commands read
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
		char m_unknown028[0x18];
		hkVector4f m_linearVelocity;              // 0x40
		hkVector4f m_angularVelocity;             // 0x50
		char m_unknown060[0x20];
};

// src: PC_PDB_2019 0x1414b40e0
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b40e0
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b40e0
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b40e0
		void applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b40e0
void hknpWorld::applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpMotionId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f inverseInertia;
		inverseInertia.load<4>(motion.m_inverseInertia);

		// The impulse applied away from the centre of mass changes the linear and
		// the angular velocity of the motion.
		// Q14: the unit keeps its own copy of the impulse and reads the parameter once.
		hkVector4f const appliedImpulse = impulse;

		hkVector4f relativePosition;
		relativePosition.setSub(position, motion.m_centerOfMassAndMassFactor);

		hkVector4f torque;
		torque.setCross(relativePosition, appliedImpulse);

		hkVector4f angularVelocityChange;
		angularVelocityChange._setRotatedInverseDir(motion.m_orientation, torque);
		angularVelocityChange.mul(inverseInertia);
		angularVelocityChange.add(motion.m_angularVelocity);

		hkVector4f linearVelocityChange;
		linearVelocityChange.setMul(impulse, inverseInertia.getComponent<3>());
		linearVelocityChange.add(motion.m_linearVelocity);

		linearVelocityChange.zeroComponent<3>();
		motion.m_linearVelocity = linearVelocityChange;

		angularVelocityChange.zeroComponent<3>();
		motion.m_angularVelocity = angularVelocityChange;

		hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b40e0

// @f4 0x1414b4fb0
namespace f4m_1414b4fb0 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b4fb0
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b4fb0
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		char m_unknown010[0x70];
};

// src: PDB 1.10.155
struct hknpBody
{
	hkTransformf m_transform;             // 0x00
	unsigned int m_flags;                 // 0x40
	char m_unknown044[0x20];
	hknpBodyId m_nextAttachedBodyId;      // 0x64
	hknpBodyId m_motionId;                // 0x68
	char m_unknown06c[0x24];

	void setBodyToMotionTranslation(const hkVector4f& translation);
	void updateComCenteredBoundingRadius(const hknpMotion& motion);
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b4fb0
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b4fb0
		void setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b4fb0
void hknpWorld::setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		motion.m_centerOfMassAndMassFactor.setXYZ(centerOfMass);

		hknpBodyId attachedId = bodyId;
		do
		{
			hknpBody& attachedBody = m_bodyManager.m_bodies[attachedId.m_value];

			hkVector4f translationDelta;
			translationDelta.setSub(motion.m_centerOfMassAndMassFactor, attachedBody.m_transform.getTranslation());

			// The body rotation's columns turn into the rows of the inverse rotation.
			hkVector4f rotationRow0, rotationRow1, rotationRow2;
			rotationRow0 = attachedBody.m_transform.getRotation().getColumn<0>();
			rotationRow1 = attachedBody.m_transform.getRotation().getColumn<1>();
			rotationRow2 = attachedBody.m_transform.getRotation().getColumn<2>();
			{
				const hkQuadFloat32 tempLow = _mm_unpacklo_ps(rotationRow0.m_quad, rotationRow1.m_quad);
				const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(rotationRow0.m_quad, rotationRow1.m_quad), rotationRow2.m_quad, 0xE4);
				rotationRow0.m_quad = _mm_movelh_ps(tempLow, rotationRow2.m_quad);
				rotationRow1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(rotationRow0.m_quad, tempLow), rotationRow2.m_quad, 0xD4);
				rotationRow2.m_quad = tempHigh;
			}

			hkVector4f xb, yb, zb;
			xb.setBroadcast<0>(translationDelta);
			yb.setBroadcast<1>(translationDelta);
			zb.setBroadcast<2>(translationDelta);

			hkVector4f centerOfMassLocal;
			// Centre of mass in body space: the offset from the body's origin, rotated back.
			centerOfMassLocal.setMul(xb, rotationRow0);
			centerOfMassLocal.addMul(yb, rotationRow1);
			centerOfMassLocal.addMul(zb, rotationRow2);
			attachedBody.setBodyToMotionTranslation(centerOfMassLocal);
			attachedBody.updateComCenteredBoundingRadius(motion);
			attachedId = attachedBody.m_nextAttachedBodyId;
		}
		while ( attachedId.m_value != bodyId.m_value );

		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b4fb0
