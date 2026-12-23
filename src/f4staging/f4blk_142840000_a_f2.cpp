// src/f4staging/f4blk_142840000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include "NiPoint3.h"
#include <math.h>
#include <stddef.h>

// @f4 0x14284a3f0
namespace f4m_14284a3f0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x, y, z;
};

namespace BSRandom {
    float Float(float fMin, float fMax);
    int Int(int iMin, int iMax);
}

extern const float DAT_1438c9374;  // DEG_TO_RAD

inline float DegToRad(float fDegrees) { return DAT_1438c9374 * fDegrees; }

// The emitter settings of a particle shader property (layout as used here).
class BSParticleShaderProperty {
public:
    char pad000[0x74];
    float fParticleSize;            // 74
    float fParticleSizeVariance;    // 78
    float fParticleScaleBase;       // 7C
    float fParticleScaleVariance;   // 80
    char pad084[0xa8 - 0x84];
    float fRotationInitial;         // A8
    float fRotationInitialVariance; // AC
    float fRotationSpeed;           // B0
    float fRotationSpeedVariance;   // B4
    char pad0b8[0x15c - 0xb8];
    int iTextureCountU;             // 15C
    int iTextureCountV;             // 160
};

class BSParticleShaderEmitter : public NiRefObject {
public:
    struct TextureAnimInfo {
        float fCurrentFrame;
        unsigned int uiTotalFrames;
    };

    struct ParticleData {
        NiPoint3 kPosition;          // 00
        float fAge;                  // 0C
        NiPoint3 kVelocity;          // 10
        float fSize;                 // 1C
        float fRotation;             // 20
        float fRotationSpeed;        // 24
        float fScale;                // 28
        unsigned char ucTextureU;    // 2C
        unsigned char ucTextureV;    // 2D
        unsigned short usFlags;      // 2E
    };

    void InitParticleData();

    BSParticleShaderProperty* pProperty;  // 10
    unsigned short uiEmitterType;         // 18
    unsigned short uiParticleCount;       // 1A
    float fAlpha;                         // 1C
    float fGenerateRemainder;             // 20
    float fMaxParticleRatio;              // 24
    TextureAnimInfo* pTextureAnims;       // 28
    ParticleData InstanceDataA[78];       // 30
};

// src: PC_PDB_2019 0x14284a3f0
void BSParticleShaderEmitter::InitParticleData()
{
    BSParticleShaderProperty* pProp = pProperty;
    float fSizeVariance = pProp->fParticleSizeVariance / pProp->fParticleSize;
    float fScaleVariance = 0.0f;
    if (pProp->fParticleScaleBase != 0.0f)
        fScaleVariance = pProp->fParticleScaleVariance / pProp->fParticleScaleBase;
    float fRotationMin = pProp->fRotationInitial - pProp->fRotationInitialVariance;
    float fRotationMax = pProp->fRotationInitial + pProp->fRotationInitialVariance;
    float fRotationSpeedMin = pProp->fRotationSpeed - pProp->fRotationSpeedVariance;
    float fRotationSpeedMax = pProp->fRotationSpeed + pProp->fRotationSpeedVariance;
    int iTextureCountU = pProp->iTextureCountU;
    int iTextureCountV = pProp->iTextureCountV;

    for (unsigned int i = 0; i < 78; ++i) {
        InstanceDataA[i].kPosition.x = FLT_MAX;
        InstanceDataA[i].kPosition.y = FLT_MAX;
        InstanceDataA[i].kPosition.z = FLT_MAX;
        InstanceDataA[i].fAge = -10000.0f;
        InstanceDataA[i].kVelocity.x = 0.0f;
        InstanceDataA[i].kVelocity.y = 0.0f;
        InstanceDataA[i].kVelocity.z = 0.0f;
        InstanceDataA[i].fSize = BSRandom::Float(1.0f - fSizeVariance, 1.0f + fSizeVariance);
        InstanceDataA[i].fRotation =
            DegToRad(BSRandom::Float(fRotationMin, fRotationMax));
        InstanceDataA[i].fRotationSpeed = DegToRad(BSRandom::Float(fRotationSpeedMin, fRotationSpeedMax));
        InstanceDataA[i].fScale = BSRandom::Float(1.0f - fScaleVariance, 1.0f + fScaleVariance);
        InstanceDataA[i].usFlags = 0;
        InstanceDataA[i].ucTextureU = static_cast<unsigned char>(BSRandom::Int(0, iTextureCountU));
        InstanceDataA[i].ucTextureV = static_cast<unsigned char>(BSRandom::Int(0, iTextureCountV));
    }
    uiParticleCount = 0;
}
}   // namespace f4m_14284a3f0

// @f4 0x14284a5e0
namespace f4m_14284a5e0 {
extern "C"
{
    extern const float DAT_142c48d68;
    extern const float DAT_143848f0c;
}

// src: PDB 1.10.155
struct BSParticleShaderProperty
{
    unsigned char pad00[0x70];
    bool bWorldspace;
    unsigned char pad71[3];
    float fLifetime;
    unsigned char pad78[0x4c];
    unsigned int uiEndFrame;
    unsigned int uiLoopStartFrame;
    unsigned int uiLoopStartVar;
    unsigned char padD0[0x8c];
    unsigned int uiTextureCountX;
};

struct NiAVObject;

// src: PDB 1.10.155
class BSParticleShaderEmitter : public NiRefObject
{
public:
    // src: PDB 1.10.155
    struct ParticleData
    {
        float fXPos;
        float fYPos;
        float fZPos;
        float fAge;
        float fXVel;
        float fYVel;
        float fZVel;
        float fLifeAdjust;
        float fRotationStart;
        float fRotationSpeed;
        float fSpeedMult;
        unsigned char ucTexCoord[2];
        unsigned char pad2E[2];
    };

    // src: PDB 1.10.155
    struct TextureAnimInfo
    {
        float fCurrentFrame;
        unsigned int usTotalFrames;
    };

    virtual NiAVObject* GetBoundsObject();
    virtual bool Generate(bool bWorldspace, NiPoint3* vectPosition, NiPoint3* vectNormal);

    BSParticleShaderProperty* pProperty;
    unsigned short uiEmitterType;
    unsigned short uiParticleCount;
    float fAlpha;
    float fGenerateRemainder;
    float fMaxParticleRatio;
    TextureAnimInfo* pTextureAnims;
    ParticleData InstanceDataA[78];

private:
    void InitParticle(unsigned int uiIndex, NiPoint3& vectPosition, NiPoint3& vectNormal);

public:
    void UpdateParticles(float afDelta);
};

namespace BSRandom
{
    // src: PDB 1.10.155
    unsigned int UnsignedInt(unsigned int uiMin, unsigned int uiMax);
}

// src: PDB 1.10.155
class NiParticles
{
public:
    static void RecordParticleUpdate(unsigned int uiParticleCount);
};

// src: PC_PDB_2019 0x14284a5e0
void BSParticleShaderEmitter::UpdateParticles(float afDelta)
{
    const unsigned int particleLimit = 78;
    float scaledParticleCount = fMaxParticleRatio * (float)particleLimit;
    scaledParticleCount *= DAT_143848f0c;
    unsigned int maxParticleCount = (unsigned int)(__int64)scaledParticleCount;
    if (maxParticleCount > particleLimit)
        maxParticleCount = particleLimit;

    const float absoluteDelta = fabsf(afDelta);
    const float invalidPosition = DAT_142c48d68;
    float emission = ((absoluteDelta / pProperty->fLifetime) * (float)maxParticleCount) + fGenerateRemainder;
    __int64 particlesToGenerate = (__int64)emission;
    fGenerateRemainder = emission - (float)(unsigned int)particlesToGenerate;

    unsigned int particleIndex = 0;
    ParticleData* particle = InstanceDataA;
    do
    {
        const float updatedAge = afDelta + particle->fAge;
        if (updatedAge < 0.0f || updatedAge * particle->fLifeAdjust > pProperty->fLifetime)
        {
            if (particle->fXPos != invalidPosition)
            {
                particle->fXPos = 3.402823466e+38f;
                particle->fYPos = 3.402823466e+38f;
                particle->fZPos = 3.402823466e+38f;
                particle->fAge = -10000.0f;
                particle->fXVel = 0.0f;
                particle->fYVel = 0.0f;
                particle->fZVel = 0.0f;
                --uiParticleCount;
            }
            if ((unsigned int)particlesToGenerate != 0 && uiParticleCount < maxParticleCount)
            {
                particlesToGenerate = (unsigned int)particlesToGenerate - 1;
                NiPoint3 vectNormal;
                NiPoint3 vectPosition;
                if (Generate(pProperty->bWorldspace, &vectPosition, &vectNormal))
                {
                    InitParticle(particleIndex, vectPosition, vectNormal);
                    ++uiParticleCount;
                }
            }
        }
        else
        {
            particle->fAge = updatedAge;
        }
        ++particleIndex;
        ++particle;
    }
    while (particleIndex < particleLimit);

    if (pTextureAnims != nullptr)
    {
        BSParticleShaderProperty* property = pProperty;
        unsigned int loopStartVar = property->uiLoopStartVar;
        unsigned int loopStartFrame = property->uiLoopStartFrame;
        float endFrame = (float)property->uiEndFrame;
        unsigned int textureCountX = property->uiTextureCountX;
        // Q14: Walk the texture coordinates at the particle record stride.
        unsigned char* texCoords = reinterpret_cast<unsigned char*>(&InstanceDataA) + offsetof(ParticleData, ucTexCoord);
        for (unsigned int index = 0; index < particleLimit; ++index, texCoords += sizeof(ParticleData))
        {
            const ParticleData* data =
                reinterpret_cast<const ParticleData*>(texCoords - offsetof(ParticleData, ucTexCoord));
            if (data->fXPos != invalidPosition)
            {
                TextureAnimInfo& animation = pTextureAnims[index];
                float currentFrame = (float)animation.usTotalFrames / pProperty->fLifetime
                    * absoluteDelta + animation.fCurrentFrame;
                if (currentFrame > endFrame)
                {
                    currentFrame = (float)(BSRandom::UnsignedInt(0, loopStartVar) + loopStartFrame)
                        + (currentFrame - endFrame);
                }

                pTextureAnims[index].fCurrentFrame = currentFrame;
                const unsigned int frame = (unsigned int)currentFrame;
                texCoords[0] = (unsigned char)(frame % textureCountX);
                texCoords[1] = (unsigned char)(frame / textureCountX);
            }
        }
    }

    return NiParticles::RecordParticleUpdate(uiParticleCount);
}
}   // namespace f4m_14284a5e0
