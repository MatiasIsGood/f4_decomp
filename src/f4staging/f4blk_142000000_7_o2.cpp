// src/f4staging/f4blk_142000000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142007930
namespace f4m_142007930 {
struct Result_142007930 {
    bool value;
};

struct Source_142007930 {
    uint8_t unk00[0x64];
    float angleA;   
    float angleB;   
};

extern float DAT_142c54434;

Result_142007930* FUN_142007930(Result_142007930* result, Source_142007930* source)
{
    float limit = DAT_142c54434;
    if (limit > source->angleA || limit > source->angleB)
        result->value = true;
    else
        result->value = false;
    return result;
}
}   // namespace f4m_142007930

// @f4 0x142007c40
namespace f4m_142007c40 {
class hkbModifier
{
public:
    virtual ~hkbModifier();
    uint64_t m_unk08;   // meaning unknown
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    hkBool m_enable;    // 0x50
};

class BSDirectAtModifier : public hkbModifier
{
public:
    hkBool m_directAtOn;                  // 0x58
    int8_t m_target;                      // 0x59
    int8_t m_context;                     // 0x5A
    int16_t m_sourceBoneIndex;            // 0x5C
    hkBool m_offsetsCharacterRelative;    // 0x5E
    int16_t m_startBoneIndex;             // 0x60
    int16_t m_endBoneIndex;               // 0x62
    float m_limitHeadingDegreesCCW;   // 0x64
    float m_limitHeadingDegreesCW;    // 0x68
    float m_limitPitchDegreesUp;      // 0x6C
    float m_limitPitchDegreesDown;    // 0x70
};

namespace BSCustomUtils
{
    float ComputeYawOffsetBetweenVectors(const hkVector4f& arVector1, const hkVector4f& arVector2);
    float ComputePitchOffsetBetweenVectors(const hkVector4f& arVector1, const hkVector4f& arVector2);
}

// `anonymous namespace'::HasHeadingLimits
hkBool FUN_142007930(const BSDirectAtModifier& arMod);

namespace
{
    // src: PC_PDB_2019 0x142007c40
    void GetSourceBoneTargetOffsets(const BSDirectAtModifier& arMod, hkBool aDirectAt, const hkVector4f& arTargetLocation,
                                    const hkVector4f& arSourceLocation, const hkVector4f& arSourceDir, float& arYawOffset,
                                    float& arPitchOffset)
    {
        if (aDirectAt)
        {
            const float fDegToRad = 0.017453292f;
            hkVector4f vecSourceToTarget;
            vecSourceToTarget.setSub(arTargetLocation, arSourceLocation);
            vecSourceToTarget.normalize<3>();

            arYawOffset = -BSCustomUtils::ComputeYawOffsetBetweenVectors(arSourceDir, vecSourceToTarget);
            arPitchOffset = BSCustomUtils::ComputePitchOffsetBetweenVectors(arSourceDir, vecSourceToTarget);

            const float fPitchUp = arMod.m_limitPitchDegreesUp * fDegToRad;
            const float fPitchDown = arMod.m_limitPitchDegreesDown * fDegToRad;
            if (FUN_142007930(arMod))
            {
                arYawOffset = hkMath::clamp(arYawOffset, -(arMod.m_limitHeadingDegreesCW * fDegToRad),
                                            arMod.m_limitHeadingDegreesCCW * fDegToRad);
            }
            arPitchOffset = hkMath::clamp(arPitchOffset, -fPitchDown, fPitchUp);
        }
        else
        {
            arYawOffset = 0.0f;
            arPitchOffset = 0.0f;
        }
    }
}
}   // namespace f4m_142007c40

// @f4 0x142007f50
namespace f4m_142007f50 {
class hkBool {
public:
    char m_bool;
};

class BSDirectAtModifier {
public:
    char pad00[0xc4];
    float m_headingOffset;
};

namespace BSCustomUtils {
    void Wrap(float& value, float minVal, float maxVal);
}

namespace {
// src: PC_PDB_2019 0x142007f50
void UnwrapForNoYawLimit(BSDirectAtModifier& arMod, hkBool aWasWrapped) {
    if (aWasWrapped.m_bool) {
        BSCustomUtils::Wrap(arMod.m_headingOffset, -3.1415927f, 3.1415927f);
    }
}
}
}   // namespace f4m_142007f50

// @f4 0x142007f80
namespace f4m_142007f80 {
extern float DAT_142c49190;

float FUN_142008c40(void* self, void* arg);
float FUN_142008cb0(void* self, void* arg);
float FUN_1420078c0(float a, float b);

struct Object_142007f80 {
    uint8_t unk00[0x9c];      
    bool flag9c;              
    uint8_t unk9d[0x23];      
    bool flagC0;              
    float valueC4;            
    float valueC8;            
    uint8_t unkCC[0x74];      
    uint8_t data140[0x10];    
};

void FUN_142007f80(Object_142007f80* self, bool enabled, void* arg, float delta, float delta2)
{
    if (!enabled)
        return;
    if (!self->flag9c)
        return;
    if (self->flagC0)
        return;

    float a = FUN_142008c40(self->data140, arg);
    float negA = a;
    negA = -negA;
    float b = FUN_142008cb0(self->data140, arg);

    float v1 = self->valueC4;
    float r1 = FUN_1420078c0(negA, v1 - delta);
    self->valueC4 = v1 - r1;

    float v2 = self->valueC8;
    float r2 = FUN_1420078c0(b, v2 - delta2);
    self->valueC8 = v2 - r2;
}
}   // namespace f4m_142007f80
