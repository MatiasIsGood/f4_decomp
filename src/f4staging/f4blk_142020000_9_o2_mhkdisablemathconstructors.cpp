// src/f4staging/f4blk_142020000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142029080
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142029080 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject
{
  public:
    struct hclShapeBufferStorage
    {
        char m_storage[512];
    };

    int m_type;
};

class hclConvexGeometryShape : public hclShape
{
  public:
    hclConvexGeometryShape* createTransformedShape(const hkTransformf& transform,
                                                   hclShape::hclShapeBufferStorage& buffer) const;
    void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& radius, unsigned short index,
                         hkVector4f& contactPoint, hkVector4f& contactNormal, hkSimdFloat32& signedDistance) const;
    inline void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& radii,
                                 const unsigned short* const indices, hkVector4f* const contactPoints,
                                 hkVector4f* const contactNormals, hkVector4f& signedDistances) const
    {
        hkSimdFloat32 signedDistance0;
        hkSimdFloat32 signedDistance1;
        hkSimdFloat32 signedDistance2;
        hkSimdFloat32 signedDistance3;
        getClosestPoint(positions[0], radii.getComponent<0>(), indices[0], contactPoints[0], contactNormals[0],
                        signedDistance0);
        getClosestPoint(positions[1], radii.getComponent<1>(), indices[1], contactPoints[1], contactNormals[1],
                        signedDistance1);
        getClosestPoint(positions[2], radii.getComponent<2>(), indices[2], contactPoints[2], contactNormals[2],
                        signedDistance2);
        getClosestPoint(positions[3], radii.getComponent<3>(), indices[3], contactPoints[3], contactNormals[3],
                        signedDistance3);
        signedDistances.set(signedDistance0, signedDistance1, signedDistance2, signedDistance3);
    }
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

struct hclPinchedContactData
{
    hkVector4f m_contactPoint;
    hkVector4f m_contactNormal;
    hkVector4f m_contactVelocity;
};

class hclPinchedContactHandlerCPU
{
  public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    hkInt8* m_contactPinchPriorityInOut;
    hclPinchedContactData* m_contactPointsOut;
    hkUint16 m_minPinchedParticleIndex;
    // Q14: In the first lane and scalar remainder, select each vector into a local before storing it.
    inline void pinchedContactLogic(hkUint16 particleIndex, const hkSimdFloat32& signedDistance,
                                    const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                                    hkVector4f contactVelocity, const hkSimdFloat32& pinchRadius,
                                    const hclCollidable* collidable)
    {
        const hkInt8 priority = collidable->m_pinchDetectionPriority;
        const hkUint16 localIndex = (hkUint16)(particleIndex - m_minPinchedParticleIndex);
        hkInt8& contactPriority = m_contactPinchPriorityInOut[localIndex];
        hkBool& wasContacted = m_particlePinchedInOut[localIndex];
        hkBool& isPinched = m_contactEnabledInOut[localIndex];
        wasContacted = contactPriority >= 0;
        if (priority > contactPriority)
        {
            contactPriority = priority;
            hkSimdFloat32 distance;
            distance.setAdd(signedDistance, pinchRadius);
            const hkVector4fComparison inContact = distance.signBitSet();
            hclPinchedContactData& data = m_contactPointsOut[localIndex];
            hkVector4f selectedPoint = contactPoint;
            selectedPoint.setSelect(inContact, selectedPoint, data.m_contactPoint);
            data.m_contactPoint = selectedPoint;
            hkVector4f selectedNormal = contactNormal;
            selectedNormal.setSelect(inContact, selectedNormal, data.m_contactNormal);
            data.m_contactNormal = selectedNormal;
            hkVector4f selectedVelocity = contactVelocity;
            selectedVelocity.setSelect(inContact, selectedVelocity, data.m_contactVelocity);
            data.m_contactVelocity = selectedVelocity;
            isPinched = inContact.anyIsSet();
        }
        else if (priority == contactPriority)
        {
            isPinched = false;
        }
    }

    // Q14: In the remaining lanes, save the previous velocity before updating the contact.
    // The two masked halves implement the same selection as setSelect.
    inline void pinchedContactLogicRemaining(hkUint16 particleIndex, const hkSimdFloat32& signedDistance,
                                             const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                                             hkVector4f contactVelocity, const hkSimdFloat32& pinchRadius,
                                             const hclCollidable* collidable)
    {
        const hkInt8 priority = collidable->m_pinchDetectionPriority;
        const hkUint16 localIndex = (hkUint16)(particleIndex - m_minPinchedParticleIndex);
        hkInt8& contactPriority = m_contactPinchPriorityInOut[localIndex];
        hkBool& wasContacted = m_particlePinchedInOut[localIndex];
        hkBool& isPinched = m_contactEnabledInOut[localIndex];
        wasContacted = contactPriority >= 0;
        if (priority > contactPriority)
        {
            contactPriority = priority;
            hkSimdFloat32 distance;
            distance.setAdd(signedDistance, pinchRadius);
            const hkVector4fComparison inContact = distance.signBitSet();
            hclPinchedContactData& data = m_contactPointsOut[localIndex];
            hkVector4f previousVelocity = data.m_contactVelocity;
            data.m_contactPoint.setSelect(inContact, contactPoint, data.m_contactPoint);
            hkVector4f selectedNormal = contactNormal;
            selectedNormal.setSelect(inContact, selectedNormal, data.m_contactNormal);
            data.m_contactNormal = selectedNormal;
            hkVector4f candidate = contactVelocity;
            previousVelocity.zeroIfTrue(inContact);
            candidate.zeroIfFalse(inContact);
            data.m_contactVelocity.m_quad = _mm_or_ps(previousVelocity.m_quad, candidate.m_quad);
            isPinched = inContact.anyIsSet();
        }
        else if (priority == contactPriority)
        {
            isPinched = false;
        }
    }

    // Q14: Keep the regular and pinched handlers' common argument list for both inline paths.
    inline void handle1Contact(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable,
                               const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                               const hkSimdFloat32& particleRadius, const hkSimdFloat32& friction, hkVector4f* position,
                               hkVector4f* velocity, const hkSimdFloat32& timestep)
    {
        hkVector4f contactVelocity;
        collidable->getPointVelocity(contactPoint, contactVelocity);
        hkSimdFloat32 pinchRadius;
        pinchRadius.load<1>(&collidable->m_pinchDetectionRadius);
        hkSimdFloat32 distance;
        distance.load<1>(&signedDistance);
        pinchedContactLogic(particleIndex, distance, contactPoint, contactNormal, contactVelocity, pinchRadius,
                            collidable);
    }

    inline void handleRemainingContact(hkUint16 particleIndex, const hkReal& signedDistance,
                                       const hclCollidable* collidable, const hkVector4f& contactPoint,
                                       const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius,
                                       const hkSimdFloat32& friction, hkVector4f* position, hkVector4f* velocity,
                                       const hkSimdFloat32& timestep)
    {
        hkVector4f contactVelocity;
        collidable->getPointVelocity(contactPoint, contactVelocity);
        hkSimdFloat32 pinchRadius;
        pinchRadius.load<1>(&collidable->m_pinchDetectionRadius);
        hkSimdFloat32 distance;
        distance.load<1>(&signedDistance);
        pinchedContactLogicRemaining(particleIndex, distance, contactPoint, contactNormal, contactVelocity, pinchRadius,
                                     collidable);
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
    struct OverridableSimulationInfo
    {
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
static void _collideAndSolveSingleCollidable(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles,
                                             const hkArray<float>& radii, const hkArray<float>& frictions,
                                             hclSimClothInstance* simClothInstance, float timestepf,
                                             TContactHandlerType& contactHandler);

// src: PC_PDB_2019 0x142029080
template <>
void _collideAndSolveSingleCollidable<hclConvexGeometryShape, hclPinchedContactHandlerCPU>(
    const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii,
    const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf,
    hclPinchedContactHandlerCPU& contactHandler)
{
    hkSimdFloat32 timestep;
    timestep.setFromFloat(timestepf);
    hclShape::hclShapeBufferStorage buffer;
    const hclConvexGeometryShape* shape = static_cast<const hclConvexGeometryShape*>(pCollidable->m_shape);
    shape = shape->createTransformedShape(pCollidable->m_transform, buffer);
    const unsigned short* particleIndexPtr = particles.begin();
    hkSimdFloat32 pinchRadius;
    pinchRadius.setFromFloat(pCollidable->m_pinchDetectionRadius);
    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    hkVector4f* velocities = simClothInstance->m_particlePositionsPrevious.begin();
    // Q14: Group indices use the same 16-bit range as the particle indices.
    const int numGroups = (unsigned short)(particles.getSize() / 4);
    unsigned short i;
    for (i = 0; i < numGroups; i++)
    {
        hkVector4f contactNormals[4];
        hkVector4f particleRadii;
        particleRadii.load<4>(&radii[i * 4]);
        uint16_t particleIndices[4];
        particleIndices[0] = particleIndexPtr[0];
        particleIndices[1] = particleIndexPtr[1];
        particleIndices[2] = particleIndexPtr[2];
        particleIndices[3] = particleIndexPtr[3];
        particleIndexPtr += 4;
        const hkVector4f& position0 = positions[particleIndices[0]];
        const hkVector4f& position1 = positions[particleIndices[1]];
        const hkVector4f& position2 = positions[particleIndices[2]];
        const hkVector4f& position3 = positions[particleIndices[3]];
        hkVector4f particlePositions[4];
        particlePositions[0] = position0;
        particlePositions[1] = position1;
        particlePositions[2] = position2;
        particlePositions[3] = position3;
        hkVector4f contactPoints[4];
        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals,
                                signedDistances);
        signedDistances.sub(particleRadii);
        hkVector4f pinchRadii;
        pinchRadii.setAll(pinchRadius);
        signedDistances.sub(pinchRadii);
        hkVector4f particleFrictions;
        particleFrictions.load<4>(&frictions[i * 4]);
        const hkVector4fComparison inPinchRange = signedDistances.lessZero();
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_X>())
        {
            contactHandler.handle1Contact(particleIndices[0], signedDistances(0), pCollidable, contactPoints[0],
                                          contactNormals[0], particleRadii.getComponent<0>(),
                                          particleFrictions.getComponent<0>(), positions + particleIndices[0],
                                          velocities + particleIndices[0], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
        {
            contactHandler.handleRemainingContact(particleIndices[1], signedDistances(1), pCollidable, contactPoints[1],
                                                  contactNormals[1], particleRadii.getComponent<1>(),
                                                  particleFrictions.getComponent<1>(), positions + particleIndices[1],
                                                  velocities + particleIndices[1], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
        {
            contactHandler.handleRemainingContact(particleIndices[2], signedDistances(2), pCollidable, contactPoints[2],
                                                  contactNormals[2], particleRadii.getComponent<2>(),
                                                  particleFrictions.getComponent<2>(), positions + particleIndices[2],
                                                  velocities + particleIndices[2], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_W>())
        {
            contactHandler.handleRemainingContact(particleIndices[3], signedDistances(3), pCollidable, contactPoints[3],
                                                  contactNormals[3], particleRadii.getComponent<3>(),
                                                  particleFrictions.getComponent<3>(), positions + particleIndices[3],
                                                  velocities + particleIndices[3], timestep);
        }
    }

    // Q14: Bind the narrowed particle count by reference for the scalar loop.
    const unsigned short& numRemaining = (unsigned short)(particles.getSize() & 3);
    for (i = 0; i < numRemaining; i++)
    {
        hkVector4f contactNormal;
        hkVector4f contactPoint;
        const unsigned short particleIndex = *particleIndexPtr++;
        hkSimdFloat32 particleRadius;
        particleRadius.load<1>(&simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(simClothInstance->m_particlePositions[particleIndex], particleRadius, particleIndex,
                               contactPoint, contactNormal, signedDistance);
        signedDistance.sub(particleRadius);
        signedDistance.sub(pinchRadius);
        if (signedDistance.getReal() >= 0.0f)
        {
            continue;
        }
        hkSimdFloat32 particleFriction;
        particleFriction.setFromFloat(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction);
        contactHandler.handle1Contact(particleIndex, signedDistance.getReal(), pCollidable, contactPoint, contactNormal,
                                      particleRadius, particleFriction,
                                      &simClothInstance->m_particlePositions[particleIndex],
                                      &simClothInstance->m_particlePositionsPrevious[particleIndex], timestep);
    }
}
}   // namespace f4m_142029080
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142029860
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142029860 {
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

class hclConvexGeometryShape : public hclShape
{
public:
	hclConvexGeometryShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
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
void _collideAndSolveSingleCollidable<hclConvexGeometryShape, hclRegularContactHandler>(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii, const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	
	hkSimdFloat32 timestep; timestep.m_real = _mm_set1_ps(timestepf);
	hclShape::hclShapeBufferStorage buffer;
	const hclConvexGeometryShape* shape = static_cast<const hclConvexGeometryShape*>(pCollidable->m_shape);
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
}   // namespace f4m_142029860
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
