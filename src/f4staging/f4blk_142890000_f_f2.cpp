// src/f4staging/f4blk_142890000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14289fc20
namespace f4m_14289fc20 {
struct ID3D11Buffer;
struct ID3D11VertexShader;

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    class VertexShader
    {
    public:
        unsigned int uiID;
        ID3D11VertexShader* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
        unsigned __int64 uiShaderDesc;
        unsigned char ConstantTable[32];
    };
}

class NiPoint2
{
public:
    float x, y;

    NiPoint2& operator-=(const NiPoint2& rhs)
    {
        x -= rhs.x;
        y -= rhs.y;
        return *this;
    }

    NiPoint2 operator*(float scale) const
    {
        NiPoint2 result = *this;
        result.x *= scale;
        result.y *= scale;
        return result;
    }

    NiPoint2 operator+(const NiPoint2& rhs) const
    {
        NiPoint2 result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        return result;
    }
};

inline NiPoint2 operator-(NiPoint2 lhs, const NiPoint2& rhs)
{
    return lhs -= rhs;
}

extern "C" BSGraphics::VertexShader* DAT_146732e10;
extern "C" float DAT_146722200[4];  // tmp, used when the shader omits the constant
extern "C" float DAT_146721b98;
extern "C" float DAT_146721bf8;
extern "C" float DAT_146721c14;
extern "C" NiPoint2 DAT_146721c04;
extern "C" NiPoint2 DAT_146721c0c;
extern "C" bool DAT_146721c18;

class BSLightingShader
{
    static void GeometrySetupConstantLandBlendParams(BSGraphics::ConstantGroup* apPerGeometryVS,
        const NiPoint3& aTranslate, float afOffsetX, float afOffsetY);
};

// src: PC_PDB_2019 0x14289fc20
void BSLightingShader::GeometrySetupConstantLandBlendParams(BSGraphics::ConstantGroup* apPerGeometryVS,
    const NiPoint3& aTranslate, float afOffsetX, float afOffsetY)
{
    const unsigned char offset = DAT_146732e10->ConstantTable[4];
    float* params = offset != 0xff ? apPerGeometryVS->pData + offset : DAT_146722200;

    const float ratio = (DAT_146721b98 - DAT_146721c14) / (DAT_146721bf8 * 5.0f);
    float blend = 0.0f;
    if (ratio >= 0.0f)
    {
        blend = ratio;
        if (ratio > 1.0f)
            blend = 1.0f;
    }

    const NiPoint2 lerpedcenter = DAT_146721c04 + (DAT_146721c0c - DAT_146721c04) * blend;
    if (blend == 1.0f)
        DAT_146721c18 = false;

    params[0] = afOffsetX;
    params[1] = afOffsetY;
    params[2] = lerpedcenter.x - aTranslate.x;
    params[3] = lerpedcenter.y - aTranslate.y;
}
}   // namespace f4m_14289fc20

// @f4 0x14289fe40
namespace f4m_14289fe40 {
struct ID3D11Buffer;

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class BSLeafAnimNode;

class BSFadeNode {
public:
    // placeholder slots, not used here
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual BSLeafAnimNode* IsLeafAnimNode();   // guess: BSFadeNode returns null, BSLeafAnimNode returns this
};

class BSLeafAnimNode : public BSFadeNode {
public:
    float GetAdjustedAmplitude() const;

    uint64_t uiUnknown008;   // meaning unknown
    uint64_t uiUnknown010;   // meaning unknown
    uint64_t uiUnknown018;   // meaning unknown
    uint64_t uiUnknown020;   // meaning unknown
    uint64_t uiUnknown028;   // meaning unknown
    uint64_t uiUnknown030;   // meaning unknown
    uint64_t uiUnknown038;   // meaning unknown
    uint64_t uiUnknown040;   // meaning unknown
    uint64_t uiUnknown048;   // meaning unknown
    uint64_t uiUnknown050;   // meaning unknown
    uint64_t uiUnknown058;   // meaning unknown
    uint64_t uiUnknown060;   // meaning unknown
    uint64_t uiUnknown068;   // meaning unknown
    uint64_t uiUnknown070;   // meaning unknown
    uint64_t uiUnknown078;   // meaning unknown
    uint64_t uiUnknown080;   // meaning unknown
    uint64_t uiUnknown088;   // meaning unknown
    uint64_t uiUnknown090;   // meaning unknown
    uint64_t uiUnknown098;   // meaning unknown
    uint64_t uiUnknown0A0;   // meaning unknown
    uint64_t uiUnknown0A8;   // meaning unknown
    uint64_t uiUnknown0B0;   // meaning unknown
    uint64_t uiUnknown0B8;   // meaning unknown
    uint64_t uiUnknown0C0;   // meaning unknown
    uint64_t uiUnknown0C8;   // meaning unknown
    uint64_t uiUnknown0D0;   // meaning unknown
    uint64_t uiUnknown0D8;   // meaning unknown
    uint64_t uiUnknown0E0;   // meaning unknown
    uint64_t uiUnknown0E8;   // meaning unknown
    uint64_t uiUnknown0F0;   // meaning unknown
    uint64_t uiUnknown0F8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    float fDistanceSquared;   // guess: squared distance to the camera
    float fUnknown1C4;        // meaning unknown
    float fFrequency;         // guess
};

class BSLightingShaderProperty {
public:
    uint64_t uiUnknown000;   // meaning unknown
    uint64_t uiUnknown008;   // meaning unknown
    uint64_t uiUnknown010;   // meaning unknown
    uint64_t uiUnknown018;   // meaning unknown
    uint64_t uiUnknown020;   // meaning unknown
    uint64_t uiUnknown028;   // meaning unknown
    uint64_t uiUnknown030;   // meaning unknown
    uint64_t uiUnknown038;   // meaning unknown
    uint64_t uiUnknown040;   // meaning unknown
    BSFadeNode* pFadeNode;   // guess
};

class ShadowSceneNode {
public:
    uint64_t uiUnknown000;   // meaning unknown
    uint64_t uiUnknown008;   // meaning unknown
    uint64_t uiUnknown010;   // meaning unknown
    uint64_t uiUnknown018;   // meaning unknown
    uint64_t uiUnknown020;   // meaning unknown
    uint64_t uiUnknown028;   // meaning unknown
    uint64_t uiUnknown030;   // meaning unknown
    uint64_t uiUnknown038;   // meaning unknown
    uint64_t uiUnknown040;   // meaning unknown
    uint64_t uiUnknown048;   // meaning unknown
    uint64_t uiUnknown050;   // meaning unknown
    uint64_t uiUnknown058;   // meaning unknown
    uint64_t uiUnknown060;   // meaning unknown
    uint64_t uiUnknown068;   // meaning unknown
    uint64_t uiUnknown070;   // meaning unknown
    uint64_t uiUnknown078;   // meaning unknown
    uint64_t uiUnknown080;   // meaning unknown
    uint64_t uiUnknown088;   // meaning unknown
    uint64_t uiUnknown090;   // meaning unknown
    uint64_t uiUnknown098;   // meaning unknown
    uint64_t uiUnknown0A0;   // meaning unknown
    uint64_t uiUnknown0A8;   // meaning unknown
    uint64_t uiUnknown0B0;   // meaning unknown
    uint64_t uiUnknown0B8;   // meaning unknown
    uint64_t uiUnknown0C0;   // meaning unknown
    uint64_t uiUnknown0C8;   // meaning unknown
    uint64_t uiUnknown0D0;   // meaning unknown
    uint64_t uiUnknown0D8;   // meaning unknown
    uint64_t uiUnknown0E0;   // meaning unknown
    uint64_t uiUnknown0E8;   // meaning unknown
    uint64_t uiUnknown0F0;   // meaning unknown
    uint64_t uiUnknown0F8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    uint64_t uiUnknown318;   // meaning unknown
    uint64_t uiUnknown320;   // meaning unknown
    float fUnknown328;   // meaning unknown
};

extern uint8_t* DAT_146732e10;            // per-geometry constant slot table (guess)
extern float DAT_146722200[4];            // pdb: tmp
extern float DAT_146721bac;
extern float DAT_146721bfc;               // fade start distance (guess)
extern float DAT_146721c00;               // fade end distance (guess)
extern ShadowSceneNode* DAT_146721b70;    // the main shadow scene node (guess)

class BSLightingShader {
protected:
    static void GeometrySetupConstantTreeParams(BSGraphics::ConstantGroup* apPerGeometryVS, BSLightingShaderProperty* apProperty);
};

inline float FastInvSqrt(float fValue) {
    float fHalf = fValue * 0.5f;
    *(int*)&fValue = 0x5f3759df - (*(int*)&fValue >> 1);
    return (1.5f - fHalf * fValue * fValue) * fValue;
}

// src: PC_PDB_2019 0x14289fe40
void BSLightingShader::GeometrySetupConstantTreeParams(BSGraphics::ConstantGroup* apPerGeometryVS, BSLightingShaderProperty* apProperty) {
    uint8_t ucSlot = DAT_146732e10[0x6e];
    float* pParams = ucSlot != 0xff ? apPerGeometryVS->pData + ucSlot : DAT_146722200;
    BSLeafAnimNode* pLeaf = apProperty->pFadeNode->IsLeafAnimNode();
    pParams[0] = DAT_146721bac;
    pParams[1] = DAT_146721b70->fUnknown328;
    float fDistance = pLeaf ? FastInvSqrt(pLeaf->fDistanceSquared) * pLeaf->fDistanceSquared : 0.0f;
    float fNear = DAT_146721bfc;
    float fFar = DAT_146721c00;
    float fAmplitude = pLeaf ? pLeaf->GetAdjustedAmplitude() : 1.0f;
    float fScaled = (0.0f - fAmplitude) * ((fDistance - fNear) / (fFar - fNear)) + fAmplitude;
    float fClamped = 0.0f;
    if (fScaled >= fClamped) fClamped = fScaled;
    if (fAmplitude >= fClamped) fAmplitude = fClamped;
    pParams[2] = fAmplitude;
    pParams[3] = pLeaf ? pLeaf->fFrequency : 1.0f;
}
}   // namespace f4m_14289fe40
