// src/f4staging/f4blk_142870000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428742e0
namespace f4m_1428742e0 {
class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2,
                        float afVal3);
};
class ImageSpaceTexture;
extern int FUN_1428cda60(const ImageSpaceTexture *self);

template <class T> class NiTPrimitiveArray {
public:
  virtual ~NiTPrimitiveArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class ImageSpaceEffect {
public:
  struct EffectInput;
  virtual ~ImageSpaceEffect();
  bool bIsActive, bParamsChanged;
  NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
  NiTPrimitiveArray<ImageSpaceEffectParam *> pEffectParamList;
  NiTPrimitiveArray<ImageSpaceTexture *> pTextures, pVSTextures;
  NiTPrimitiveArray<EffectInput *> pEffectInputs;
  NiTPrimitiveArray<int *> pEffectOutput;
  bool bIsComputeShader;
  unsigned iNbOutput;
  bool bUseDynamicResolution;
};

namespace BSGraphics {
enum Format : int;
struct RenderTargetProperties {
  unsigned uiWidth, uiHeight;
  Format eFormat;
  unsigned uiMultiSample;
  bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
  int iMipLevel;
  unsigned uiTextureTarget;
  bool bEnableFastClear;
};
} // namespace BSGraphics
extern const BSGraphics::RenderTargetProperties DAT_14384fd30[];
extern unsigned DAT_146732944;
extern unsigned DAT_146541efc;
extern float DAT_146541ef4;
extern float DAT_146541ef8;
extern unsigned char DAT_1438c9bc0;
extern float DAT_1438c9bc4;
extern float DAT_1438c9bc8;
extern float DAT_1438c9bcc;
extern float DAT_1438c9bd0;
extern float DAT_1438c9bd4;
extern float DAT_143850cb8;
extern float DAT_143850cbc;

static inline float Tent(float x) {
  float t = (DAT_1438c9bc4 * x + 1.0f) * 0.5f;
  if (t < 0.0f || t > 1.0f)
    return 0.0f;
  return 1.0f - fabsf(0.5f - t) * 2.0f;
}

class ImageSpaceEffectTemporalAA : public ImageSpaceEffect {
public:
  virtual bool UpdateParams(ImageSpaceEffectParam *);
  float PreviousInvTexSizeX, PreviousInvTexSizeY, PreviousDynamicWidthRatio,
      PreviousDynamicHeightRatio;
};

// src: PC_PDB_2019 0x1428742e0
bool ImageSpaceEffectTemporalAA::UpdateParams(ImageSpaceEffectParam *__formal) {
  unsigned index;
  unsigned mode = DAT_146732944;
  // Modes 1 and 2 share a shader pair, as do modes 3 and 4.
  if (mode) {
    if (mode != 1) {
      if (mode != 2)
        index = (mode - 3 <= 1) ? 4 : 0;
      else
        index = 2;
    } else
      index = 2;
  } else
    index = 0;
  if (DAT_1438c9bc0 == 1)
    index = 4;
  ImageSpaceShaderParam *param = static_cast<ImageSpaceShaderParam *>(
      pEffectParamList.m_pBase[index + DAT_146541efc]);
  int target = FUN_1428cda60(pTextures.m_pBase[0]);
  unsigned texWidth = DAT_14384fd30[target].uiWidth;
  unsigned texHeight = DAT_14384fd30[target].uiHeight;
  float width = float(texWidth);
  float invWidth = 1.0f / width;
  float height = float(texHeight);
  float invHeight = 1.0f / height;

  float jitterX = ceilf(DAT_146541ef4) > 0.5f ? -1.0f : 1.0f;
  float jitterY = ceilf(DAT_146541ef8) > 0.5f ? -1.0f : 1.0f;

  float px = DAT_146541ef4 * 0.5f * width;
  float py = DAT_146541ef8 * 0.5f * height;
  float weights[4];
  // Accumulate the four taps in column order.
  float sum = 0.0f;
  {
    float x = 0.0f * jitterX + px;
    float y = 0.0f * jitterY + py;
    weights[0] = Tent(x) * Tent(y);
    sum += weights[0];
  }
  {
    float x = 0.0f * jitterX + px;
    float y = py + jitterY;
    weights[1] = Tent(x) * Tent(y);
    sum += weights[1];
  }
  {
    float x = px + jitterX;
    float y = 0.0f * jitterY + py;
    weights[2] = Tent(x) * Tent(y);
    sum += weights[2];
  }
  {
    float x = px + jitterX;
    float y = py + jitterY;
    weights[3] = Tent(x) * Tent(y);
    sum += weights[3];
  }

  for (int i = 0; i < 4; i++)
    weights[i] /= sum;
  unsigned scaledWidth = unsigned(float(texWidth) * DAT_143850cb8);
  unsigned scaledHeight = unsigned(float(texHeight) * DAT_143850cbc);
  float dynWidth = float(scaledWidth) / float(texWidth);
  float dynHeight = float(scaledHeight) / float(texHeight);

  param->SetPixelConstant(0, invWidth, invHeight, dynWidth, dynHeight);
  param->SetPixelConstant(1, DAT_146541ef4 * 0.5f, DAT_146541ef8 * 0.5f, 0.0f,
                          0.0f);
  param->SetPixelConstant(2, weights[0], weights[1], weights[2], weights[3]);
  param->SetPixelConstant(3, jitterX * invWidth, jitterY * invHeight, 0.0f,
                          0.0f);
  param->SetPixelConstant(4, DAT_1438c9bc8, DAT_1438c9bcc, DAT_1438c9bd0,
                          DAT_1438c9bd4);
  param->SetPixelConstant(5, PreviousInvTexSizeX, PreviousInvTexSizeY,
                          PreviousDynamicWidthRatio / dynWidth,
                          PreviousDynamicHeightRatio / dynHeight);
  PreviousDynamicWidthRatio = dynWidth;
  PreviousDynamicHeightRatio = dynHeight;
  PreviousInvTexSizeX = invWidth;
  PreviousInvTexSizeY = invHeight;
  return true;
}
}   // namespace f4m_1428742e0
