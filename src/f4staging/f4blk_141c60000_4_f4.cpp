// src/f4staging/f4blk_141c60000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c64180
namespace f4m_141c64180 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

void* NiMalloc(size_t size);

class NiParticleInfo {
public:
    NiParticleInfo();
    static void* operator new[](size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
    unsigned short m_usIndex;
    unsigned short m_usFlags;
};

class NiParticlesData {
public:
    NiParticlesData(unsigned short maxParticles);
    virtual ~NiParticlesData();

private:
    unsigned char m_particleCounts[0xc];

protected:
    unsigned short m_usActive;

private:
    unsigned char m_particleArrays[0x42];

protected:
    float* m_pfRotationAngles;

private:
    unsigned char m_particleState[0x30];
};

class NiPSysData : public NiParticlesData {
public:
    NiPSysData(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations);

private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

static_assert(sizeof(NiParticleInfo) == 0x20, "particle info layout");
static_assert(sizeof(NiParticlesData) == 0x90, "particle data base layout");
static_assert(sizeof(NiPSysData) == 0xa8, "particle data layout");

// src: PC_PDB_2019 0x141c64180
NiPSysData::NiPSysData(unsigned short usMaxNumParticles, bool, bool bHasRotations)
    : NiParticlesData(usMaxNumParticles), m_pkParticleInfo(nullptr), m_pfRotationSpeeds(nullptr),
      m_usNumAddedParticles(0), m_usAddedParticlesBase(0) {
    if (bHasRotations) {
        m_pfRotationAngles = static_cast<float*>(NiMalloc(usMaxNumParticles * sizeof(float)));
        memset(m_pfRotationAngles, 0, usMaxNumParticles * sizeof(float));
        m_pfRotationSpeeds = static_cast<float*>(NiMalloc(usMaxNumParticles * sizeof(float)));
        memset(m_pfRotationSpeeds, 0, usMaxNumParticles * sizeof(float));
    }
    m_pkParticleInfo = new NiParticleInfo[usMaxNumParticles];
    m_usActive = 0;
}
}   // namespace f4m_141c64180
