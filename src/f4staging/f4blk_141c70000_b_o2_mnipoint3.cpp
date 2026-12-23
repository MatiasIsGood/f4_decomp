// src/f4staging/f4blk_141c70000_b_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x141c7b5e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7b5e0 {
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3& operator+=(NiPoint3& a, const NiPoint3& b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

namespace BSRandom { float Float(float afMin, float afMax); }

class NiParticleInfo
{
public:
    NiPoint3 m_kVelocity;          // 00
    float m_fAge;                  // 0c
    float m_fLifeSpan;             // 10
    float m_fLastUpdate;           // 14
    unsigned short m_usGeneration; // 18
    unsigned short m_usCode;       // 1a
    unsigned char alignmentPadding[4];
};

class NiParticlesData : public NiRefObject
{
public:
    unsigned int geometryGroup;
    unsigned short m_usVertices;
    unsigned char remainingParticleData[0x7a];
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class NiPSysFieldModifier : public NiRefObject
{
public:
    BSFixedString name;
    unsigned int order;
    void* particleSystem;
    bool active;
    void* fieldObject;
    float m_fMagnitude;
    float attenuation;
    bool useMaxDistance;
    float maxDistance;
    float maxDistanceSquared;
};

class NiPSysTurbulenceFieldModifier : public NiPSysFieldModifier
{
public:
    void UpateNoAttenuationNoDistance(float, NiPSysData* pkData);
    float m_fFrequency;
    float m_fFrequencyUpdateTime;
    float m_fLastUpdateTime;
};
// src: PC_PDB_2019 0x141c7b5e0
void NiPSysTurbulenceFieldModifier::UpateNoAttenuationNoDistance(float, NiPSysData* pkData)
{
    for (unsigned short us = 0; us < pkData->m_usVertices; us++)
    {
        NiParticleInfo* pkInfo = &pkData->m_pkParticleInfo[us];
        float fX = BSRandom::Float(-1.0f, 1.0f);
        float fY = BSRandom::Float(-1.0f, 1.0f);
        float fZ = BSRandom::Float(-1.0f, 1.0f);
        const float magnitude = m_fMagnitude;
        NiPoint3 delta(magnitude * fX, magnitude * fY, magnitude * fZ);
        delta += pkInfo->m_kVelocity;
        pkInfo->m_kVelocity = delta;
    }
}
}   // namespace f4m_141c7b5e0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
