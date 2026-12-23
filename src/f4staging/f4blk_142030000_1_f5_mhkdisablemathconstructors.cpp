// src/f4staging/f4blk_142030000_1_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142031890
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142031890 {
#define HK_DISABLE_MATH_CONSTRUCTORS

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	inline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	inline ~hkLocalArray()
	{
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

class hclShape
{
public:
	uint64_t unk00;
	uint64_t unk08;
};

class hclTaperedCapsuleShape : public hclShape
{
public:
	class BoundingVolume
	{
	public:
		BoundingVolume(const hclTaperedCapsuleShape& shape, const hkSimdFloat32& radius, const hkTransformf& transform);

		// Q14: stand-in inline member (the real test is inlined in the game): the particle lies inside the volume's box
		inline bool canCollide(const hkVector4f& position) const
		{
			return m_aabb.containsPoint(position) != 0;
		}

		hkAabb m_aabb;
	};
};

class hclCollidable
{
public:
	uint64_t unk00;
	uint64_t unk08;
	const char* m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	hkReal m_pinchDetectionRadius;
	const hclShape* m_shape;
};

class hclSimClothData
{
public:
	struct ParticleData
	{
		hkReal m_mass;
		hkReal m_invMass;
		hkReal m_radius;
		hkReal m_friction;
	};

	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	hkArray<ParticleData> m_particleDatas;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	uint64_t unk98;
	uint64_t unkA0;
	uint64_t unkA8;
	uint64_t unkB0;
	uint64_t unkB8;
	uint64_t unkC0;
	uint64_t unkC8;
	uint64_t unkD0;
	uint64_t unkD8;
	uint64_t unkE0;
	uint64_t unkE8;
	uint64_t unkF0;
	hkArray<hkUint32> m_staticCollisionMasks;
	hkArray<hkBool> m_perParticlePinchDetectionEnabledFlags;
	uint64_t unk118;
	uint64_t unk120;
	hkUint16 m_minPinchedParticleIndex;
	hkUint16 m_maxPinchedParticleIndex;
	hkUint32 m_maxCollisionPairs;
	hkReal m_maxParticleRadius;
};

struct hclPinchedContactData
{
	hkVector4f m_contactPoint;
	hkVector4f m_contactNormal;
	hkVector4f m_collidableVelocity;
};

struct hclContactPointSet
{
	hclPinchedContactData* m_contactData;
	uint64_t unk08;
	hkBool* m_isPinched;
	hkBool* m_wasContacted;
	hkInt8* m_priorities;
	uint64_t unk28;
};

class hclSimClothInstance
{
public:
	uint64_t unk00;
	uint64_t unk08;
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
	hkArray<hkVector4f> m_particleNormals;
	hkAabb m_particlesAabb;
	hkAabb m_collisionParticlesAabb;
	hkAabb m_landscapeCollisionParticlesAabb;
	hkArray<hkUint64> m_constraintInstanceDatas;
	hkArray<hkUint64> m_antiPinchConstraintInstanceDatas;
	hkArray<hclCollidable*> m_instanceCollidables;
	hkArray<const hclCollidable*> m_worldCollidables;
	hclCollidable* m_landscapePlanes;
	void* m_landscapeTriangles;
	void* m_landscapeConvexes;
	float m_lastTimeStepUsed;
	float m_effectiveGlobalDampingInv;
	hkArray<const void*> m_actions;
	hkTransformf m_previousTransferWorldFromModel;
	hkVector4f* m_forceAccumulator;
	hkArray<const void*> m_allActions;
	hkArray<int> m_allActionIds;
	hclContactPointSet m_contactPointSet;
	int m_runtimeCollidablesSize;
	int m_runtimeCollidablesCapacity;
	hclCollidable* m_runtimeCollidables;
};

class hclPinchedContactHandlerCPU
{
public:
	hkBool* m_isPinched;
	hkBool* m_wasContacted;
	hkInt8* m_priorities;
	hclPinchedContactData* m_contactData;
	hkUint16 m_firstParticle;
};

class hclRegularContactHandler
{
};

void hclSinkParticle(hkUint16 particleIndex, hkReal radius, hkReal friction, hkReal timestep);
void hclSinkHandler(const hkBool* isPinched, const hkBool* wasContacted, const hkInt8* priorities, const hclPinchedContactData* contactData, hkUint16 firstParticle);

// Q14: stand-in body (the game's own body is matched separately): it only reads the particle lists
void FUN_142027560(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	hclSinkHandler(contactHandler.m_isPinched, contactHandler.m_wasContacted, contactHandler.m_priorities, contactHandler.m_contactData, contactHandler.m_firstParticle);
	for (int i = 0; i < particles.getSize(); i++)
	{
		hclSinkParticle(particles[i], radii[i], frictions[i], timestepf);
	}
}

// Q14: stand-in body (the game's own body is matched separately): it only reads the particle lists
void FUN_142027c60(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	for (int i = 0; i < particles.getSize(); i++)
	{
		hclSinkParticle(particles[i], radii[i], frictions[i], timestepf);
	}
}


// src: PC_PDB_2019 0x142031890
template <typename TShape>
void _collectParticles(int collidableIndex, bool dynamic, hclSimClothInstance* simClothInstance, float timestep, bool collidablePinchDetectionEnabled, bool doPinchDetection)
{
	const hclSimClothData* simClothData = simClothInstance->m_simClothData;
	const int numParticles = simClothData->m_particleDatas.getSize();
	const hclCollidable* collidable = &simClothInstance->m_runtimeCollidables[collidableIndex];

	typename TShape::BoundingVolume boundingVol(*static_cast<const TShape*>(collidable->m_shape), hkSimdFloat32::fromFloat(simClothData->m_maxParticleRadius), collidable->m_transform);

	hkUint32 mask = 0;
	if (!dynamic)
	{
		mask = 1 << hkMath::min2(collidableIndex, 30);
	}

	hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
	hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
	int numNonPinch = 0;

	if (collidablePinchDetectionEnabled && doPinchDetection)
	{
		hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
		hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
		int numPinch = 0;
		if (!dynamic)
		{
			const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
			const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
			const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
			for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++masks, ++pinchFlags)
			{
				if ((*masks & mask) && boundingVol.canCollide(*positions))
				{
					if (*pinchFlags)
						pinchIndices[numPinch++] = p;
					else
						nonPinchIndices[numNonPinch++] = p;
				}
			}
		}
		else
		{
			const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
			const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
			const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
			for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++pinchFlags, ++particleDatas)
			{
				if (boundingVol.canCollide(*positions) && particleDatas->m_invMass != 0.0f)
				{
					if (*pinchFlags)
						pinchIndices[numPinch++] = p;
					else
						nonPinchIndices[numNonPinch++] = p;
				}
			}
		}

		collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
		collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

		if ((unsigned int)numPinch > 0)
		{
			hclPinchedContactHandlerCPU pinchedContactHandler;
			pinchedContactHandler.m_isPinched = simClothInstance->m_contactPointSet.m_isPinched;
			pinchedContactHandler.m_wasContacted = simClothInstance->m_contactPointSet.m_wasContacted;
			pinchedContactHandler.m_priorities = simClothInstance->m_contactPointSet.m_priorities;
			pinchedContactHandler.m_contactData = simClothInstance->m_contactPointSet.m_contactData;
			pinchedContactHandler.m_firstParticle = simClothData->m_minPinchedParticleIndex;
			const int numParticlesToSolve = collectedPinchEnabledParticles.getSize();
			hkLocalArray<hkReal> radii(numParticlesToSolve);
			hkLocalArray<hkReal> frictions(numParticlesToSolve);
			radii.setSizeUnchecked(numParticlesToSolve);
			frictions.setSizeUnchecked(numParticlesToSolve);
			hkUint16 i = 0;
			if (numParticlesToSolve > 0)
			{
				const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
				for (; i < numParticlesToSolve; ++i)
				{
					const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[i]];
					radii[i] = particleData.m_radius;
					frictions[i] = particleData.m_friction;
				}
			}
			FUN_142027560(collidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
		}
	}
	else
	{
		if (!dynamic)
		{
			const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
			const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
			for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++masks)
			{
				if ((*masks & mask) && boundingVol.canCollide(*positions))
					nonPinchIndices[numNonPinch++] = p;
			}
		}
		else
		{
			const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
			const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
			for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas, ++positions)
			{
				if (boundingVol.canCollide(*positions) && particleDatas->m_invMass != 0.0f)
					nonPinchIndices[numNonPinch++] = p;
			}
		}
		collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
	}

	if ((unsigned int)numNonPinch > 0)
	{
		hclRegularContactHandler regularContactHandler;
		const int numParticlesToSolve = collectedNonPinchEnabledParticles.getSize();
		hkLocalArray<hkReal> radii(numParticlesToSolve);
		hkLocalArray<hkReal> frictions(numParticlesToSolve);
		radii.setSizeUnchecked(numParticlesToSolve);
		frictions.setSizeUnchecked(numParticlesToSolve);
		if (numParticlesToSolve > 0)
		{
			const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
			for (hkUint16 i = 0; i < numParticlesToSolve; ++i)
			{
				const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[i]];
				radii[i] = particleData.m_radius;
				frictions[i] = particleData.m_friction;
			}
		}
		FUN_142027c60(collidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
	}
}

template void _collectParticles<hclTaperedCapsuleShape>(int collidableIndex, bool dynamic, hclSimClothInstance* simClothInstance, float timestep, bool collidablePinchDetectionEnabled, bool doPinchDetection);
}   // namespace f4m_142031890
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
