// src/f4staging/f4blk_141ec0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ec23e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec23e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclCollidable : public hkReferencedObject { public: hkStringPtr m_name; };
extern int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

class hclSimClothData : public hkReferencedObject {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
    struct CollidablePinchingData { hkBool m_pinchDetectionEnabled; signed char m_pinchDetectionPriority; float m_pinchDetectionRadius; };
    char simulationInfoAndName[40];
    hkArray<ParticleData> m_particleDatas;
    char topologyAndTransforms[96];
    hkArray<const hclCollidable*> m_perInstanceCollidables;
    char constraintSetsPosesAndActions[64];
    hkArray<unsigned> m_staticCollisionMasks;
    hkArray<hkBool> m_perParticlePinchDetectionEnabledFlags;
    hkArray<CollidablePinchingData> m_collidablePinchingDatas;
    unsigned short m_minPinchedParticleIndex, m_maxPinchedParticleIndex;
    unsigned m_maxCollisionPairs;
    void addPerInstanceCollidable(const hclCollidable*, const hkArray<unsigned short>&, hkBool, signed char, float);
};

// src: PC_PDB_2019 0x141ec23e0
void hclSimClothData::addPerInstanceCollidable(const hclCollidable* templateCollidable,
    const hkArray<unsigned short>& collidingParticles, hkBool pinchDetectionEnabled,
    signed char pinchDetectionPriority, float pinchDetectionRadius) {
    int index = m_perInstanceCollidables.getSize();
    m_perInstanceCollidables.pushBack(templateCollidable);
    templateCollidable->addReference();
    CollidablePinchingData pinchingData;
    pinchingData.m_pinchDetectionEnabled = pinchDetectionEnabled;
    pinchingData.m_pinchDetectionPriority = pinchDetectionPriority;
    pinchingData.m_pinchDetectionRadius = pinchDetectionRadius;
    m_collidablePinchingDatas.pushBack(pinchingData);
    unsigned short count = (unsigned short)m_particleDatas.getSize();
    m_staticCollisionMasks.setSize(count, 0);
    if (index < 30) {
        unsigned mask = 1u << index;
        for (int i = 0; i < collidingParticles.getSize(); ++i) {
            unsigned short p = collidingParticles[i];
            if (m_particleDatas[p].m_mass != 0) {
                m_staticCollisionMasks[p] |= mask;
                ++m_maxCollisionPairs;
            }
        }
    } else {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Per-instance collidable " << templateCollidable->m_name
                 << " will collide with all particles as maximum number of per-instance collidables with a particle selection reached.";
            FUN_1416ddfb0(0x8abb34a3, assertBuf, "SimCloth\\hclSimClothData.cpp", 217);
        }
        for (unsigned short p = 0; p < count; ++p) {
            if (m_particleDatas[p].m_mass != 0) {
                m_staticCollisionMasks[p] |= 1u << 30;
                ++m_maxCollisionPairs;
            }
        }
    }
}
}   // namespace f4m_141ec23e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
