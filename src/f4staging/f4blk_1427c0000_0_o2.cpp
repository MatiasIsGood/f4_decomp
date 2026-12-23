// src/f4staging/f4blk_1427c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1427c0720
namespace f4m_1427c0720 {
struct MaterialColor {
    float red;
    float green;
    float blue;
};

struct MaterialPath {
    const char* text;
};

struct TextureSet {
    const void* const* dispatch;
    
    const MaterialPath* GetPath(int32_t index) const
    {
        typedef const MaterialPath* (*GetTexturePath)(const TextureSet*, int32_t);
        return reinterpret_cast<GetTexturePath>(dispatch[40])(this, index);
    }

};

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
    std::aligned_storage<1, 1>::type materialState95;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bloodEnabled;
    std::aligned_storage<1, 1>::type materialState9c;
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
    std::aligned_storage<0x8b, 1>::type materialStatec1;
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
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
    TextureSet* textures;
    uint32_t uvTiling;
};

extern const char* DAT_1438c46d0;
void FUN_141b41ca0(MaterialPath*);
const char* FUN_141b41fe0(const MaterialPath*);
void FUN_141b41e60(MaterialPath*);
void FUN_141b41e70(MaterialPath*, const char*);
uint32_t FUN_141b42170(const MaterialPath*);

struct MaterialWriter {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* cursor;

    template<class T> void Write(T value) {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(&value);
        for (size_t i = 0; i < sizeof(T); ++i) {
            *cursor = *source++;
            ++cursor;
        }
    }

    MaterialWriter& operator<<(MaterialColor color) {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(&color);
        for (size_t i = 0; i < sizeof(color); ++i) {
            *cursor = *source++;
            ++cursor;
        }
        return *this;
    }

    template<class T> MaterialWriter& operator<<(const T& field) {
        Write(field);
        return *this;
    }

    void WritePath(const MaterialPath& path) {
        uint32_t length = FUN_141b42170(&path) + 1;
        const char* text = FUN_141b41fe0(&path);
        Write(length);
        for (uint32_t i = 0; i < length; ++i) {
            *cursor = *text++;
            ++cursor;
        }
    }
};

extern void FUN_141b41ed0(MaterialPath*, const MaterialPath*);
extern MaterialWriter* FUN_1427c9e60(MaterialWriter*, const MaterialPath*);
extern bool FUN_141b42020(const MaterialPath*, const char*);
extern const MaterialPath* FUN_140158810();

inline void RelativePath(MaterialPath& output, const MaterialPath* path) {
    FUN_141b41ca0(&output);
    if (FUN_141b42170(path) && (*FUN_141b41fe0(path) == '\\' || *FUN_141b41fe0(path) == '/'))
        FUN_141b41e70(&output, FUN_141b41fe0(path) + 1);
    else
        FUN_141b41ed0(&output, path);
}

void FUN_1427c0720(Material* material, MaterialWriter* writer, uint32_t shaderType)
{
    writer->Write('B');
    writer->Write('G');
    if (shaderType == 0)
        writer->Write('E');
    else
        writer->Write('S');
    writer->Write('M');
    writer->Write(uint32_t(2));
    writer->Write(material->uvTiling);
    writer->Write(material->uOffset);
    writer->Write(material->vOffset);
    writer->Write(material->uScale);
    writer->Write(material->vScale);
    writer->Write(material->alpha);
    writer->Write(material->alphaBlend);
    writer->Write(material->sourceBlend);
    writer->Write(material->destinationBlend);
    writer->Write(material->alphaTestReference);
    writer->Write(material->alphaTest);
    writer->Write(material->zBufferWrite);
    writer->Write(material->zBufferTest);
    writer->Write(material->screenSpaceReflections);
    writer->Write(material->wetnessScreenSpaceReflections);
    writer->Write(material->decal);
    writer->Write(material->twoSided);
    writer->Write(material->decalNoFade);
    writer->Write(material->nonOccluder);
    writer->Write(material->refraction);
    writer->Write(material->refractionFalloff);
    writer->Write(material->refractionPower);
    writer->Write(material->environmentMapping);
    writer->Write(material->environmentMappingMaskScale);
    writer->Write(material->grayscaleToPaletteColor);

    MaterialPath path;
    FUN_141b41ca0(&path);
    if (shaderType == 0) {
        {
            MaterialPath environment;
            MaterialPath grayscale;
            MaterialPath glow;
            MaterialPath normal;
            MaterialPath diffuse;
            TextureSet* textures = material->textures;
            RelativePath(environment, textures->GetPath(4));
            RelativePath(grayscale, textures->GetPath(3));
            RelativePath(glow, textures->GetPath(2));
            RelativePath(normal, textures->GetPath(1));
            RelativePath(diffuse, textures->GetPath(0));
            writer->WritePath(diffuse);
            writer->WritePath(normal);
            writer->WritePath(glow);
            writer->WritePath(grayscale);
            writer->WritePath(environment);
            FUN_141b41e60(&diffuse);
            FUN_141b41e60(&normal);
            FUN_141b41e60(&glow);
            FUN_141b41e60(&grayscale);
            FUN_141b41e60(&environment);
        }
        writer->Write(material->bloodEnabled);
        writer->Write(material->effectLightingEnabled);
        writer->Write(material->falloffEnabled);
        writer->Write(material->falloffColorEnabled);
        writer->Write(material->grayscaleToPaletteAlpha);
        writer->Write(material->softEnabled);
        writer->Write(material->emissiveColor.red);
        writer->Write(material->emissiveColor.green);
        writer->Write(material->emissiveColor.blue);
        writer->Write(material->baseColorScale);
        writer->Write(material->falloffStartAngle);
        writer->Write(material->falloffStopAngle);
        writer->Write(material->falloffStartOpacity);
        writer->Write(material->falloffStopOpacity);
        writer->Write(material->lightingInfluence);
        writer->Write(material->envmapMinLOD);
        writer->Write(material->softDepth);
    } else if (shaderType == 8) {
        {
            MaterialPath displacement;
            MaterialPath flow;
            MaterialPath innerLayer;
            MaterialPath glow;
            MaterialPath environment;
            MaterialPath grayscale;
            MaterialPath smoothSpec;
            MaterialPath normal;
            MaterialPath diffuse;
            TextureSet* textures = material->textures;
            RelativePath(displacement, textures->GetPath(8));
            RelativePath(flow, textures->GetPath(5));
            RelativePath(innerLayer, textures->GetPath(6));
            RelativePath(glow, textures->GetPath(2));
            RelativePath(environment, textures->GetPath(4));
            RelativePath(grayscale, textures->GetPath(3));
            RelativePath(smoothSpec, textures->GetPath(7));
            RelativePath(normal, textures->GetPath(1));
            RelativePath(diffuse, textures->GetPath(0));
            MaterialWriter* output = writer;
            output = FUN_1427c9e60(output, &diffuse);
            output = FUN_1427c9e60(output, &normal);
            output = FUN_1427c9e60(output, &smoothSpec);
            output = FUN_1427c9e60(output, &grayscale);
            output = FUN_1427c9e60(output, &environment);
            output = FUN_1427c9e60(output, &glow);
            output = FUN_1427c9e60(output, &innerLayer);
            output = FUN_1427c9e60(output, &flow);
            output = FUN_1427c9e60(output, &displacement);
            FUN_141b41e60(&diffuse);
            FUN_141b41e60(&normal);
            FUN_141b41e60(&smoothSpec);
            FUN_141b41e60(&grayscale);
            FUN_141b41e60(&environment);
            FUN_141b41e60(&glow);
            FUN_141b41e60(&innerLayer);
            FUN_141b41e60(&flow);
            FUN_141b41e60(&displacement);
        }
        *writer << material->enableEditorAlphaRef
                << material->rimLighting
                << material->rimPower
                << material->backLightPower
                << material->subsurfaceLighting
                << material->subsurfaceLightingRolloff
                << material->specularEnabled
                << material->specularColor;
        writer->Write(material->specularMult);
        writer->Write(material->smoothness);
        writer->Write(material->fresnelPower);
        writer->Write(material->wetnessControlSpecScale);
        writer->Write(material->wetnessControlSpecPowerScale);
        writer->Write(material->wetnessControlSpecMin);
        writer->Write(material->wetnessControlEnvMapScale);
        writer->Write(material->wetnessControlFresnelPower);
        writer->Write(material->wetnessControlMetalness);
        if (FUN_141b42020(&material->rootMaterialPath, DAT_1438c46d0))
            FUN_1427c9e60(writer, FUN_140158810());
        else
            FUN_1427c9e60(writer, &material->rootMaterialPath);
        writer->Write(material->anisoLighting);
        writer->Write(material->emittanceEnabled);
        if (material->emittanceEnabled) {
            writer->Write(material->emissiveColor.red);
            writer->Write(material->emissiveColor.green);
            writer->Write(material->emissiveColor.blue);
        }
        *writer << material->emittanceMult
                << material->modelSpaceNormals
                << material->externalEmittance
                << material->backLighting
                << material->receiveShadows
                << material->hideSecret
                << material->castShadows
                << material->dissolveFade
                << material->assumeShadowmask
                << material->glowmap
                << material->environmentMappingWindow
                << material->environmentMappingEye
                << material->hair
                << material->hairTintColor;
        writer->Write(material->tree);
        writer->Write(material->facegen);
        writer->Write(material->skinTint);
        writer->Write(material->tessellate);
        writer->Write(material->displacementTextureBias);
        writer->Write(material->displacementTextureScale);
        writer->Write(material->tessellationPNScale);
        writer->Write(material->tessellationBaseFactor);
        writer->Write(material->tessellationFadeDistance);
        writer->Write(material->grayscalePaletteScale);
        writer->Write(material->skewSpecularAlpha);
    }
    FUN_141b41e60(&path);
}
}   // namespace f4m_1427c0720
