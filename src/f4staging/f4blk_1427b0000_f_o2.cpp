// src/f4staging/f4blk_1427b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1427bf030
namespace f4m_1427bf030 {
// Three float channels.  src: symbol map (the bound colour reader's signature names this type)
struct MaterialColor_1427bf030 {
  float red;
  float green;
  float blue;
};

// Four float channels.
struct ColorA_1427bf030 {
  float red;
  float green;
  float blue;
  float alpha;
};

// A pair of floats.
struct Point2_1427bf030 {
  float x;
  float y;
};

// A heap array of controller pointers: the allocator block, then the element count.
struct ControllerArray_1427bf030 {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
};

struct StringPoolEntry;

// A pooled string.  src: symbol map (the bound path reader's signature names this type)
struct MaterialPath_1427bf030 {
  StringPoolEntry *entry;
  const char *Text() const;
  uint32_t Length() const;
};

// src: RTTI
struct TextureSet_1427bf030;

// The virtual table of the texture set, one named entry per slot.
struct TextureSetDispatch_1427bf030 {
  const void *destructor;
  // reasoned name: called when the last reference goes away
  void (*unk08)(TextureSet_1427bf030 *);
  const void *unk010;
  const void *unk018;
  const void *unk020;
  const void *unk028;
  const void *unk030;
  const void *unk038;
  const void *unk040;
  const void *unk048;
  const void *unk050;
  const void *unk058;
  const void *unk060;
  const void *unk068;
  const void *unk070;
  const void *unk078;
  const void *unk080;
  const void *unk088;
  const void *unk090;
  const void *unk098;
  const void *unk0a0;
  const void *unk0a8;
  const void *unk0b0;
  const void *unk0b8;
  const void *unk0c0;
  const void *unk0c8;
  const void *unk0d0;
  const void *unk0d8;
  const void *unk0e0;
  const void *unk0e8;
  const void *unk0f0;
  const void *unk0f8;
  const void *unk100;
  const void *unk108;
  const void *unk110;
  const void *unk118;
  const void *unk120;
  const void *unk128;
  const void *unk130;
  const void *unk138;
  const void *unk140;
  const void *unk148;
  const void *unk150;
  const void *unk158;
  // reasoned name: stores the path of one texture slot
  void (*unk160)(TextureSet_1427bf030 *, int32_t, const char *);
};

// The texture set a material owns.
struct TextureSet_1427bf030 {
  const TextureSetDispatch_1427bf030 *dispatch;
  long refCount;
  MaterialPath_1427bf030 paths[10];

  uint32_t IncRef() { return (uint32_t)_InterlockedIncrement(&refCount); }

  uint32_t DecRef() {
    uint32_t remaining = (uint32_t)_InterlockedDecrement(&refCount);
    if (remaining == 0)
      dispatch->unk08(this);
    return remaining;
  }
};

// The serialized state of one shader material.
// src: PC_PDB_2019 0x1427bf030
struct BSShaderData_1427bf030 {
  uint32_t refCount;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eLightingShader;
  // src: PC_PDB_2019 0x1427bf030
  bool bSpecularEnabled;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor_1427bf030 SpecularColor;
  // src: PC_PDB_2019 0x1427bf030
  float fSpecularMult;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor_1427bf030 EmittanceColor;
  // src: PC_PDB_2019 0x1427bf030
  float fEmittanceColorScale;
  // src: PC_PDB_2019 0x1427bf030
  float fLightingInfluence;
  // src: PC_PDB_2019 0x1427bf030
  uint8_t ucEnvmapMinLOD;
  // src: PC_PDB_2019 0x1427bf030
  float fSmoothness;
  // src: PC_PDB_2019 0x1427bf030
  float fFresnelPower_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecPowerScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecMin_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_EnvMapScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_FresnelPower_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_Metalness_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  bool bWetnessControl_ScreenSpaceReflections;
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath_1427bf030 rootMaterialPath;
  // src: PC_PDB_2019 0x1427bf030
  float fAlpha;
  // src: PC_PDB_2019 0x1427bf030
  float fEmittanceMult;
  // src: PC_PDB_2019 0x1427bf030
  float fLookupScale;
  // src: PC_PDB_2019 0x1427bf030
  bool bEmitEnabled;
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath_1427bf030 materialPath;
  // src: PC_PDB_2019 0x1427bf030
  bool bAlphaBlend;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaSrcBlendMode;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaDestBlendMode;
  // src: PC_PDB_2019 0x1427bf030
  bool bAlphaTest;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaTestFunction;
  // src: PC_PDB_2019 0x1427bf030
  uint8_t ucAlphaTestRef;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnableEditorAlphaRef;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexColors;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexAlpha;
  // src: PC_PDB_2019 0x1427bf030
  bool bModelSpaceNormals;
  // src: PC_PDB_2019 0x1427bf030
  bool bDecal;
  // src: PC_PDB_2019 0x1427bf030
  bool bExternalEmittance;
  // src: PC_PDB_2019 0x1427bf030
  bool bHideSecret;
  // src: PC_PDB_2019 0x1427bf030
  bool bNoFade;
  // src: PC_PDB_2019 0x1427bf030
  bool bDismemberment;
  // src: PC_PDB_2019 0x1427bf030
  bool bFacegen;
  // src: PC_PDB_2019 0x1427bf030
  bool SkinTint;
  // src: PC_PDB_2019 0x1427bf030
  bool bHair;
  // src: PC_PDB_2019 0x1427bf030
  bool bTwoSided;
  // src: PC_PDB_2019 0x1427bf030
  bool bTree;
  // src: PC_PDB_2019 0x1427bf030
  bool bBloodEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bUniqueAlphaProperty;
  // src: PC_PDB_2019 0x1427bf030
  bool bEffectLightingEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bCastShadows;
  // src: PC_PDB_2019 0x1427bf030
  bool bReceiveShadows;
  // src: PC_PDB_2019 0x1427bf030
  bool bDissolveFade;
  // src: PC_PDB_2019 0x1427bf030
  bool bGlowmap;
  // src: PC_PDB_2019 0x1427bf030
  bool bAssumeShadowmask;
  // src: PC_PDB_2019 0x1427bf030
  bool bScreenSpaceReflections;
  // src: PC_PDB_2019 0x1427bf030
  bool bNonOccluder;
  // src: PC_PDB_2019 0x1427bf030
  bool bSkewSpecularAlpha;
  // src: PC_PDB_2019 0x1427bf030
  bool Tessellate;
  // src: PC_PDB_2019 0x1427bf030
  bool bBackLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bSubSurfaceLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bRimLighting;
  // src: PC_PDB_2019 0x1427bf030
  float fSubSurfaceRolloff;
  // src: PC_PDB_2019 0x1427bf030
  float fRimPower;
  // src: PC_PDB_2019 0x1427bf030
  float fBackLightPower;
  // src: PC_PDB_2019 0x1427bf030
  bool bAnisoLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bZBufferWrite;
  // src: PC_PDB_2019 0x1427bf030
  bool bZBufferTest;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefraction;
  // src: PC_PDB_2019 0x1427bf030
  float fRefractionPower;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefractionFalloff;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pLightingFloatControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pLightingUShortControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pLightingColorControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pEffectFloatControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pEffectColorControllerA;
  // src: PC_PDB_2019 0x1427bf030
  void *pAlphaRefTestController;
  // src: PC_PDB_2019 0x1427bf030
  bool bParallax;
  // src: PC_PDB_2019 0x1427bf030
  bool bParallaxOcclusion;
  // src: PC_PDB_2019 0x1427bf030
  bool bMultiLayerParallax;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxOcclusionHeightScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxOcclusionMaxPasses;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxLayerThickness;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxRefractionScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxInnerLayerUScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxInnerLayerVScale;
  // src: PC_PDB_2019 0x1427bf030
  float fDisplacementTextureBias;
  // src: PC_PDB_2019 0x1427bf030
  float fDisplacementTextureScale;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationPNScale;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationFadeDistance;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationBaseFactor;
  // src: PC_PDB_2019 0x1427bf030
  bool bTessellationNeedsDominantUVs;
  // src: PC_PDB_2019 0x1427bf030
  bool bTessellationNeedsCrackFreeNormals;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMapping;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMappingEye;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMappingWindow;
  // src: PC_PDB_2019 0x1427bf030
  float fEnvironmentMappingMaskScale;
  // src: PC_PDB_2019 0x1427bf030
  int32_t iSkyTYpe;
  // src: PC_PDB_2019 0x1427bf030
  bool bReflectionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bSilhouetteReflectionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefractionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bDepthEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexUVEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexAlphaDepthEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bFoggingEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bFalloffEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bRGBFalloffEnabled;
  // src: PC_PDB_2019 0x1427bf030
  ColorA_1427bf030 FalloffData;
  // src: PC_PDB_2019 0x1427bf030
  bool bSoftEnabled;
  // src: PC_PDB_2019 0x1427bf030
  float fSoftDepth;
  // src: PC_PDB_2019 0x1427bf030
  Point2_1427bf030 UVoffset;
  // src: PC_PDB_2019 0x1427bf030
  Point2_1427bf030 UVScale;
  // src: PC_PDB_2019 0x1427bf030
  bool bGrayscaleToPaletteColor;
  // src: PC_PDB_2019 0x1427bf030
  bool bGrayscaleToPaletteAlpha;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor_1427bf030 HairTintColor;
  // src: PC_PDB_2019 0x1427bf030
  TextureSet_1427bf030 *spTextureSet;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eClampMode;
};
static_assert(sizeof(BSShaderData_1427bf030) == 480, "shader data size");

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern const char *DAT_1438c46d0;
extern const MaterialColor_1427bf030 DAT_145c0a048;

void FUN_141b0f450(void *, int *);
void *FUN_141b0efd0(void *, size_t, uint32_t, bool);
TextureSet_1427bf030 *FUN_1404c43e0(void *);
void FUN_141b41ca0(MaterialPath_1427bf030 *);
MaterialPath_1427bf030 *FUN_141b41d40(MaterialPath_1427bf030 *, const char *);
MaterialPath_1427bf030 *FUN_141b41fc0(MaterialPath_1427bf030 *destination, MaterialPath_1427bf030 *source);
const char *FUN_141b41fe0(const MaterialPath_1427bf030 *);
void FUN_141b41e60(MaterialPath_1427bf030 *);
void FUN_141b41e70(MaterialPath_1427bf030 *, const char *);
uint32_t FUN_141b42170(const MaterialPath_1427bf030 *);

inline const char *MaterialPath_1427bf030::Text() const { return FUN_141b41fe0(this); }

inline uint32_t MaterialPath_1427bf030::Length() const { return FUN_141b42170(this); }

// A read cursor over a block of serialized bytes.  src: symbol map (the bound colour and path
// readers' signatures name this type)
struct MaterialReader_1427bf030 {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;

  void ReadByte(uint8_t &value) {
    value = *cursor;
    ++cursor;
  }

  // Scalars are stored byte by byte.
  template <class T> void Read(T &value) {
    uint8_t *bytes = reinterpret_cast<uint8_t *>(&value);
    for (size_t index = 0; index < sizeof(T); ++index)
      ReadByte(bytes[index]);
  }

  // A path is a length followed by that many characters; an empty one leaves the destination alone.
  void ReadPath(MaterialPath_1427bf030 &path) {
    uint32_t length;
    Read(length);
    if (length != 0) {
      MaterialPath_1427bf030 temporary;
      MaterialPath_1427bf030 *decoded =
          FUN_141b41d40(&temporary, reinterpret_cast<const char *>(cursor));
      FUN_141b41fc0(&path, decoded);
      FUN_141b41e60(&temporary);
      cursor += length;
    }
  }
};

MaterialReader_1427bf030 *FUN_1427c99f0(MaterialReader_1427bf030 *, void *);
MaterialReader_1427bf030 *FUN_1427c9dd0(MaterialReader_1427bf030 *, MaterialPath_1427bf030 *);

// Reads one texture path and hands it to the texture set.
inline void ReadTexture_1427bf030(MaterialReader_1427bf030 *reader, MaterialPath_1427bf030 &texName,
                        BSShaderData_1427bf030 *shaderData, int32_t slot) {
  reader->ReadPath(texName);
  TextureSet_1427bf030 *textures = shaderData->spTextureSet;
  const TextureSetDispatch_1427bf030 *dispatch = textures->dispatch;
  const char *text = texName.Text();
  dispatch->unk160(textures, slot, text);
}

// BSShaderData::LoadBinary: fills the material from its binary form; effect materials are type 0, lighting
// materials type 8.
// src: PC_PDB_2019 0x1427bf030
void FUN_1427bf030(BSShaderData_1427bf030 *shaderData, MaterialReader_1427bf030 &arStreamer,
                   uint32_t aeShaderType) {
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath_1427bf030 texName;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t version = 0;
  FUN_141b41ca0(&texName);
  if (!shaderData->spTextureSet) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void *storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(TextureSet_1427bf030), 0, false);
    TextureSet_1427bf030 *textures = storage ? FUN_1404c43e0(storage) : nullptr;
    TextureSet_1427bf030 *oldTextures = shaderData->spTextureSet;
    if (oldTextures != textures) {
      if (textures)
        textures->IncRef();
      shaderData->spTextureSet = textures;
      if (oldTextures)
        oldTextures->DecRef();
    }
  }

  uint32_t signature;
  arStreamer.Read(signature);
  arStreamer.Read(version);
  arStreamer.Read(shaderData->eClampMode);
  arStreamer.Read(shaderData->UVoffset.x);
  arStreamer.Read(shaderData->UVoffset.y);
  arStreamer.Read(shaderData->UVScale.x);
  arStreamer.Read(shaderData->UVScale.y);
  arStreamer.Read(shaderData->fAlpha);
  arStreamer.Read(shaderData->bAlphaBlend);
  arStreamer.Read(shaderData->eAlphaSrcBlendMode);
  arStreamer.Read(shaderData->eAlphaDestBlendMode);
  arStreamer.Read(shaderData->ucAlphaTestRef);
  arStreamer.Read(shaderData->bAlphaTest);
  arStreamer.Read(shaderData->bZBufferWrite);
  arStreamer.Read(shaderData->bZBufferTest);
  arStreamer.Read(shaderData->bScreenSpaceReflections);
  arStreamer.Read(shaderData->bWetnessControl_ScreenSpaceReflections);
  arStreamer.Read(shaderData->bDecal);
  arStreamer.Read(shaderData->bTwoSided);
  arStreamer.Read(shaderData->bNoFade);
  arStreamer.Read(shaderData->bNonOccluder);
  arStreamer.Read(shaderData->bRefraction);
  arStreamer.Read(shaderData->bRefractionFalloff);
  arStreamer.Read(shaderData->fRefractionPower);
  arStreamer.Read(shaderData->bEnvironmentMapping);
  arStreamer.Read(shaderData->fEnvironmentMappingMaskScale);
  arStreamer.Read(shaderData->bGrayscaleToPaletteColor);


  if (aeShaderType == 0) {
    shaderData->bNonOccluder = shaderData->bNonOccluder || !shaderData->bZBufferWrite;
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 0);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 1);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 2);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 3);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 4);
    arStreamer.Read(shaderData->bBloodEnabled);
    arStreamer.Read(shaderData->bEffectLightingEnabled);
    arStreamer.Read(shaderData->bFalloffEnabled);
    arStreamer.Read(shaderData->bRGBFalloffEnabled);
    arStreamer.Read(shaderData->bGrayscaleToPaletteAlpha);
    arStreamer.Read(shaderData->bSoftEnabled);
    arStreamer.Read(shaderData->EmittanceColor.red);
    arStreamer.Read(shaderData->EmittanceColor.green);
    arStreamer.Read(shaderData->EmittanceColor.blue);
    arStreamer.Read(shaderData->fEmittanceColorScale);
    arStreamer.Read(shaderData->FalloffData.red);
    arStreamer.Read(shaderData->FalloffData.green);
    arStreamer.Read(shaderData->FalloffData.blue);
    arStreamer.Read(shaderData->FalloffData.alpha);
    arStreamer.Read(shaderData->fLightingInfluence);
    arStreamer.Read(shaderData->ucEnvmapMinLOD);
    arStreamer.Read(shaderData->fSoftDepth);
  } else if (aeShaderType == 8) {
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 0);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 1);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 7);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 3);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 4);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 2);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 6);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 5);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 8);
    arStreamer.Read(shaderData->bEnableEditorAlphaRef);
    arStreamer.Read(shaderData->bRimLighting);
    arStreamer.Read(shaderData->fRimPower);
    arStreamer.Read(shaderData->fBackLightPower);
    arStreamer.Read(shaderData->bSubSurfaceLighting);
    arStreamer.Read(shaderData->fSubSurfaceRolloff);
    arStreamer.Read(shaderData->bSpecularEnabled);
    MaterialReader_1427bf030 *section = FUN_1427c99f0(&arStreamer, &shaderData->SpecularColor);
    section->Read(shaderData->fSpecularMult);
    section->Read(shaderData->fSmoothness);
    section->Read(shaderData->fFresnelPower_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecPowerScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecMin_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_EnvMapScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_FresnelPower_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_Metalness_ShaderDataEntry);
    FUN_1427c9dd0(&arStreamer, &shaderData->rootMaterialPath);
    if (shaderData->rootMaterialPath.Length() == 0)
      FUN_141b41e70(&shaderData->rootMaterialPath, DAT_1438c46d0);
    arStreamer.Read(shaderData->bAnisoLighting);
    arStreamer.Read(shaderData->bEmitEnabled);
    if (shaderData->bEmitEnabled) {
      arStreamer.Read(shaderData->EmittanceColor.red);
      arStreamer.Read(shaderData->EmittanceColor.green);
      arStreamer.Read(shaderData->EmittanceColor.blue);
    } else {
      shaderData->EmittanceColor = DAT_145c0a048;
    }
    arStreamer.Read(shaderData->fEmittanceMult);
    arStreamer.Read(shaderData->bModelSpaceNormals);
    arStreamer.Read(shaderData->bExternalEmittance);
    arStreamer.Read(shaderData->bBackLighting);
    arStreamer.Read(shaderData->bReceiveShadows);
    arStreamer.Read(shaderData->bHideSecret);
    arStreamer.Read(shaderData->bCastShadows);
    arStreamer.Read(shaderData->bDissolveFade);
    arStreamer.Read(shaderData->bAssumeShadowmask);
    arStreamer.Read(shaderData->bGlowmap);
    arStreamer.Read(shaderData->bEnvironmentMappingWindow);
    arStreamer.Read(shaderData->bEnvironmentMappingEye);
    arStreamer.Read(shaderData->bHair);
    section = FUN_1427c99f0(&arStreamer, &shaderData->HairTintColor);
    section->Read(shaderData->bTree);
    section->Read(shaderData->bFacegen);
    section->Read(shaderData->SkinTint);
    section->Read(shaderData->Tessellate);
    section->Read(shaderData->fDisplacementTextureBias);
    section->Read(shaderData->fDisplacementTextureScale);
    section->Read(shaderData->fTessellationPNScale);
    section->Read(shaderData->fTessellationBaseFactor);
    section->Read(shaderData->fTessellationFadeDistance);
    section->Read(shaderData->fLookupScale);
    if (version >= 1) {
      arStreamer.Read(shaderData->bSkewSpecularAlpha);
    }
  }
  FUN_141b41e60(&texName);
}
}   // namespace f4m_1427bf030
