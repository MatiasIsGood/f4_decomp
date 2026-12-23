// src/f4staging/f4blk_1420f0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420f2990
namespace f4m_1420f2990 {
class BSGFxObject;
extern bool FUN_1420f0b10(BSGFxObject *self, char const *name, void *val);
extern unsigned int FUN_1420a1e60(void *self, void *pdata);
extern void *FUN_1420f13a0(BSGFxObject *self);
extern void FUN_1420ff050(void *self, void *pvalue);
extern bool FUN_1420f0b50(BSGFxObject *self, char const *name, void *val);
extern void FUN_1420b9c80(void *self, void *val, void *pobj);
extern bool FUN_1420a3df0(void *self, void *pdata, void *pcx);
extern bool FUN_1421ada30(void *self, void *x);
extern bool FUN_1420ced70(void *self, void *pdata, void *cx);

class NiColor {
public:
  float r, g, b;
};
struct NiColorA {
  float r, g, b, a;
};

namespace Scaleform {
namespace Render {
class __declspec(align(16)) Cxform {
public:
  Cxform();
  union {
    float M[2][4];
    __m128 rows[2];
  };
};
} // namespace Render
} // namespace Scaleform
typedef Scaleform::Render::Cxform Cxform;
struct GFxValue {
  void *pObjectInterface;
  unsigned Type;
  void *pData;
  void *auxiliary;
  GFxValue() : pObjectInterface(0), Type(0) {}
  bool managed() const { return (Type >> 6) & 1; }
  ~GFxValue() {
    if (managed())
      FUN_1420b9c80(pObjectInterface, this, pData);
  }
};
class BSGFxObject : public GFxValue {};
struct UIShaderColors {
  float BackgroundQuad[4];
  NiColorA BackgroundColor, ColorMultipliers;
  float ColorBrightness;
  unsigned EnabledStates;
  bool Enabled() const { return (EnabledStates >> 1) & 1; }
};
class BSGFxShaderFXTarget {
  void *displayVtable;
  BSGFxObject display;
  char displayState[48];
  UIShaderColors ShaderFX;
  void EnableColorMultipliers(NiColor const &, float);
};
// src: PC_PDB_2019 0x1420f2990
void BSGFxShaderFXTarget::EnableColorMultipliers(
    NiColor const &arColorMultipliers, float aBrightness) {
  NiColorA &multipliers = ShaderFX.ColorMultipliers;
  NiColorA incoming = {arColorMultipliers.r, arColorMultipliers.g,
                       arColorMultipliers.b, 1.0f};
  if (incoming.r == multipliers.r && incoming.g == multipliers.g &&
      incoming.b == multipliers.b && incoming.a == multipliers.a &&
      ShaderFX.Enabled() && aBrightness == ShaderFX.ColorBrightness)
    return;
  ShaderFX.EnabledStates |= 2;
  multipliers.r = arColorMultipliers.r;
  multipliers.g = arColorMultipliers.g;
  multipliers.b = arColorMultipliers.b;
  multipliers.a = 0;
  ShaderFX.ColorBrightness = aBrightness;
  GFxValue filters;
  if (FUN_1420f0b10(&display, "filters", &filters) &&
      (filters.Type & 0x8f) == 9 &&
      FUN_1420a1e60(filters.pObjectInterface, filters.pData)) {
    GFxValue EmptyFilters;
    FUN_1420ff050(FUN_1420f13a0(&display), &EmptyFilters);
    FUN_1420f0b50(&display, "filters", &EmptyFilters);
  }
  if (ShaderFX.Enabled()) {
    Cxform currentColorTransform;
    if (FUN_1420a3df0(display.pObjectInterface, display.pData,
                      &currentColorTransform)) {
      NiColorA colorMultiplier = multipliers;
      colorMultiplier.r *= ShaderFX.ColorBrightness;
      colorMultiplier.g *= ShaderFX.ColorBrightness;
      colorMultiplier.b *= ShaderFX.ColorBrightness;
      Cxform NewColorTransform;
      NewColorTransform.M[0][0] = colorMultiplier.r;
      NewColorTransform.M[0][1] = colorMultiplier.g;
      NewColorTransform.M[0][2] = colorMultiplier.b;
      NewColorTransform.M[0][3] = currentColorTransform.M[0][3];
      NewColorTransform.rows[1] = _mm_setzero_ps();
      if (FUN_1421ada30(&currentColorTransform, &NewColorTransform))
        FUN_1420ced70(display.pObjectInterface, display.pData,
                      &NewColorTransform);
    }
  }
}
}   // namespace f4m_1420f2990
