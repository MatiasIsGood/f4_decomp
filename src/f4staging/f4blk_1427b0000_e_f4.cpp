// src/f4staging/f4blk_1427b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427be4d0
namespace f4m_1427be4d0 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* apString);
    const char* pString;
};

class NiColor {
public:
    float r, g, b;
};

class NiColorA {
public:
    float r, g, b, a;
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    char materialState[0x30];
};

class BSEffectShaderMaterial : public BSShaderMaterial {
public:
    BSEffectShaderMaterial();
    virtual ~BSEffectShaderMaterial();

    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    NiColorA kBaseColor;
    char textureState[0x28];
    float fSoftFalloffDepth;
    float fBaseColorScale;
    BSFixedString strSourceTexture;
    BSFixedString strGreyscaleTexture;
    BSFixedString strEnvMapTexture;
    BSFixedString strNormalTexture;
    BSFixedString strEnvMapMaskTexture;
    float fEnvironmentMappingMaskScale;
    unsigned char ucEffectFlags;
    unsigned char ucLightingInfluence;
    unsigned char ucEnvmapMinLOD;
};

class BSTextureSet {
public:
    virtual ~BSTextureSet();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual const char* GetTexturePath(unsigned int auiIndex);
};

class BSShaderProperty {
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);
};
class BSEffectShaderProperty : public BSShaderProperty {};

class BSShaderData {
public:
    unsigned int uiRefCount;
    char pad004[0x18];
    NiColor EmittanceColor;
    float fEmittanceColorScale;
    float fLightingInfluence;
    unsigned char ucEnvmapMinLOD;
    char pad031[0x2f];
    float fAlpha;
    char pad064[0x11c];
    float fEnvironmentMappingMaskScale;
    char pad184[0x10];
    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    char pad1a4[4];
    float fSoftFalloffDepth;
    char pad1ac[0x24];
    BSTextureSet* pTextureSet;
    unsigned char ucEffectFlags;

    void SetupDataEffectMaterial(BSEffectShaderProperty* apShaderProp);
};

// src: PC_PDB_2019 0x1427be4d0
void BSShaderData::SetupDataEffectMaterial(BSEffectShaderProperty* apShaderProp) {
    BSEffectShaderMaterial mat;
    if (pTextureSet) {
        mat.strSourceTexture = pTextureSet->GetTexturePath(0);
        mat.strGreyscaleTexture = pTextureSet->GetTexturePath(1);
        mat.strEnvMapTexture = pTextureSet->GetTexturePath(2);
        mat.strEnvMapMaskTexture = pTextureSet->GetTexturePath(3);
        mat.strNormalTexture = pTextureSet->GetTexturePath(4);
        mat.ucEffectFlags = ucEffectFlags;
    }
    mat.fFalloffStartAngle = fFalloffStartAngle;
    mat.fFalloffStopAngle = fFalloffStopAngle;
    mat.fFalloffStartOpacity = fFalloffStartOpacity;
    mat.fFalloffStopOpacity = fFalloffStopOpacity;
    NiColorA basecolor(EmittanceColor.r, EmittanceColor.g, EmittanceColor.b, fAlpha);
    mat.kBaseColor = basecolor;
    mat.fBaseColorScale = fEmittanceColorScale;
    mat.ucLightingInfluence = static_cast<unsigned char>(fLightingInfluence * 255.0f);
    mat.ucEnvmapMinLOD = ucEnvmapMinLOD;
    mat.fSoftFalloffDepth = fSoftFalloffDepth;
    mat.fEnvironmentMappingMaskScale = fEnvironmentMappingMaskScale;
    apShaderProp->SetMaterial(&mat, true);
}
}   // namespace f4m_1427be4d0
