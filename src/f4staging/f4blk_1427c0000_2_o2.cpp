// src/f4staging/f4blk_1427c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <type_traits>

// @f4 0x1427c2080
namespace f4m_1427c2080 {
struct JsonValue {
    JsonValue() {}
    JsonValue(const JsonValue& other);
    JsonValue FUN_1414963b0(const char* key, const JsonValue& fallback) const;
    JsonValue& FUN_14148aae0(JsonValue value);

    uint64_t payload;
    uint32_t type : 8;
    uint32_t ownsString : 1;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

static_assert(sizeof(JsonValue) == 40, "JSON value layout");
static_assert(offsetof(JsonValue, comments) == 16, "JSON comments offset");
static_assert(offsetof(JsonValue, startOffset) == 24, "JSON start offset");
static_assert(offsetof(JsonValue, endOffset) == 32, "JSON end offset");

struct MaterialColor {
    float red;
    float green;
    float blue;
};

struct StringPoolEntry;
struct MaterialPath {
    StringPoolEntry* entry;
};

struct BSTextureSet;
struct TextureSetDispatch {
    const void* slot0;
    void (*deleteThis)(BSTextureSet*);
    const void* slots2To40[39];
    const char* (*getPath)(const BSTextureSet*, int32_t);
};
static_assert(offsetof(TextureSetDispatch, getPath) == 0x148, "texture path getter");

struct BSTextureSet {
    const TextureSetDispatch* dispatch;
    long referenceCount;

    const char* GetPath(int32_t index) const { return dispatch->getPath(this, index); }
    void Retain() { uint32_t newRefCount = _InterlockedIncrement(&referenceCount); (void)newRefCount; }
    void Release() {
        uint32_t newRefCount = _InterlockedDecrement(&referenceCount);
        if (newRefCount == 0)
            dispatch->deleteThis(this);
    }
};

// src: the concrete constructor initializes ten pooled paths after the base.
struct BSShaderTextureSet : BSTextureSet { MaterialPath paths[10]; };
static_assert(sizeof(BSShaderTextureSet) == 0x60, "shader texture set size");

namespace EffectTexture {
    enum Slot { Base, Grayscale, Environment, Normal, EnvironmentMask };
}
namespace LightingTexture {
    enum Slot { Diffuse, Normal, Glow, Grayscale, Environment, Wrinkles,
                InnerLayer, SmoothSpecular, Displacement };
}

struct Material {
    const void* dispatch;
    bool specularEnabled;
    MaterialColor specularColor;
    float specularMult;
    MaterialColor emissiveColor;
    float baseColorScale;
    float lightingInfluence;
    uint8_t envmapMinLOD;
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    bool wetnessScreenSpaceReflections;
    MaterialPath rootMaterialPath;
    float alpha;
    float emittanceMult;
    float grayscalePaletteScale;
    bool emittanceEnabled;
    std::aligned_storage<0xb, 1>::type materialState6d;
    bool alphaBlend;
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    std::aligned_storage<0x7, 1>::type materialState85;
    uint8_t alphaTestReference;
    bool enableEditorAlphaRef;
    std::aligned_storage<0x2, 1>::type materialState8e;
    bool modelSpaceNormals;
    bool decal;
    bool externalEmittance;
    bool hideSecret;
    bool decalNoFade;
    std::aligned_storage<0x1, 1>::type materialState95;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bloodEnabled;
    std::aligned_storage<0x1, 1>::type materialState9c;
    bool effectLightingEnabled;
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    bool glowmap;
    bool assumeShadowmask;
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    std::aligned_storage<0xa3, 1>::type materialStatec1;
    float displacementTextureBias;
    float displacementTextureScale;
    float tessellationPNScale;
    float tessellationFadeDistance;
    float tessellationBaseFactor;
    bool tessellationNeedsDominantUVs;
    bool tessellationNeedsCrackFreeNormals;
    bool environmentMapping;
    bool environmentMappingEye;
    bool environmentMappingWindow;
    float environmentMappingMaskScale;
    std::aligned_storage<0xb, 1>::type materialState184;
    bool falloffEnabled;
    bool falloffColorEnabled;
    float falloffStartAngle;
    float falloffStopAngle;
    float falloffStartOpacity;
    float falloffStopOpacity;
    bool softEnabled;
    float softDepth;
    float uOffset;
    float vOffset;
    float uScale;
    float vScale;
    bool grayscaleToPaletteColor;
    bool grayscaleToPaletteAlpha;
    MaterialColor hairTintColor;
    BSTextureSet* textures;
    uint32_t uvTiling;
};

struct MemoryManager;
extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" const MaterialColor DAT_145c0a048;
const float degreesToRadians = 0.01745329252f;
extern "C" const char* DAT_1438c4758;
extern "C" const char* DAT_1438c4760;
extern "C" const char* DAT_1438c4768;
extern "C" const char* DAT_1438c4770;
extern "C" const char* DAT_1438c4778;
extern "C" const char* DAT_1438c4780;
extern "C" const char* DAT_1438c4788;
extern "C" const char* DAT_1438c4790;
extern "C" const char* DAT_1438c4b28;
extern "C" const char* DAT_1438c4b30;
extern "C" const char* DAT_1438c4b38;
extern "C" const char* DAT_1438c4b40;
extern "C" const char* DAT_1438c4798;
extern "C" const char* DAT_1438c47a0;
extern "C" const char* DAT_1438c47d8;
extern "C" const char* DAT_1438c47e0;
extern "C" const char* DAT_1438c47e8;
extern "C" const char* DAT_1438c47f0;
extern "C" const char* DAT_1438c4878;
extern "C" const char* DAT_1438c4880;
extern "C" const char* DAT_1438c4898;
extern "C" const char* DAT_1438c4a78;
extern "C" const char* DAT_1438c4a80;
extern "C" const char* DAT_1438c48d0;
extern "C" const char* DAT_1438c48d8;
extern "C" const char* DAT_1438c48e0;
extern "C" const char* DAT_1438c4920;
extern "C" const char* DAT_1438c4928;
extern "C" const char* DAT_1438c4a10;
extern "C" const char* DAT_1438c4978;
extern "C" const char* DAT_1438c4980;
extern "C" const char* DAT_1438c4988;
extern "C" const char* DAT_1438c46f0;
extern "C" const char* DAT_1438c46e0;
extern "C" const char* DAT_1438c46f8;
extern "C" const char* DAT_1438c4998;
extern "C" const char* DAT_1438c49a0;
extern "C" const char* DAT_1438c49a8;
extern "C" const char* DAT_1438c49b0;
extern "C" const char* DAT_1438c4a08;
extern "C" const char* DAT_1438c4a18;
extern "C" const char* DAT_1438c4a20;
extern "C" const char* DAT_1438c4a28;
extern "C" const char* DAT_1438c4a30;
extern "C" const char* DAT_1438c4a38;
extern "C" const char* DAT_1438c4a48;
extern "C" const char* DAT_1438c4a40;
extern "C" const char* DAT_1438c4a50;
extern "C" const char* DAT_1438c4a58;
extern "C" const char* DAT_1438c4a60;
extern "C" const char* DAT_1438c4a68;
extern "C" const char* DAT_1438c46d8;
extern "C" const char* DAT_1438c46e8;
extern "C" const char* DAT_1438c4700;
extern "C" const char* DAT_1438c4708;
extern "C" const char* DAT_1438c4710;
extern "C" const char* DAT_1438c49c0;
extern "C" const char* DAT_1438c47a8;
extern "C" const char* DAT_1438c47b0;
extern "C" const char* DAT_1438c47b8;
extern "C" const char* DAT_1438c47c0;
extern "C" const char* DAT_1438c47c8;
extern "C" const char* DAT_1438c47d0;
extern "C" const char* DAT_1438c47f8;
extern "C" const char* DAT_1438c4800;
extern "C" const char* DAT_1438c4808;
extern "C" const char* DAT_1438c4810;
extern "C" const char* DAT_1438c4818;
extern "C" const char* DAT_1438c4820;
extern "C" const char* DAT_1438c4828;
extern "C" const char* DAT_1438c4830;
extern "C" const char* DAT_1438c4838;
extern "C" const char* DAT_1438c4840;
extern "C" const char* DAT_1438c4848;
extern "C" const char* DAT_1438c4a70;
extern "C" const char* DAT_1438c46d0;
extern "C" const char* DAT_1438c4850;
extern "C" const char* DAT_1438c4858;
extern "C" const char* DAT_1438c4860;
extern "C" const char* DAT_1438c4868;
extern "C" const char* DAT_1438c4870;
extern "C" const char* DAT_1438c4888;
extern "C" const char* DAT_1438c4890;
extern "C" const char* DAT_1438c48a0;
extern "C" const char* DAT_1438c48a8;
extern "C" const char* DAT_1438c48b0;
extern "C" const char* DAT_1438c48b8;
extern "C" const char* DAT_1438c48c0;
extern "C" const char* DAT_1438c48c8;
extern "C" const char* DAT_1438c48e8;
extern "C" const char* DAT_1438c48f0;
extern "C" const char* DAT_1438c48f8;
extern "C" const char* DAT_1438c4900;
extern "C" const char* DAT_1438c4908;
extern "C" const char* DAT_1438c4910;
extern "C" const char* DAT_1438c4918;
extern "C" const char* DAT_1438c4930;
extern "C" const char* DAT_1438c4938;
extern "C" const char* DAT_1438c4940;
extern "C" const char* DAT_1438c4948;
extern "C" const char* DAT_1438c4950;
extern "C" const char* DAT_1438c4958;
extern "C" const char* DAT_1438c4960;
extern "C" const char* DAT_1438c4968;
extern "C" const char* DAT_1438c4970;
extern "C" const char* DAT_1438c49d0;
extern "C" const char* DAT_1438c49d8;
extern "C" const char* DAT_1438c49e0;
extern "C" const char* DAT_1438c49e8;
extern "C" const char* DAT_1438c49f0;
extern "C" const char* DAT_1438c49f8;
extern "C" const char* DAT_1438c4a00;
extern "C" const char* DAT_1438c4b18;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSShaderTextureSet* FUN_1404c43e0(void* storage);
void FUN_1427c9620(const char* property, int32_t index, JsonValue* properties, BSTextureSet* textures);
void FUN_1427c4e00(const char* text, MaterialColor* color);

JsonValue* FUN_141489d80(JsonValue* value, int32_t type);
JsonValue* FUN_141489ea0(JsonValue* value, bool fallback);
JsonValue* FUN_141489c60(JsonValue* value, int32_t fallback);
JsonValue* FUN_141489cc0(JsonValue* value, double fallback);
JsonValue* FUN_141489d30(JsonValue* value, const char* fallback);


JsonValue* FUN_14148b6d0(JsonValue* value, const char* key);
void FUN_14148a8b0(JsonValue* value);
bool FUN_1414982d0(JsonValue* value, const char* key);
bool FUN_141490160(const JsonValue* value);
float FUN_1414904a0(const JsonValue* value);
uint32_t FUN_141490880(const JsonValue* value);
const char* FUN_141490280(const JsonValue* value);

MaterialPath* FUN_141b41d40(MaterialPath* path, const char* text);
MaterialPath* FUN_141b41fc0(MaterialPath* destination, MaterialPath* source);
void FUN_141b41e60(MaterialPath* path);
uint32_t FUN_141b42170(const MaterialPath* path);
void FUN_141b41e70(MaterialPath* path, const char* text);

inline void BuildFallback(JsonValue& value, bool fallback) { FUN_141489ea0(&value, fallback); }
inline void BuildFallback(JsonValue& value, int32_t fallback) { FUN_141489c60(&value, fallback); }
inline void BuildFallback(JsonValue& value, double fallback) { FUN_141489cc0(&value, fallback); }
inline void BuildFallback(JsonValue& value, const char* fallback) { FUN_141489d30(&value, fallback); }

template <class T>
inline void ReadMaterialProperty(JsonValue* properties, JsonValue& current, const char* const& key, T fallback)
{
    JsonValue defaultValue;
    BuildFallback(defaultValue, fallback);
    current.FUN_14148aae0(properties->FUN_1414963b0(key, defaultValue));
    FUN_14148a8b0(&defaultValue);
}

inline bool ReadToggle(JsonValue* properties, JsonValue& current, const char* const& key, bool fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return FUN_141490160(&current);
}

inline float ReadFloat(JsonValue* properties, JsonValue& current, const char* const& key, double fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return FUN_1414904a0(&current);
}

inline uint32_t ReadInteger(JsonValue* properties, JsonValue& current, const char* const& key, int32_t fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return FUN_141490880(&current);
}

inline const char* ReadText(JsonValue* properties, JsonValue& current, const char* const& key, const char* fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return FUN_141490280(&current);
}

inline bool HasTexture(BSTextureSet* textures, int32_t index)
{
    const char* path = textures->GetPath(index);
    return path && *path;
}

// src: JSON property reads for the lighting and effect material branches.
bool FUN_1427c2080(Material* material, JsonValue* properties, int32_t materialType)
{
    JsonValue empty;
    JsonValue current;
    FUN_141489d80(&empty, 0);
    FUN_141489d80(&current, 0);

    if (!material->textures) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BSShaderTextureSet), 0, false);
        BSTextureSet* textureSet = storage ? FUN_1404c43e0(storage) : nullptr;
        BSTextureSet* previous = material->textures;
        if (previous != textureSet) {
            if (textureSet)
                textureSet->Retain();
            material->textures = textureSet;
            if (previous)
                previous->Release();
        }
    }

    const bool tileU = ReadToggle(properties, current, DAT_1438c4758, true);
    const bool tileV = ReadToggle(properties, current, DAT_1438c4760, true);
    if (tileU)
        material->uvTiling = (tileV ? 1u : 0u) + 2;
    else
        material->uvTiling = tileV ? 1u : 0u;

    if (FUN_1414982d0(properties, DAT_1438c4768))
        material->uOffset = FUN_1414904a0(FUN_14148b6d0(properties, DAT_1438c4768));
    if (FUN_1414982d0(properties, DAT_1438c4770))
        material->vOffset = FUN_1414904a0(FUN_14148b6d0(properties, DAT_1438c4770));
    if (FUN_1414982d0(properties, DAT_1438c4778))
        material->uScale = FUN_1414904a0(FUN_14148b6d0(properties, DAT_1438c4778));
    if (FUN_1414982d0(properties, DAT_1438c4780))
        material->vScale = FUN_1414904a0(FUN_14148b6d0(properties, DAT_1438c4780));

    material->alpha = ReadFloat(properties, current, DAT_1438c4788, 1.0);
    const char* blendMode = ReadText(properties, current, DAT_1438c4790, DAT_1438c4b28);
    material->alphaBlend = blendMode && *blendMode && _stricmp(blendMode, DAT_1438c4b28) != 0;
    if (_stricmp(blendMode, DAT_1438c4b30) == 0) {
        material->sourceBlend = 6;
        material->destinationBlend = 7;
    } else if (_stricmp(blendMode, DAT_1438c4b38) == 0) {
        material->sourceBlend = 6;
        material->destinationBlend = 0;
    } else if (_stricmp(blendMode, DAT_1438c4b40) == 0) {
        material->sourceBlend = 4;
        material->destinationBlend = 1;
    }

    material->alphaTestReference = static_cast<uint8_t>(ReadInteger(properties, current, DAT_1438c4798, 128));
    material->alphaTest = ReadToggle(properties, current, DAT_1438c47a0, false);
    material->zBufferWrite = ReadToggle(properties, current, DAT_1438c47d8, true);
    material->zBufferTest = ReadToggle(properties, current, DAT_1438c47e0, true);
    material->screenSpaceReflections = ReadToggle(properties, current, DAT_1438c47e8, false);
    material->wetnessScreenSpaceReflections = ReadToggle(properties, current, DAT_1438c47f0, false);
    material->decal = ReadToggle(properties, current, DAT_1438c4878, false);
    material->twoSided = ReadToggle(properties, current, DAT_1438c4880, false);
    material->decalNoFade = ReadToggle(properties, current, DAT_1438c4898, false);
    material->nonOccluder = ReadToggle(properties, current, DAT_1438c4a78, false);
    material->skewSpecularAlpha = ReadToggle(properties, current, DAT_1438c4a80, false);
    material->refraction = ReadToggle(properties, current, DAT_1438c48d0, false);
    material->refractionFalloff = ReadToggle(properties, current, DAT_1438c48d8, false);
    material->refractionPower = ReadFloat(properties, current, DAT_1438c48e0, 0.0);
    material->environmentMapping = ReadToggle(properties, current, DAT_1438c4920, false);
    material->environmentMappingMaskScale = ReadFloat(properties, current, DAT_1438c4928, 1.0);
    material->grayscaleToPaletteColor = ReadToggle(properties, current, DAT_1438c4a10, false);

    if (materialType == 0) {
        material->nonOccluder = material->nonOccluder || !material->zBufferWrite;
        FUN_1427c9620(DAT_1438c4978, EffectTexture::Base, properties, material->textures);
        if (FUN_1414982d0(properties, DAT_1438c4980))
            FUN_1427c9620(DAT_1438c4980, EffectTexture::Grayscale, properties, material->textures);
        else
            FUN_1427c9620(DAT_1438c4988, EffectTexture::Grayscale, properties, material->textures);
        FUN_1427c9620(DAT_1438c46f0, EffectTexture::Environment, properties, material->textures);
        if (HasTexture(material->textures, EffectTexture::Environment))
            material->environmentMapping = true;
        FUN_1427c9620(DAT_1438c46e0, EffectTexture::Normal, properties, material->textures);
        FUN_1427c9620(DAT_1438c46f8, EffectTexture::EnvironmentMask, properties, material->textures);

        material->bloodEnabled = ReadToggle(properties, current, DAT_1438c4998, false);
        material->effectLightingEnabled = ReadToggle(properties, current, DAT_1438c49a0, false);
        material->falloffEnabled = ReadToggle(properties, current, DAT_1438c49a8, false);
        material->falloffColorEnabled = ReadToggle(properties, current, DAT_1438c49b0, false);
        material->grayscaleToPaletteAlpha = ReadToggle(properties, current, DAT_1438c4a08, false);
        material->softEnabled = ReadToggle(properties, current, DAT_1438c4a18, false);
        if (FUN_1414982d0(properties, DAT_1438c4a20))
            ReadMaterialProperty(properties, current, DAT_1438c4a20, "#ffffff");
        else
            ReadMaterialProperty(properties, current, DAT_1438c4a28, "#ffffff");
        FUN_1427c4e00(FUN_141490280(&current), &material->emissiveColor);
        material->baseColorScale = ReadFloat(properties, current, DAT_1438c4a30, 1.0);
        material->falloffStartAngle = cosf(ReadFloat(properties, current, DAT_1438c4a38, 0.0) * degreesToRadians);
        material->falloffStopAngle = cosf(ReadFloat(properties, current, DAT_1438c4a48, 0.0) * degreesToRadians);
        material->falloffStartOpacity = ReadFloat(properties, current, DAT_1438c4a40, 0.0);
        material->falloffStopOpacity = ReadFloat(properties, current, DAT_1438c4a50, 0.0);
        material->lightingInfluence = ReadFloat(properties, current, DAT_1438c4a58, 0.0);
        material->envmapMinLOD = static_cast<uint8_t>(ReadInteger(properties, current, DAT_1438c4a60, 0));
        material->softDepth = ReadFloat(properties, current, DAT_1438c4a68, 0.0);
    } else if (materialType == 8) {
        FUN_1427c9620(DAT_1438c46d8, LightingTexture::Diffuse, properties, material->textures);
        FUN_1427c9620(DAT_1438c46e0, LightingTexture::Normal, properties, material->textures);
        FUN_1427c9620(DAT_1438c46e8, LightingTexture::SmoothSpecular, properties, material->textures);
        FUN_1427c9620(DAT_1438c4980, LightingTexture::Grayscale, properties, material->textures);
        FUN_1427c9620(DAT_1438c46f0, LightingTexture::Environment, properties, material->textures);
        FUN_1427c9620(DAT_1438c4700, LightingTexture::Glow, properties, material->textures);
        FUN_1427c9620(DAT_1438c4708, LightingTexture::InnerLayer, properties, material->textures);
        FUN_1427c9620(DAT_1438c4710, LightingTexture::Wrinkles, properties, material->textures);
        FUN_1427c9620(DAT_1438c49c0, LightingTexture::Displacement, properties, material->textures);

        material->enableEditorAlphaRef = ReadToggle(properties, current, DAT_1438c47a8, false);
        material->rimLighting = ReadToggle(properties, current, DAT_1438c47b0, false);
        material->rimPower = ReadFloat(properties, current, DAT_1438c47b8, 2.0);
        material->backLightPower = ReadFloat(properties, current, DAT_1438c47c0, 0.0);
        material->subsurfaceLighting = ReadToggle(properties, current, DAT_1438c47c8, false);
        material->subsurfaceLightingRolloff = ReadFloat(properties, current, DAT_1438c47d0, 0.30000001192092896);
        material->specularEnabled = ReadToggle(properties, current, DAT_1438c47f8, true);
        FUN_1427c4e00(ReadText(properties, current, DAT_1438c4800, "#ffffff"), &material->specularColor);
        material->specularMult = ReadFloat(properties, current, DAT_1438c4808, 80.0);
        material->smoothness = ReadFloat(properties, current, DAT_1438c4810, 1.0);
        material->fresnelPower = ReadFloat(properties, current, DAT_1438c4818, 5.0);
        material->wetnessControlSpecScale = ReadFloat(properties, current, DAT_1438c4820, -1.0);
        material->wetnessControlSpecPowerScale = ReadFloat(properties, current, DAT_1438c4828, -1.0);
        material->wetnessControlSpecMin = ReadFloat(properties, current, DAT_1438c4830, -1.0);
        material->wetnessControlEnvMapScale = ReadFloat(properties, current, DAT_1438c4838, -1.0);
        material->wetnessControlFresnelPower = ReadFloat(properties, current, DAT_1438c4840, -1.0);
        material->wetnessControlMetalness = ReadFloat(properties, current, DAT_1438c4848, -1.0);
        MaterialPath rootPath;
        MaterialPath* loadedPath = FUN_141b41d40(&rootPath, ReadText(properties, current, DAT_1438c4a70, ""));
        FUN_141b41fc0(&material->rootMaterialPath, loadedPath);
        FUN_141b41e60(&rootPath);
        if (FUN_141b42170(&material->rootMaterialPath) == 0)
            FUN_141b41e70(&material->rootMaterialPath, DAT_1438c46d0);
        material->anisoLighting = ReadToggle(properties, current, DAT_1438c4850, false);
        material->emittanceEnabled = ReadToggle(properties, current, DAT_1438c4858, false);
        if (material->emittanceEnabled)
            FUN_1427c4e00(ReadText(properties, current, DAT_1438c4860, "#ffffff"), &material->emissiveColor);
        else
            material->emissiveColor = DAT_145c0a048;
        material->emittanceMult = ReadFloat(properties, current, DAT_1438c4868, 1.0);
        material->modelSpaceNormals = ReadToggle(properties, current, DAT_1438c4870, false);
        material->externalEmittance = ReadToggle(properties, current, DAT_1438c4888, false);
        material->backLighting = ReadToggle(properties, current, DAT_1438c4890, false);
        material->receiveShadows = ReadToggle(properties, current, DAT_1438c48a0, false);
        material->hideSecret = ReadToggle(properties, current, DAT_1438c48a8, false);
        material->castShadows = ReadToggle(properties, current, DAT_1438c48b0, false);
        material->dissolveFade = ReadToggle(properties, current, DAT_1438c48b8, false);
        material->assumeShadowmask = ReadToggle(properties, current, DAT_1438c48c0, false);
        ReadMaterialProperty(properties, current, DAT_1438c48c8, false);
        const char* glowTexture = material->textures->GetPath(LightingTexture::Glow);
        material->glowmap = glowTexture && *glowTexture ? FUN_141490160(&current) : false;
        ReadMaterialProperty(properties, current, DAT_1438c48e8, "None");
        ReadMaterialProperty(properties, current, DAT_1438c48f0, 1.0);
        ReadMaterialProperty(properties, current, DAT_1438c48f8, 4.0);
        ReadMaterialProperty(properties, current, DAT_1438c4900, 1.0);
        ReadMaterialProperty(properties, current, DAT_1438c4908, 1.0);
        ReadMaterialProperty(properties, current, DAT_1438c4910, 1.0);
        ReadMaterialProperty(properties, current, DAT_1438c4918, 0.0);
        material->environmentMappingWindow = ReadToggle(properties, current, DAT_1438c4930, false);
        material->environmentMappingEye = ReadToggle(properties, current, DAT_1438c4938, false);
        ReadMaterialProperty(properties, current, DAT_1438c4940, true);
        material->hair = ReadToggle(properties, current, DAT_1438c4948, false);
        FUN_1427c4e00(ReadText(properties, current, DAT_1438c4950, "#808080"), &material->hairTintColor);
        material->tree = ReadToggle(properties, current, DAT_1438c4958, false);
        material->facegen = ReadToggle(properties, current, DAT_1438c4960, false);
        material->skinTint = ReadToggle(properties, current, DAT_1438c4968, false);
        material->tessellate = ReadToggle(properties, current, DAT_1438c4970, false);
        material->displacementTextureBias = ReadFloat(properties, current, DAT_1438c49d0, -0.5);
        material->displacementTextureScale = ReadFloat(properties, current, DAT_1438c49d8, 10.0);
        material->tessellationPNScale = ReadFloat(properties, current, DAT_1438c49e0, 1.0);
        material->tessellationBaseFactor = ReadFloat(properties, current, DAT_1438c49e8, 1.0);
        material->tessellationFadeDistance = ReadFloat(properties, current, DAT_1438c49f0, 0.0);
        material->tessellationNeedsDominantUVs = ReadToggle(properties, current, DAT_1438c49f8, false);
        material->tessellationNeedsCrackFreeNormals = ReadToggle(properties, current, DAT_1438c4a00, false);
        if (FUN_1414982d0(properties, DAT_1438c4b18))
            material->grayscalePaletteScale = ReadFloat(properties, current, DAT_1438c4b18, material->grayscalePaletteScale);
        else
            material->grayscalePaletteScale = material->hairTintColor.red;
    }

    FUN_14148a8b0(&current);
    FUN_14148a8b0(&empty);
    return true;
}
}   // namespace f4m_1427c2080
