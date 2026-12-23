#include "MemoryManager.h"
#include "NiPoint3.h"
class ScrapHeap { public: void *Allocate(size_t size, size_t alignment); void Deallocate(void *memory); };
extern MemoryManager &FUN_1400048a0();
struct NiPoint2 { float x, y; };
struct NiColor { float r, g, b; };
struct NiColorA { float r, g, b, a; };
class NiTexture;
class BSTextureSet;
template<class T> class NiPointer { T *pObject; };

class BSShaderMaterial {
public:
  virtual ~BSShaderMaterial();
  unsigned uiRefCount;
  NiPoint2 kTexCoordOffset[2];
  NiPoint2 kTexCoordScale[2];
  unsigned int uiHashKey;
  unsigned int uiUniqueCode;
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
  BSLightingShaderMaterialBase();
  static BSLightingShaderMaterialBase *CreateOnScrapHeap(unsigned auiFeature);
  NiColor kSpecularColor;
  NiPointer<NiTexture> spDiffuseTexture;
  NiPointer<NiTexture> spNormalTexture;
  NiPointer<NiTexture> spRimSoftLightingTexture;
  NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
  NiPointer<NiTexture> spLookupTexture;
  unsigned eTextureClampMode;
  NiPointer<BSTextureSet> spTextureSet;
  float fMaterialAlpha;
  float fRefractionPower;
  float fSmoothness;
  float fSpecularColorScale;
  float fFresnelPower;
  float fWetnessControl_SpecScale;
  float fWetnessControl_SpecPowerScale;
  float fWetnessControl_SpecMin;
  float fWetnessControl_EnvMapScale;
  float fWetnessControl_FresnelPower;
  float fWetnessControl_Metalness;
  float fSubSurfaceLightRolloff;
  float fRimLightPower;
  float fBackLightPower;
  float fLookupScale;
  unsigned LoadTextureSetLock;
};

inline void *operator new(size_t size, ScrapHeap &heap) {
  return heap.Allocate(size, 8);
}
inline void operator delete(void *memory, ScrapHeap &heap) {
  heap.Deallocate(memory);
}

class BSLightingShaderMaterial : public BSLightingShaderMaterialBase { public: virtual ~BSLightingShaderMaterial(); };
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialEnvmap();
  NiPointer<NiTexture> spEnvTexture;
  NiPointer<NiTexture> spEnvMaskTexture;
  float fEnvmapScale;
  bool bUseScreenSpaceReflections;
  bool bWetnessControl_UseScreenSpaceReflections;
};
class BSLightingShaderMaterialGlowmap : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialGlowmap();
  NiPointer<NiTexture> spGlowTexture;
};
class BSLightingShaderMaterialParallax : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialParallax();
  NiPointer<NiTexture> spHeightTexture;
};
class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialParallaxOcc();
  NiPointer<NiTexture> spHeightTexture;
  float fParallaxOccMaxPasses;
  float fParallaxOccScale;
};
class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialFace();
  NiPointer<NiTexture> spWrinklesTexture;
};
class BSLightingShaderMaterialSkinTint : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialSkinTint();
  NiColorA kTintColor;
};
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialHairTint();
  NiColor kTintColor;
};
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialLODLandscape();
  NiPointer<NiTexture> spParentDiffuseTexture;
  NiPointer<NiTexture> spParentNormalTexture;
  NiPointer<NiTexture> spLandscapeNoiseTexture;
  NiPointer<NiTexture> spLandscapeDetailNormalTexture;
  float fTerrainTexOffsetX;
  float fTerrainTexOffsetY;
  float fTerrainTexFade;
};
class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialLandscape();
  bool bLandscape_WetnessControl_UseScreenSpaceReflections[3];
  float fLandscape_WetnessControl_SpecScale[3];
  float fLandscape_WetnessControl_SpecPowerScale[3];
  float fLandscape_WetnessControl_SpecMin[3];
  float fLandscape_WetnessControl_EnvMapScale[3];
  float fLandscape_WetnessControl_FresnelPower[3];
  float fLandscape_WetnessControl_Metalness[3];
  unsigned int uiNumLandscapeTextures;
  NiPointer<NiTexture> spLandscapeDiffuseTexture[3];
  NiPointer<NiTexture> spLandscapeNormalTexture[3];
  NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];
  NiPointer<NiTexture> spLandscapeLODBlendTexture;
  NiPointer<NiTexture> spLandscapeNoiseTexture;
  NiPointer<NiTexture> spLandscapeDetailNormalTexture;
  NiColorA kLandBlendParams;
  float fTerrainTexOffsetX;
  float fTerrainTexOffsetY;
  float fTerrainTexFade;
};
class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialEye();
  NiPointer<NiTexture> spEnvTexture;
  NiPointer<NiTexture> spEnvMaskTexture;
  NiPoint3 kEyeCenter[2];
  float fEnvmapScale;
};
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialMultiLayerParallax();
  NiPointer<NiTexture> spLayerTexture;
  NiPointer<NiTexture> spEnvTexture;
  NiPointer<NiTexture> spEnvMaskTexture;
  float fParallaxLayerThickness;
  float fParallaxRefractionScale;
  float fParallaxInnerLayerUScale;
  float fParallaxInnerLayerVScale;
  float fEnvmapScale;
};
class BSLightingShaderMaterialSnow : public BSLightingShaderMaterialBase {
public:
  BSLightingShaderMaterialSnow();
  NiColorA kSparkleParams;
};

// src: PC_PDB_2019 0x142826cb0
BSLightingShaderMaterialBase *BSLightingShaderMaterialBase::CreateOnScrapHeap(unsigned auiFeature) {
  switch (auiFeature) {
    case 0:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterial;
    case 1:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialEnvmap;
    case 2:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialGlowmap;
    case 3:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialParallax;
    case 7:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialParallaxOcc;
    case 4:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialFace;
    case 5:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialSkinTint;
    case 6:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialHairTint;
    case 9:
    case 18:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialLODLandscape;
    case 8:
    case 19:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialLandscape;
    case 16:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialEye;
    case 11:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialMultiLayerParallax;
    case 10:
    case 14:
      return new (*FUN_1400048a0().GetThreadScrapHeap()) BSLightingShaderMaterialSnow;
    default:
      return 0;
  }
}
