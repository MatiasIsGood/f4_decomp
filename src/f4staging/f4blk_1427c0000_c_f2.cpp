// src/f4staging/f4blk_1427c0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427cc150
namespace f4m_1427cc150 {
struct FUN_1427cc150_Data
{
    uint8_t unk00[0x54];
    float   value; // 0x54
};

// Reasoned: sets the data's value (at 0x58 -> 0x54), never below 0.
struct FUN_1427cc150_Owner
{
    void FUN_1427cc150(float value);

    uint8_t             unk00[0x58];
    FUN_1427cc150_Data* data; // 0x58
};

void FUN_1427cc150_Owner::FUN_1427cc150(float value)
{
    data->value = value < 0.0f ? 0.0f : value;
}
}   // namespace f4m_1427cc150

// @f4 0x1427ccb70
namespace f4m_1427ccb70 {
struct Texture;
struct TextureMethods {
  void *destructor;
  void (*deleteThis)(Texture *);
};
struct Texture {
  TextureMethods *methods;
  long references;
};

struct TextureRef {
  Texture *value;

  void operator=(const TextureRef &other) {
    Texture *previous = value;
    Texture *replacement = other.value;
    if (previous != replacement) {
      if (replacement)
        _InterlockedIncrement(&replacement->references);
      value = replacement;
      if (previous) {
        long remaining = _InterlockedDecrement(&previous->references);
        if (remaining == 0)
          previous->methods->deleteThis(previous);
      }
    }
  }
};

extern TextureRef DAT_146541fa8, DAT_146541fc8;
struct Color {
  float r, g, b;
  Color operator*(float scale) const {
    Color result = *this;
    result.r *= scale;
    result.g *= scale;
    result.b *= scale;
    return result;
  }
  bool operator==(const Color &rhs) const {
    return r == rhs.r && g == rhs.g && b == rhs.b;
  }
};
extern Color DAT_145c0a048;
struct LightingMaterial {
  char parameters[0x38];
  Color specular;
  float gloss;
  TextureRef normal;
  char textureData[0x20];
  unsigned normalMode;
  char materialData[0x14];
  float emissiveScale, intensity;
  char lightingData[0x30];
  TextureRef environment;
};
struct SceneObject;
struct SceneMethods {
  void *baseMethods[6];
  void *(*asFadeNode)(SceneObject *);
  void *objectMethods[38];
  void (*setCulled)(SceneObject *, bool);
};
struct SceneObject {
  SceneMethods *methods;
  char objectData[0x20];
  SceneObject *parent;
  char transform[0xd8];
  uint64_t flags;
  bool isFadeBoundary() const { return ((flags >> 14) & 1) != 0; }
};

struct Geometry : SceneObject {
  char geometryData[0x30];
  void *skin;
  void *rendererData;
  uint64_t geometryFlags;
  unsigned attributeOffset(unsigned index) const {
    return static_cast<unsigned>((geometryFlags >> (4 * index + 2)) & 0x3c);
  }
};

struct BSLightingShaderProperty {
  char propertyData[0x30];
  uint64_t flags;
  char renderData[0x20];
  LightingMaterial *material;
};
extern void FUN_1427bc3e0(BSLightingShaderProperty *, unsigned, bool);

extern uint64_t FUN_141bb1620(Geometry *);
struct TextureManager;
extern TextureManager DAT_1461e0900;
extern bool FUN_141d0f800(TextureManager *, Texture *);

void FUN_1427ccb70(BSLightingShaderProperty *property, Geometry *geometry) {
  FUN_1427bc3e0(property, 37, geometry->attributeOffset(5) != 0);
  for (SceneObject *node = geometry; node->parent; node = node->parent) {
    if (node->isFadeBoundary() && node->methods->asFadeNode(node))
      break;
  }
  if (!(FUN_141bb1620(geometry) & 0x80200000000000ull))
    geometry->methods->setCulled(geometry, true);
  if (!(FUN_141bb1620(geometry) & 0x401000000000000ull) &&
      !((property->flags & (1ull << 12)) > 0))
    geometry->methods->setCulled(geometry, true);
  LightingMaterial *material = property->material;
  if ((property->flags & (1ull << 20)) > 0) {
    material->normal = DAT_146541fa8;
    material->normalMode = 3;
  }
  if ((property->flags & 1) > 0 && property->material->emissiveScale < 0.f)
    material->emissiveScale = 1.f;
  if ((property->flags & (1ull << 61)) > 0 &&
      !((property->flags & (1ull << 37)) > 0))
    FUN_1427bc3e0(property, 61, false);
  if ((property->flags & (1ull << 17)) > 0 && !geometry->skin)
    FUN_1427bc3e0(property, 17, false);
  if ((property->flags & 1) > 0 &&
      property->material->specular * property->material->intensity ==
          DAT_145c0a048)
    FUN_1427bc3e0(property, 0, false);
  if ((property->flags & (1ull << 38)) > 0 && (property->flags & 128) > 0)
    FUN_1427bc3e0(property, 38, false);
  if ((property->flags & 128) > 0) {
    LightingMaterial *active = property->material;
    if (!FUN_141d0f800(&DAT_1461e0900, active->environment.value))
      active->environment = DAT_146541fc8;
  }
  FUN_1427bc3e0(property, 40, false);
}
}   // namespace f4m_1427ccb70

// @f4 0x1427cce90
namespace f4m_1427cce90 {
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI DAT_146721908;   // BSLightingShaderProperty::ms_RTTI

class NiColor
{
public:
    float r;
    float g;
    float b;
    bool operator==(const NiColor& c) const { return r == c.r && g == c.g && b == c.b; }
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void VFunc01();
    virtual const NiRTTI* GetRTTI() const;   // 10
};

class BSShaderProperty : public NiObject
{
public:
    virtual bool CanMerge(const BSShaderProperty* apProp) const;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float fAlpha;                  // 28
    int iLastRenderPassState;      // 2c
    uint64_t ulFlags;              // 30
    uint64_t kRenderPassList;      // 38
    uint64_t kDebugRenderPassList; // 40
    uint64_t pFadeNode;            // 48
    uint64_t pEffectData;          // 50
    uint64_t pMaterial;            // 58
    unsigned int uiLastAccumTime;  // 60
    float fLODFade;                // 64
    uint64_t ClearRenderPassesLock;// 68
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual bool CanMerge(const BSShaderProperty* apProp) const;
    float kProjectedUVParams[4];     // 70
    float kProjectedUVColor[4];      // 80
    uint64_t kDepthMapRenderPassListA; // 90
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t pDepthRenderPass;       // a8
    uint64_t kForwardPassList;       // b0
    NiColor* pEmitColor;             // b8
    uint64_t rootName;               // c0
    float fEmitColorScale;           // c8
};

inline bool NiIsExactKindOf(const NiRTTI* pRTTI, const NiObject* pObject)
{
    bool bResult;
    if (!pObject)
        bResult = false;
    else
        bResult = pObject->GetRTTI() == pRTTI;
    return bResult;
}

// src: PC_PDB_2019 0x1427cce90
bool BSLightingShaderProperty::CanMerge(const BSShaderProperty* apProp) const
{
    if (!BSShaderProperty::CanMerge(apProp))
        return false;
    const BSLightingShaderProperty* pOther = NiIsExactKindOf(&DAT_146721908, apProp) ? (const BSLightingShaderProperty*)apProp : 0;
    return pOther ? (((!pEmitColor && !pOther->pEmitColor) || (pEmitColor && pOther->pEmitColor && *pEmitColor == *pOther->pEmitColor)) && fEmitColorScale == pOther->fEmitColorScale) : false;
}
}   // namespace f4m_1427cce90

// @f4 0x1427ccf60
namespace f4m_1427ccf60 {
struct NiTexture {
    virtual ~NiTexture();
    virtual void DeleteThis();
    volatile long refCount;

    unsigned DecRefCount() {
        unsigned refs = static_cast<unsigned>(_InterlockedDecrement(&refCount));
        if (!refs)
            DeleteThis();
        return refs;
    }
};
struct TextureRef {
    NiTexture* texture;
    void clear() {
        NiTexture* old = texture;
        if (old) {
            texture = 0;
            old->DecRefCount();
        }
    }
};
extern TextureRef DAT_146541ff8;
struct BSLightingShaderMaterialLandscape {
    unsigned char materialData[0x48];
    TextureRef baseTextures[5];
    unsigned char baseSettings[0x94-0x70];
    float wetness[6];
    unsigned char lightingAndFlags[0xc4-0xac];
    float layerWetness[6][3];
    unsigned layerCount;
    enum { diffuseStart = 0, normalStart = 3, maskStart = 6 };
    TextureRef layerTextures[9];
};
struct LandscapeProperty {
    unsigned char propertyState[0x58];
    BSLightingShaderMaterialLandscape* material;
};
struct LandscapeTextureSet;
struct LandscapeTextureMethods {
    void* precedingMethods[43];
    void (*load)(LandscapeTextureSet*, unsigned, TextureRef&, bool);
};
struct LandscapeTextureSet {
    LandscapeTextureMethods* methods;
};
struct LandscapeSettings {
    unsigned char textureSettings[0x3c];
    float wetness[6];
};
// src: reasoned from the landscape texture slots, wetness settings and layer count.
void ApplyLandscapeTextureLayer(LandscapeProperty& property, unsigned layer, LandscapeTextureSet* textures, const LandscapeSettings& settings) {
    if (layer > 3)
        return;
    BSLightingShaderMaterialLandscape& material = *property.material;
    TextureRef *diffuse, *normal, *mask;
    float *specularScale, *specularPower, *specularVariance, *environmentScale, *fresnelPower, *metalness;
    if (layer == 0) {
        diffuse = &material.baseTextures[0];
        normal = &material.baseTextures[1];
        mask = &material.baseTextures[3];
        specularScale = &material.wetness[0];
        specularPower = &material.wetness[1];
        specularVariance = &material.wetness[2];
        environmentScale = &material.wetness[3];
        fresnelPower = &material.wetness[4];
        metalness = &material.wetness[5];
    } else {
        size_t index = layer - 1;
        diffuse = &material.layerTextures[index];
        normal = &material.layerTextures[material.normalStart + index];
        mask = &material.layerTextures[material.maskStart + index];
        specularScale = &material.layerWetness[0][index];
        specularPower = &material.layerWetness[1][index];
        specularVariance = &material.layerWetness[2][index];
        environmentScale = &material.layerWetness[3][index];
        fresnelPower = &material.layerWetness[4][index];
        metalness = &material.layerWetness[5][index];
    }
    if (textures) {
        textures->methods->load(textures, 0, *diffuse, true);
        textures->methods->load(textures, 1, *normal, false);
        textures->methods->load(textures, 7, *mask, false);
        if (settings.wetness[0] != -1.0f)
            *specularScale = settings.wetness[0];
        if (settings.wetness[1] != -1.0f)
            *specularPower = settings.wetness[1];
        if (settings.wetness[2] != -1.0f)
            *specularVariance = settings.wetness[2];
        if (settings.wetness[3] != -1.0f)
            *environmentScale = settings.wetness[3];
        if (settings.wetness[4] != -1.0f)
            *fresnelPower = settings.wetness[4];
        if (settings.wetness[5] != -1.0f)
            *metalness = settings.wetness[5];
    } else {
        diffuse->clear();
        normal->clear();
    }
    if (diffuse->texture && !normal->texture) {
        NiTexture* fallback = DAT_146541ff8.texture;
        if (fallback) {
            _InterlockedIncrement(&fallback->refCount);
            normal->texture = fallback;
        }
    }
    if (diffuse->texture) {
        if (layer > material.layerCount)
            material.layerCount = layer;
    } else {
        material.layerCount = 0;
        while (material.layerTextures[material.layerCount].texture && material.layerCount < 3)
            ++material.layerCount;
    }
}
}   // namespace f4m_1427ccf60
