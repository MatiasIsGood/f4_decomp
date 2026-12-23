// src/f4staging/f4blk_142020000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14202d720
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14202d720 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject
{
public:
	struct hclShapeBufferStorage
	{
		char m_storage[512];
	};

	int32_t m_type;
};

class hclConvexPlanesShape : public hclShape
{
public:
	hclConvexPlanesShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& radius, hkUint16 index, hkVector4f& contactPoint, hkVector4f& contactNormal, hkSimdFloat32& signedDistance) const;
};

class hclCollidable : public hkReferencedObject
{
public:
    const char* m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	hkReal m_pinchDetectionRadius;
	const hclShape* m_shape;

	inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
	{
		hkVector4f relativePosition;
		relativePosition.setSub(point, m_transform.getTranslation());
		velocityOut.setCross(m_angularVelocity, relativePosition);
		velocityOut.add(m_linearVelocity);
	}
};

class hclRegularContactHandler
{
public:
	inline void handle1Contact(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius, const hkSimdFloat32& friction, hkVector4f* position, hkVector4f* previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f toParticle;
		toParticle.setSub(*position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - toParticle.dot<3>(contactNormal);
		hkVector4f newPosition;
		newPosition.setAddMul(*position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, *previousPosition);
		motion.subMul(timestep, collidableVelocity);
		motion.subMul(contactNormal, contactNormal.dot<3>(motion));
		*position = newPosition;
		previousPosition->addMul(motion, friction);
	}
	inline void resolveFirst(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, hkSimdFloat32 particleRadius, const hkSimdFloat32& friction, hkVector4f& position, hkVector4f* previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f toParticle;
		toParticle.setSub(position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - contactNormal.dot<3>(toParticle);
		hkVector4f oldPosition; oldPosition = *previousPosition;
		hkVector4f newPosition;
		newPosition.setAddMul(position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, oldPosition);
		motion.subMul(timestep, collidableVelocity);
		motion.subMul(contactNormal, contactNormal.dot<3>(motion));
		oldPosition.addMul(motion, friction);
		position = newPosition;
		*previousPosition = oldPosition;
	}
	inline void resolveSingle(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius, const hkReal& frictionValue, hkVector4f* __restrict position, hkVector4f& previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f oldPosition; oldPosition = previousPosition;
		hkVector4f toParticle;
		toParticle.setSub(*position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - toParticle.dot<3>(contactNormal);
		hkVector4f newPosition;
		newPosition.setAddMul(*position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, oldPosition);
		motion.subMul(collidableVelocity, timestep);
		motion.subMul(contactNormal, motion.dot<3>(contactNormal));
		hkSimdFloat32 friction; friction.load<1>(&frictionValue);
		oldPosition.setAddMul(oldPosition, motion, friction);
		*position = newPosition;
		previousPosition = oldPosition;
	}
};

struct hclSimClothDataParticleData
{
	float m_mass;
	float m_invMass;
	float m_radius;
	float m_friction;
};

class hclSimClothData : public hkReferencedObject
{
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
    };
    OverridableSimulationInfo m_simulationInfo;
    const char* m_name;
    hkArray<hclSimClothDataParticleData> m_particleDatas;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
};

template <typename TShape, typename TContactHandlerType>
static void _collideAndSolveSingleCollidable(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii, const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf, TContactHandlerType& contactHandler);

// src: PC_PDB_2019 0x142029860
template <>
void _collideAndSolveSingleCollidable<hclConvexPlanesShape, hclRegularContactHandler>(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii, const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	
	hkSimdFloat32 timestep; timestep.m_real = _mm_set1_ps(timestepf);
	hclShape::hclShapeBufferStorage buffer;
	const hclConvexPlanesShape* shape = static_cast<const hclConvexPlanesShape*>(pCollidable->m_shape);
	shape = shape->createTransformedShape(pCollidable->m_transform, buffer);
	const unsigned short* particleIndexPtr = particles.begin();
	hkVector4f* positions = simClothInstance->m_particlePositions.begin();
	hkVector4f* previousPositions = simClothInstance->m_particlePositionsPrevious.begin();

	
	const unsigned short numGroups = (unsigned short)(particles.getSize() / 4);
	
	hkVector4f contactNormals[4];
	unsigned short i;
	for (i = 0; i < numGroups; i++)
	{
		
		hkVector4f particleRadii;
		particleRadii.load<4>(&radii[i * 4]);
		const unsigned short index0 = particleIndexPtr[0];
		const unsigned short index1 = particleIndexPtr[1];
		const unsigned short index2 = particleIndexPtr[2];
		const unsigned short index3 = particleIndexPtr[3];
		particleIndexPtr += 4;
		hkVector4f* p0 = positions + index0;
		hkVector4f* p1 = positions + index1;
		hkVector4f* p2 = positions + index2;
		hkVector4f* p3 = positions + index3;
		hkVector4f* __restrict prev0 = previousPositions + index0;
		hkVector4f* prev2 = previousPositions + index2;
		hkVector4f particlePositions[4];
		particlePositions[0] = *p0;
		particlePositions[1] = *p1;
		particlePositions[2] = *p2;
		particlePositions[3] = *p3;
		hkVector4f contactPoints[4];
		hkVector4f signedDistances;
		hkSimdFloat32 distance0;
		hkSimdFloat32 distance1;
		hkSimdFloat32 distance2;
		hkSimdFloat32 distance3;
		shape->getClosestPoint(particlePositions[0], particleRadii.getComponent<0>(), index0, contactPoints[0], contactNormals[0], distance0);
		shape->getClosestPoint(particlePositions[1], particleRadii.getComponent<1>(), index1, contactPoints[1], contactNormals[1], distance1);
		shape->getClosestPoint(particlePositions[2], particleRadii.getComponent<2>(), index2, contactPoints[2], contactNormals[2], distance2);
		shape->getClosestPoint(particlePositions[3], particleRadii.getComponent<3>(), index3, contactPoints[3], contactNormals[3], distance3);
		signedDistances.set(distance0, distance1, distance2, distance3);
		signedDistances.sub(particleRadii);
		const hkVector4fComparison& inContact = signedDistances.lessZero();
		hkVector4f particleFrictions;
		particleFrictions.load<4>(&frictions[i * 4]);
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_X>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(0));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(0));
			contactHandler.resolveFirst(index0, signedDistances(0), pCollidable, contactPoints[0], *(contactNormals + 0), particleRadius, particleFriction, positions[index0], prev0, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(1));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(1));
			contactHandler.handle1Contact(index1, signedDistances(1), pCollidable, contactPoints[1], contactNormals[1], particleRadius, particleFriction, positions + index1, previousPositions + index1, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(2));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(2));
			contactHandler.handle1Contact(index2, signedDistances(2), pCollidable, contactPoints[2], contactNormals[2], particleRadius, particleFriction, positions + index2, prev2, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_W>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(3));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(3));
			contactHandler.handle1Contact(index3, signedDistances(3), pCollidable, contactPoints[3], contactNormals[3], particleRadius, particleFriction, p3, previousPositions + index3, timestep);
		}
	}

	const unsigned short& numRemaining = (unsigned short)(particles.getSize() & 3);
	for (i = 0; i < numRemaining; i++)
	{
		hkVector4f contactNormal;
		const unsigned short particleIndex = *particleIndexPtr++;
		hkVector4f contactPoint;
		
		hkSimdFloat32 particleRadius; particleRadius.load<1>(&simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
		hkSimdFloat32 signedDistance;
		hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
		shape->getClosestPoint(particlePosition, particleRadius, particleIndex, contactPoint, contactNormal, signedDistance);
		signedDistance.sub(particleRadius);
		if (signedDistance.getReal() >= 0.0f)
		{
			continue;
		}
		
		
		contactHandler.resolveSingle(particleIndex, signedDistance.getReal(), pCollidable, contactPoint, contactNormal, particleRadius, simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction, &particlePosition, simClothInstance->m_particlePositionsPrevious[particleIndex], timestep);
	}
}
}   // namespace f4m_14202d720
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
