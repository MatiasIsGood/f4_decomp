// src/f4staging/f4blk_1427c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSFixedString.h"

// @f4 0x1427c8390
namespace f4m_1427c8390 {
extern float DAT_1438c4b68;

struct JsonValue
{
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct MaterialTextureSet;

struct EffectMaterial {
    uint8_t materialStateBeforeBaseColorRed[0x1c];
    float baseColorRed;
    float baseColorGreen;
    float baseColorBlue;
    float fBaseColorScale;
    float fLightingInfluence;
    uint8_t iEnvmapMinLOD;
    uint8_t materialStateBeforeBBloodEnabled[0x6a];
    bool bBloodEnabled;
    uint8_t materialStateBeforeBEffectLightingEnabled[0x1];
    bool bEffectLightingEnabled;
    uint8_t materialStateBeforeBFalloffEnabled[0xf1];
    bool bFalloffEnabled;
    bool bFalloffColorEnabled;
    uint8_t materialStateBeforeFFalloffStartAngle[0x3];
    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    bool bSoftEnabled;
    uint8_t materialStateBeforeFSoftDepth[0x3];
    float fSoftDepth;
    uint8_t materialStateBeforeBGrayscaleToPaletteAlpha[0x11];
    bool bGrayscaleToPaletteAlpha;
    uint8_t materialStateBeforeTextureSet[0x12];
    MaterialTextureSet* textureSet;
};

extern const char* DAT_1438c46e0;
extern const char* DAT_1438c46f0;
extern const char* DAT_1438c46f8;
extern const char* DAT_1438c4720;
extern const char* DAT_1438c4730;
extern const char* DAT_1438c4738;
extern const char* DAT_1438c4978;
extern const char* DAT_1438c4980;
extern const char* DAT_1438c4990;
extern const char* DAT_1438c4998;
extern const char* DAT_1438c49a0;
extern const char* DAT_1438c49a8;
extern const char* DAT_1438c49b0;
extern const char* DAT_1438c49b8;
extern const char* DAT_1438c4a08;
extern const char* DAT_1438c4a18;
extern const char* DAT_1438c4a20;
extern const char* DAT_1438c4a30;
extern const char* DAT_1438c4a38;
extern const char* DAT_1438c4a40;
extern const char* DAT_1438c4a48;
extern const char* DAT_1438c4a50;
extern const char* DAT_1438c4a58;
extern const char* DAT_1438c4a60;
extern const char* DAT_1438c4a68;


void FUN_1427c7e70(JsonValue* root, const EffectMaterial* material);
void FUN_1427c7da0(JsonValue* root, const char* textureKey, const char* enableKey, MaterialTextureSet* textures, int32_t slot);
JsonValue* FUN_141489d30(JsonValue* value, const char* text);
JsonValue* FUN_141489cc0(JsonValue* value, double number);
JsonValue* FUN_141489ea0(JsonValue* value, bool flag);
JsonValue* FUN_14148b6d0(JsonValue* object, const char* key);
JsonValue* FUN_14148aae0(JsonValue* value, const JsonValue* other);

JsonValue* FUN_141489c60(JsonValue* value, unsigned number);

// Writes a color as "#rrggbb".
static inline void FormatColor(char* text, float red, float green, float blue)
{
    text[0] = '#';
    text[7] = 0;
    const uint32_t redByte = static_cast<uint32_t>(red * 255.0f);
    text[1] = "0123456789abcdef"[(redByte >> 4) & 0xf];
    text[2] = "0123456789abcdef"[redByte & 0xf];
    const uint32_t greenByte = static_cast<uint32_t>(green * 255.0f);
    text[3] = "0123456789abcdef"[(greenByte >> 4) & 0xf];
    text[4] = "0123456789abcdef"[greenByte & 0xf];
    const uint32_t blueByte = static_cast<uint32_t>(blue * 255.0f);
    text[5] = "0123456789abcdef"[(blueByte >> 4) & 0xf];
    text[6] = "0123456789abcdef"[blueByte & 0xf];
}


void FUN_1427c8390(JsonValue* root, const EffectMaterial* material) {
    JsonValue value;
    char color[8];
    if (MaterialTextureSet* textures = material->textureSet) {
        FUN_1427c7da0(root, DAT_1438c4978, DAT_1438c4990, textures, 0);
        FUN_1427c7da0(root, DAT_1438c4980, DAT_1438c49b8, textures, 1);
        FUN_1427c7da0(root, DAT_1438c46f0, DAT_1438c4730, textures, 2);
        FUN_1427c7da0(root, DAT_1438c46e0, DAT_1438c4720, textures, 3);
        FUN_1427c7da0(root, DAT_1438c46f8, DAT_1438c4738, textures, 4);
    } else {
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4978), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4980), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c46f0), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c46e0), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c46f8), FUN_141489d30(&value, ""));
    }
    FUN_1427c7e70(root, material);
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4998), FUN_141489ea0(&value, material->bBloodEnabled));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c49a0), FUN_141489ea0(&value, material->bEffectLightingEnabled));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c49a8), FUN_141489ea0(&value, material->bFalloffEnabled));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c49b0), FUN_141489ea0(&value, material->bFalloffColorEnabled));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a08), FUN_141489ea0(&value, material->bGrayscaleToPaletteAlpha));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a18), FUN_141489ea0(&value, material->bSoftEnabled));
    FormatColor(color, material->baseColorRed, material->baseColorGreen, material->baseColorBlue);
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a20), FUN_141489d30(&value, color));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a30), FUN_141489cc0(&value, material->fBaseColorScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a38), FUN_141489cc0(&value, acosf(material->fFalloffStartAngle) * DAT_1438c4b68));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a48), FUN_141489cc0(&value, acosf(material->fFalloffStopAngle) * DAT_1438c4b68));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a40), FUN_141489cc0(&value, material->fFalloffStartOpacity));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a50), FUN_141489cc0(&value, material->fFalloffStopOpacity));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a58), FUN_141489cc0(&value, material->fLightingInfluence));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a60), FUN_141489c60(&value, material->iEnvmapMinLOD));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a68), FUN_141489cc0(&value, material->fSoftDepth));
}
}   // namespace f4m_1427c8390

// @f4 0x1427c88e0
namespace f4m_1427c88e0 {
struct JsonValue
{
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct MaterialTextureSet;
typedef const char* (*TexturePath)(MaterialTextureSet* textures, uint32_t slot);

struct MaterialTextureSet
{
    const TexturePath* vtable;
};

// Lighting shader material settings, as saved to a material (BGSM) file.
struct LightingMaterial
{
    uint8_t unmapped0[0x8];
    bool specularEnabled;
    uint8_t unmapped9[0x3];
    float specularRed;
    float specularGreen;
    float specularBlue;
    float specularMult;
    float emittanceRed;
    float emittanceGreen;
    float emittanceBlue;
    uint8_t unmapped28[0xc];
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    uint8_t unmapped54[0x4];
    BSFixedString rootMaterialPath;
    uint8_t unmapped60[0x4];
    float emittanceMult;
    float grayscaleToPaletteScale;
    bool emitEnabled;
    uint8_t unmapped6d[0x20];
    bool enableEditorAlphaRef;
    uint8_t unmapped8e[0x2];
    bool modelSpaceNormals;
    uint8_t unmapped91[0x1];
    bool externalEmittance;
    bool hideSecret;
    uint8_t unmapped94[0x2];
    bool facegen;
    bool skinTint;
    bool hair;
    uint8_t unmapped99[0x1];
    bool tree;
    uint8_t unmapped9b[0x3];
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    uint8_t unmappeda1[0x1];
    bool assumeShadowmask;
    uint8_t unmappeda3[0x3];
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    uint8_t unmappedaa[0x2];
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    uint8_t unmappedb9[0x93];
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
    uint8_t unmapped164[0x17];
    bool environmentMappingEye;
    bool environmentMappingWindow;
    uint8_t unmapped17d[0x43];
    float hairTintRed;
    float hairTintGreen;
    float hairTintBlue;
    uint8_t unmapped1cc[0x4];
    MaterialTextureSet* textureSet;
};

extern const char* DAT_1438c46d8;
extern const char* DAT_1438c46e0;
extern const char* DAT_1438c46e8;
extern const char* DAT_1438c46f0;
extern const char* DAT_1438c4700;
extern const char* DAT_1438c4708;
extern const char* DAT_1438c4710;
extern const char* DAT_1438c4718;
extern const char* DAT_1438c4720;
extern const char* DAT_1438c4728;
extern const char* DAT_1438c4730;
extern const char* DAT_1438c4740;
extern const char* DAT_1438c4748;
extern const char* DAT_1438c4750;
extern const char* DAT_1438c47a8;
extern const char* DAT_1438c47b0;
extern const char* DAT_1438c47b8;
extern const char* DAT_1438c47c0;
extern const char* DAT_1438c47c8;
extern const char* DAT_1438c47d0;
extern const char* DAT_1438c47f8;
extern const char* DAT_1438c4800;
extern const char* DAT_1438c4808;
extern const char* DAT_1438c4810;
extern const char* DAT_1438c4818;
extern const char* DAT_1438c4820;
extern const char* DAT_1438c4828;
extern const char* DAT_1438c4830;
extern const char* DAT_1438c4838;
extern const char* DAT_1438c4840;
extern const char* DAT_1438c4848;
extern const char* DAT_1438c4850;
extern const char* DAT_1438c4858;
extern const char* DAT_1438c4860;
extern const char* DAT_1438c4868;
extern const char* DAT_1438c4870;
extern const char* DAT_1438c4888;
extern const char* DAT_1438c4890;
extern const char* DAT_1438c48a0;
extern const char* DAT_1438c48a8;
extern const char* DAT_1438c48b0;
extern const char* DAT_1438c48b8;
extern const char* DAT_1438c48c0;
extern const char* DAT_1438c48c8;
extern const char* DAT_1438c48f0;
extern const char* DAT_1438c48f8;
extern const char* DAT_1438c4900;
extern const char* DAT_1438c4908;
extern const char* DAT_1438c4910;
extern const char* DAT_1438c4918;
extern const char* DAT_1438c4930;
extern const char* DAT_1438c4938;
extern const char* DAT_1438c4948;
extern const char* DAT_1438c4950;
extern const char* DAT_1438c4958;
extern const char* DAT_1438c4960;
extern const char* DAT_1438c4968;
extern const char* DAT_1438c4970;
extern const char* DAT_1438c4980;
extern const char* DAT_1438c49b8;
extern const char* DAT_1438c49c0;
extern const char* DAT_1438c49c8;
extern const char* DAT_1438c4a70;
extern const char* DAT_1438c4b18;

void FUN_1427c7e70(JsonValue* root);
void FUN_1427c7da0(JsonValue* root, const char* textureKey, const char* enableKey, MaterialTextureSet* textures, int32_t slot);
JsonValue* FUN_141489d30(JsonValue* value, const char* text);
JsonValue* FUN_141489cc0(JsonValue* value, double number);
JsonValue* FUN_141489ea0(JsonValue* value, bool flag);
JsonValue* FUN_14148b6d0(JsonValue* object, const char* key);
JsonValue* FUN_14148aae0(JsonValue* value, const JsonValue* other);
const char* FUN_141b41fe0(const BSFixedString* text);

// Writes a color as "#rrggbb".
static inline void FormatColor(char* text, float red, float green, float blue)
{
    text[0] = '#';
    text[7] = 0;
    const uint32_t redByte = static_cast<uint32_t>(red * 255.0f);
    text[1] = "0123456789abcdef"[(redByte >> 4) & 0xf];
    text[2] = "0123456789abcdef"[redByte & 0xf];
    const uint32_t greenByte = static_cast<uint32_t>(green * 255.0f);
    text[3] = "0123456789abcdef"[(greenByte >> 4) & 0xf];
    text[4] = "0123456789abcdef"[greenByte & 0xf];
    const uint32_t blueByte = static_cast<uint32_t>(blue * 255.0f);
    text[5] = "0123456789abcdef"[(blueByte >> 4) & 0xf];
    text[6] = "0123456789abcdef"[blueByte & 0xf];
}

// Saves the material settings into a JSON object, one key per setting; the key names are the extern strings.
void FUN_1427c88e0(JsonValue* root, const LightingMaterial* material)
{
    FUN_1427c7e70(root);
    JsonValue value;
    char color[8];
    if (MaterialTextureSet* textures = material->textureSet)
    {
        FUN_1427c7da0(root, DAT_1438c46d8, DAT_1438c4718, textures, 0);
        FUN_1427c7da0(root, DAT_1438c46e0, DAT_1438c4720, textures, 1);
        FUN_1427c7da0(root, DAT_1438c46e8, DAT_1438c4728, textures, 7);
        FUN_1427c7da0(root, DAT_1438c4980, DAT_1438c49b8, textures, 3);
        FUN_1427c7da0(root, DAT_1438c46f0, DAT_1438c4730, textures, 4);
        FUN_1427c7da0(root, DAT_1438c4700, DAT_1438c4740, textures, 2);
        FUN_1427c7da0(root, DAT_1438c4708, DAT_1438c4748, textures, 6);
        FUN_1427c7da0(root, DAT_1438c4710, DAT_1438c4750, textures, 5);
        FUN_1427c7da0(root, DAT_1438c49c0, DAT_1438c49c8, textures, 8);
    }
    else
    {
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c46d8), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c46e0), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c46e8), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4980), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c46f0), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4700), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4708), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4710), FUN_141489d30(&value, ""));
        FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c49c0), FUN_141489d30(&value, ""));
    }

    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47a8), FUN_141489ea0(&value, material->enableEditorAlphaRef));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47b0), FUN_141489ea0(&value, material->rimLighting));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47b8), FUN_141489cc0(&value, material->rimPower));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47c0), FUN_141489cc0(&value, material->backLightPower));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47c8), FUN_141489ea0(&value, material->subsurfaceLighting));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47d0), FUN_141489cc0(&value, material->subsurfaceLightingRolloff));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47f8), FUN_141489ea0(&value, material->specularEnabled));
    FormatColor(color, material->specularRed, material->specularGreen, material->specularBlue);
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4800), FUN_141489d30(&value, color));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4808), FUN_141489cc0(&value, material->specularMult));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4810), FUN_141489cc0(&value, material->smoothness));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4818), FUN_141489cc0(&value, material->fresnelPower));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4820), FUN_141489cc0(&value, material->wetnessControlSpecScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4828), FUN_141489cc0(&value, material->wetnessControlSpecPowerScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4830), FUN_141489cc0(&value, material->wetnessControlSpecMin));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4838), FUN_141489cc0(&value, material->wetnessControlEnvMapScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4840), FUN_141489cc0(&value, material->wetnessControlFresnelPower));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4848), FUN_141489cc0(&value, material->wetnessControlMetalness));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a70), FUN_141489d30(&value, FUN_141b41fe0(&material->rootMaterialPath)));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4850), FUN_141489ea0(&value, material->anisoLighting));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4858), FUN_141489ea0(&value, material->emitEnabled));
    FormatColor(color, material->emittanceRed, material->emittanceGreen, material->emittanceBlue);
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4860), FUN_141489d30(&value, color));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4868), FUN_141489cc0(&value, material->emittanceMult));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4870), FUN_141489ea0(&value, material->modelSpaceNormals));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4888), FUN_141489ea0(&value, material->externalEmittance));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4890), FUN_141489ea0(&value, material->backLighting));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48a0), FUN_141489ea0(&value, material->receiveShadows));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48a8), FUN_141489ea0(&value, material->hideSecret));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48b0), FUN_141489ea0(&value, material->castShadows));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48b8), FUN_141489ea0(&value, material->dissolveFade));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48c0), FUN_141489ea0(&value, material->assumeShadowmask));
    // Texture slot 2 holds the glow map.
    MaterialTextureSet* textures = material->textureSet;
    const char* glowPath = textures ? textures->vtable[41](textures, 2) : 0;
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48c8), FUN_141489ea0(&value, glowPath && *glowPath));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48f0), FUN_141489cc0(&value, material->parallaxOcclusionHeightScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48f8), FUN_141489cc0(&value, material->parallaxOcclusionMaxPasses));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4900), FUN_141489cc0(&value, material->parallaxInnerLayerUScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4908), FUN_141489cc0(&value, material->parallaxInnerLayerVScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4910), FUN_141489cc0(&value, material->parallaxRefractionScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4918), FUN_141489cc0(&value, material->parallaxLayerThickness));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4930), FUN_141489ea0(&value, material->environmentMappingWindow));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4938), FUN_141489ea0(&value, material->environmentMappingEye));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4948), FUN_141489ea0(&value, material->hair));
    FormatColor(color, material->hairTintRed, material->hairTintGreen, material->hairTintBlue);
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4950), FUN_141489d30(&value, color));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4b18), FUN_141489cc0(&value, material->grayscaleToPaletteScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4958), FUN_141489ea0(&value, material->tree));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4960), FUN_141489ea0(&value, material->facegen));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4968), FUN_141489ea0(&value, material->skinTint));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4970), FUN_141489ea0(&value, material->tessellate));
}
}   // namespace f4m_1427c88e0
