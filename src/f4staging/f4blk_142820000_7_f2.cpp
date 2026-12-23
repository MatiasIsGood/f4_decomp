// src/f4staging/f4blk_142820000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142827000
namespace f4m_142827000 {
struct BSTextureSet;
struct MaterialColor {
  float red, green, blue;
};
struct BSLightingShaderMaterialBase {
  virtual ~BSLightingShaderMaterialBase();
  unsigned int refCount;
  float textureOffset[2][2], textureScale[2][2];
  int materialIndex;
  unsigned int hashKey, uniqueCode;
  MaterialColor specular;
  void *diffuseTexture;
  void *normalTexture;
  void *rimTexture;
  void *smoothnessTexture;
  void *lookupTexture;
  unsigned int clampMode;
  BSTextureSet *textureSet;
  float alpha, refraction, smoothness, specularScale, fresnel, wetSpecular,
      wetSpecularPower, wetSpecularMinimum, wetEnvironment, wetFresnel,
      wetMetalness, subsurface, rimLight, backLight, lookupScale;
};
extern bool FUN_1427bd000(const BSTextureSet *, const BSTextureSet *,
                          unsigned int);

// src: lighting material layout and the two texture-name comparisons
bool FUN_142827000(const BSLightingShaderMaterialBase &a,
                   const BSLightingShaderMaterialBase &b) {
  BSTextureSet *right = b.textureSet;
  BSTextureSet *left = a.textureSet;
  bool hasLeft = left != 0;
  bool hasRight = right != 0;
  if (hasLeft != hasRight || a.clampMode != b.clampMode)
    return false;
  if (fabsf(a.alpha - b.alpha) > 0.001f)
    return false;
  if (fabsf(a.smoothness - b.smoothness) > 0.001f)
    return false;
  if (fabsf(a.fresnel - b.fresnel) > 0.001f)
    return false;
  if (fabsf(a.wetSpecular - b.wetSpecular) > 0.001f)
    return false;
  if (fabsf(a.wetSpecularPower - b.wetSpecularPower) > 0.001f)
    return false;
  if (fabsf(a.wetSpecularMinimum - b.wetSpecularMinimum) > 0.001f)
    return false;
  if (fabsf(a.wetEnvironment - b.wetEnvironment) > 0.001f)
    return false;
  if (fabsf(a.wetFresnel - b.wetFresnel) > 0.001f)
    return false;
  if (fabsf(a.wetMetalness - b.wetMetalness) > 0.001f)
    return false;
  if (fabsf(a.specular.red - b.specular.red) >= 0.001f)
    return false;
  if (fabsf(a.specular.green - b.specular.green) >= 0.001f)
    return false;
  if (fabsf(a.specular.blue - b.specular.blue) >= 0.001f)
    return false;
  if (fabsf(a.specularScale - b.specularScale) > 0.001f)
    return false;
  if (fabsf(a.refraction - b.refraction) > 0.001f)
    return false;
  if (fabsf(a.subsurface - b.subsurface) > 0.001f)
    return false;
  if (fabsf(a.rimLight - b.rimLight) > 0.001f)
    return false;
  if (fabsf(a.backLight - b.backLight) > 0.001f)
    return false;
  if (fabsf(a.lookupScale - b.lookupScale) > 0.001f)
    return false;
  if (left) {
    if (!FUN_1427bd000(left, right, 0))
      return false;
    if (!FUN_1427bd000(a.textureSet, b.textureSet, 1))
      return false;
  }
  return true;
}
}   // namespace f4m_142827000
