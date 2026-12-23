// src/f4staging/f4blk_142020000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142025fc0
namespace f4m_142025fc0 {
// src: PDB 1.10.155 (class, members, offsets and size 0x180; gaps named by their offset)
class hclSimClothData : public hkReferencedObject
{
public:
    // src: PDB 1.10.155 (struct, members and size 0x10)
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };

    unsigned char unknown010[0x28];
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;
    unsigned char unknown048[0xe0];
    unsigned short m_minPinchedParticleIndex;
    unsigned short m_maxPinchedParticleIndex;
    unsigned char unknown12c[0x54];
};

// src: PDB 1.10.155 (class, members, offsets and size 0x30)
class hclContactPointSet
{
public:
    // src: PDB 1.10.155 (struct, members and size 0x30)
    struct ContactPoint
    {
        hkVector4f m_contactPoint;
        hkVector4f m_contactNormal;
        hkVector4f m_contactVelocity;
    };

    ContactPoint* m_contactPoints;
    unsigned short* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    signed char* m_contactPinchPriority;
    int m_numContactPoints;
};

// src: PDB 1.10.155 (class, members, offsets and size 0x1e0; gaps named by their offset)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    unsigned char unknown038[0x150];
    hclContactPointSet m_contactPointSet;
    unsigned char unknown1b8[0x28];
};

// src: PDB 1.10.155 0x142025fc0
void _solveEnabledCachedContactsCPU(hclSimClothInstance* simClothInstance, float timestep)
{
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const unsigned short firstParticleIndex = simClothData->m_minPinchedParticleIndex;
    const unsigned short lastParticleIndex = simClothData->m_maxPinchedParticleIndex;

    for (unsigned short particleIndex = firstParticleIndex; particleIndex <= lastParticleIndex; ++particleIndex)
    {
        unsigned short contactIndex = (unsigned short)(particleIndex - firstParticleIndex);   // the contact index relative to the first particle, used by the enabled test and the contact point (the PDB lists no such local)
        if (!simClothInstance->m_contactPointSet.m_contactEnabled[contactIndex])
            continue;

        const hclContactPointSet::ContactPoint& contactPoint = simClothInstance->m_contactPointSet.m_contactPoints[contactIndex];
        hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
        hkVector4f& particlePositionPrevious = simClothInstance->m_particlePositionsPrevious[particleIndex];
        hkVector4f previousPosition = particlePositionPrevious;   // Q14: a copy of the previous position, kept for the bytes (the PDB lists no such local); 314 B with it (exact), 307 B reading the previous position through its reference
        const hclSimClothData::ParticleData& particleData = simClothData->m_particleDatas[particleIndex];

        hkVector4f offsetFromContact;
        offsetFromContact.setSub(particlePosition, contactPoint.m_contactPoint);
        const hkSimdFloat32 offsetAlongNormal = offsetFromContact.dot<3>(contactPoint.m_contactNormal);

        hkSimdFloat32 radius;
        radius.setFromFloat(particleData.m_radius);
        hkVector4f newParticlePosition;
        newParticlePosition.setAddMul(particlePosition, contactPoint.m_contactNormal, radius - offsetAlongNormal);

        hkVector4f motion;
        motion.setSub(newParticlePosition, previousPosition);
        hkVector4f timeScaledVelocity;
        timeScaledVelocity.setMul(contactPoint.m_contactVelocity, hkSimdFloat32(timestep));
        motion.sub(timeScaledVelocity);
        const hkSimdFloat32 motionAlongNormal = motion.dot<3>(contactPoint.m_contactNormal);

        hkVector4f newParticlePositionPrevious;
        newParticlePositionPrevious.setSubMul(motion, contactPoint.m_contactNormal, motionAlongNormal);
        newParticlePositionPrevious.mul(hkSimdFloat32(particleData.m_friction));
        particlePosition = newParticlePosition;
        newParticlePositionPrevious.add(previousPosition);

        particlePositionPrevious = newParticlePositionPrevious;
    }
}
}   // namespace f4m_142025fc0
