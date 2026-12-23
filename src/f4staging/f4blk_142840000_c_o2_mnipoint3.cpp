// src/f4staging/f4blk_142840000_c_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14284c240
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14284c240 {
#define NIPOINT3_SPECIAL_MEMBERS

extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
extern const float DAT_142c4b1a0;

extern "C" float FUN_141b12e50(float fMin, float fMax);
extern "C" unsigned int FUN_141b12d20(unsigned int uiMin, unsigned int uiMax);

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator*(const NiPoint3& a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }

class BSParticleShaderProperty {
public:
    char pad000[0xa0];
    float fInitialSpeed;
    float fSpeedVariance;
    char pad0a8[0xbc - 0xa8];
    unsigned int uiAnimStartFrame;
    unsigned int uiAnimStartFrameVariance;
    char pad0c4[0xd0 - 0xc4];
    unsigned int uiTextureFrame;
    unsigned int uiTextureFrameVariance;
};

class BSParticleShaderEmitter : public NiRefObject {
public:
    struct TextureAnimInfo {
        float fCurrentFrame;
        unsigned int uiTotalFrames;
    };

    struct ParticleData {
        NiPoint3 kPosition;
        float fAge;
        NiPoint3 kVelocity;
        char pad1c[0x30 - 0x1c];
    };

private:
    void InitParticle(unsigned int auiIndex, NiPoint3& arPos, NiPoint3& arVel);

public:
    BSParticleShaderProperty* pProperty;
    unsigned short uiEmitterType;
    unsigned short uiParticleCount;
    float fAlpha;
    float fGenerateRemainder;
    float fMaxParticleRatio;
    TextureAnimInfo* pTextureAnims;
    ParticleData InstanceDataA[78];
};

// src: PC_PDB_2019 0x14284c240
void BSParticleShaderEmitter::InitParticle(unsigned int auiIndex, NiPoint3& arPos, NiPoint3& arVel)
{
    ParticleData& kData = InstanceDataA[auiIndex];
    float fRandom = FUN_141b12e50(DAT_142c4b1f0, DAT_142c48d60);
    float fSpeed = fRandom * pProperty->fSpeedVariance * DAT_142c4b1a0 + pProperty->fInitialSpeed;
    NiPoint3 kOffset = arVel * fSpeed;
    kData.kPosition.x = kOffset.x + arPos.x;
    kData.kPosition.y = kOffset.y + arPos.y;
    kData.kPosition.z = kOffset.z + arPos.z;
    kData.fAge = 0.0f;
    kData.kVelocity.x = arVel.x;
    kData.kVelocity.y = arVel.y;
    kData.kVelocity.z = arVel.z;

    if (pTextureAnims) {
        unsigned __int64 uiFrame = pProperty->uiTextureFrame;
        unsigned int uiRandom = FUN_141b12d20(0, pProperty->uiTextureFrameVariance);
        TextureAnimInfo* pAnims = pTextureAnims;
        pAnims[auiIndex].uiTotalFrames = (unsigned int)(uiFrame + uiRandom);
        unsigned int uiStart = pProperty->uiAnimStartFrame;
        float fRandomFrame = FUN_141b12e50(0.0f, static_cast<float>(pProperty->uiAnimStartFrameVariance));
        pTextureAnims[auiIndex].fCurrentFrame = static_cast<float>(uiStart) + fRandomFrame;
    }
}
}   // namespace f4m_14284c240
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
