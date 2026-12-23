// src/f4staging/f4blk_141dd0000_a_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ddab90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ddab90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long DAT_145b02f18;
extern const char DAT_142e45c18[];
extern const char DAT_142c630d0[];
extern const __m128 DAT_142c68f70;
extern const __m128 DAT_142e45c30;

// src: hk2014_1_0_r1 hkMonitorStream.h/.inl (no shared header)
struct hkMonitorStream141ddab90
{
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
        void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
    };

    TimerCommand* getEnd() { return m_end; }
    TimerCommand* getCapacityMinus16() { return m_capacityMinus16; }
    bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    void setEnd(TimerCommand* ptr) { m_end = ptr; }

    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
};

class hclSimClothData
{
public:
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        unsigned char m_pinchDetectionEnabled;
        unsigned char m_landscapeCollisionEnabled;
        unsigned char m_transferMotionEnabled;
        unsigned char unk1f;
    };

    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };

    hkReferencedObject unk00;
    OverridableSimulationInfo m_simulationInfo;
    const char* m_name;
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;
    hkArray<int, hkContainerHeapAllocator> m_fixedParticles;
    hkArray<int, hkContainerHeapAllocator> m_triangleIndices;
    hkArray<int, hkContainerHeapAllocator> m_triangleFlips;
    float m_totalMass;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    hkArray<int, hkContainerHeapAllocator> m_perInstanceCollidables;
    hkArray<int, hkContainerHeapAllocator> m_staticConstraintSets;
    hkArray<int, hkContainerHeapAllocator> m_antiPinchConstraintSets;
    hkArray<int, hkContainerHeapAllocator> m_simClothPoses;
    hkArray<int, hkContainerHeapAllocator> m_actions;
    hkArray<int, hkContainerHeapAllocator> m_staticCollisionMasks;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;

    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;

    // src: PC_PDB_2019 0x141ddab90
    void updateAabbs();
};

// src: PC_PDB_2019 0x141ddab90
void hclSimClothInstance::updateAabbs()
{
    hkMonitorStream141ddab90* stream = static_cast<hkMonitorStream141ddab90*>(TlsGetValue(DAT_145b02f18));
    if (stream->memoryAvailable())
    {
        hkMonitorStream141ddab90::TimerCommand* command = stream->getEnd();
        command->m_commandAndMonitor = DAT_142e45c18;
        command->setTime();
        stream->setEnd(command + 1);
    }

    hkAabb particlesAabb;
    hkAabb landscapeAabb;
    hkAabb collisionAabb;
    particlesAabb.setEmpty();
    collisionAabb.setEmpty();
    landscapeAabb.setEmpty();

    const int numParticles = m_particlePositions.getSize();
    const hkVector4f* positions = m_particlePositions.begin();
    const hkVector4f* previousPositions = m_particlePositionsPrevious.begin();
    __m128 scaleHalf = DAT_142c68f70;
    __m128 scaleFar = DAT_142e45c30;
    const hclSimClothData::ParticleData* particleDatas = m_simClothData->m_particleDatas.begin();
    const int* collisionMasks = m_simClothData->m_staticCollisionMasks.begin();

    for (int index = 0; index < numParticles; ++index)
    {
        __m128 position = positions->m_quad;
        const int collisionMask = *collisionMasks;
        particlesAabb.m_min.m_quad = _mm_min_ps(particlesAabb.m_min.m_quad, position);
        particlesAabb.m_max.m_quad = _mm_max_ps(particlesAabb.m_max.m_quad, position);
        if (collisionMask != 0 || 0.0f != particleDatas->m_invMass)
        {
            __m128 previousPosition = previousPositions->m_quad;
            __m128 delta = _mm_sub_ps(position, previousPosition);
            __m128 scaledHalf = _mm_mul_ps(delta, scaleHalf);
            __m128 scaledFar = _mm_mul_ps(delta, scaleFar);
            __m128 candidateHalf = _mm_add_ps(scaledHalf, previousPosition);
            __m128 candidateFar = _mm_add_ps(scaledFar, previousPosition);

            collisionAabb.m_min.m_quad = _mm_min_ps(collisionAabb.m_min.m_quad, candidateHalf);
            collisionAabb.m_max.m_quad = _mm_max_ps(collisionAabb.m_max.m_quad, candidateHalf);
            collisionAabb.m_min.m_quad = _mm_min_ps(collisionAabb.m_min.m_quad, candidateFar);
            collisionAabb.m_max.m_quad = _mm_max_ps(collisionAabb.m_max.m_quad, candidateFar);
            if (collisionMask < 0)
            {
                landscapeAabb.m_min.m_quad = _mm_min_ps(landscapeAabb.m_min.m_quad, candidateHalf);
                landscapeAabb.m_max.m_quad = _mm_max_ps(landscapeAabb.m_max.m_quad, candidateHalf);
                landscapeAabb.m_min.m_quad = _mm_min_ps(landscapeAabb.m_min.m_quad, candidateFar);
                landscapeAabb.m_max.m_quad = _mm_max_ps(landscapeAabb.m_max.m_quad, candidateFar);
            }
        }
        ++positions;
        ++previousPositions;
        ++particleDatas;
        ++collisionMasks;
    }

    const hclSimClothData::OverridableSimulationInfo& simulationInfo = getSimulationInfo();
    hkVector4f tolerance;
    tolerance.setAll(simulationInfo.m_collisionTolerance);

    m_particlesAabb.m_min = particlesAabb.m_min;
    m_particlesAabb.m_max = particlesAabb.m_max;

    landscapeAabb.m_max.setAdd(landscapeAabb.m_max, tolerance);
    landscapeAabb.m_min.setSub(landscapeAabb.m_min, tolerance);
    collisionAabb.m_max.setAdd(collisionAabb.m_max, tolerance);
    collisionAabb.m_min.setSub(collisionAabb.m_min, tolerance);

    m_landscapeCollisionParticlesAabb.m_min = landscapeAabb.m_min;
    m_landscapeCollisionParticlesAabb.m_max = landscapeAabb.m_max;
    m_collisionParticlesAabb.m_min = collisionAabb.m_min;
    m_collisionParticlesAabb.m_max = collisionAabb.m_max;

    if (stream->memoryAvailable())
    {
        hkMonitorStream141ddab90::TimerCommand* command = stream->getEnd();
        command->m_commandAndMonitor = DAT_142c630d0;
        command->setTime();
        stream->setEnd(command + 1);
    }
}
}   // namespace f4m_141ddab90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
