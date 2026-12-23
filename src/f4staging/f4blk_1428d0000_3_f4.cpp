// src/f4staging/f4blk_1428d0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1428d3240
namespace f4m_1428d3240 {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);

class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  char constantGroupState[0x90];
  ImageSpaceShaderParam();
  static void *operator new(size_t n) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(n, 0, false);
  }
};
void FUN_1401e0c80(ImageSpaceShaderParam *, int, int);
template <class T> struct EffectArray {
  void *vtable;
  T *data;
  unsigned short capacity, size, used, growBy;

  void SetAt(unsigned short index, const T &value) {
    if (index >= size) {
      size = static_cast<unsigned short>(index + 1);
      if (value)
        ++used;
    } else if (value) {
      if (!data[index])
        ++used;
    } else if (data[index]) {
      --used;
    }
    data[index] = value;
  }
};

struct ImageSpaceTexture;
class ImageSpaceManager;
class ImageSpaceEffect {
public:
  void SetEffectCount(unsigned);
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
  bool bIsActive, bParamsChanged;
  EffectArray<ImageSpaceEffect *> pEffectList;
  EffectArray<ImageSpaceEffectParam *> pEffectParamList;
  EffectArray<ImageSpaceTexture *> pTextures;
  char textureAndOutputState[80];
  bool useCompute;
  char outputState[7];
};
struct ShaderBase {
  virtual void Bind();
  char shaderState[0x110];
};
struct ImageSpaceShader : ShaderBase, ImageSpaceEffect {
  char constantGroupState[0x1f0 - 0x118 - 176];
  int vertexConstants;
  char pixelGroupState[0x14];
  int pixelConstants;
};
class ImageSpaceManager {
public:
  int ScissorRect[4];
  EffectArray<ImageSpaceEffect *> pEffectList;
};

class ImageSpaceEffectBlurCS : public ImageSpaceEffect {
  int iRadius;
  bool bBrightPass, bHDRPass;
  int iBlurWidth, iBlurHeight;

public:
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
};
extern void FUN_14282c4d0(ImageSpaceShaderParam *);
extern void FUN_142805d00(void *, unsigned);
extern void FUN_1428ce830(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);
extern void FUN_1428cedd0(ImageSpaceEffect *, int, int, int);
extern void FUN_1428cee80(ImageSpaceEffect *, int, int, int, int, int);
// src: PC_PDB_2019 0x1428d3240
void ImageSpaceEffectBlurCS::Setup(ImageSpaceManager *apManager,
                                   ImageSpaceEffectParam *) {
  SetEffectCount(2);
  if (bBrightPass)
    FUN_142805d00(&pTextures, 4);
  else
    FUN_142805d00(&pTextures, 3);
  unsigned vertical = 138, horizontal = 121;
  if (iBlurHeight == 180)
    vertical = 138;
  else if (iBlurHeight == 270)
    vertical = 139;
  else if (iBlurHeight == 1024)
    vertical = 140;
  if (iBlurWidth == 320)
    horizontal = 121;
  else if (iBlurWidth == 480)
    horizontal = 122;
  else if (iBlurWidth == 1024)
    horizontal = 123;
  ImageSpaceShaderParam *p = new ImageSpaceShaderParam;
  ImageSpaceShader *s =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[vertical]);
  s->useCompute = true;
  FUN_1401e0c80(p, s->vertexConstants - 1, s->pixelConstants);
  FUN_14282c4d0(p);
  pEffectParamList.SetAt(0, p);
  if (bBrightPass)
    FUN_1428cee80(this, 0, 1, 3, 0, 0);
  else
    FUN_1428cedd0(this, 0, 1, 0);
  FUN_1428ce830(this, 0, s, p, 2);
  p = new ImageSpaceShaderParam;
  s = static_cast<ImageSpaceShader *>(apManager->pEffectList.data[horizontal]);
  s->useCompute = true;
  FUN_1401e0c80(p, s->vertexConstants - 1, s->pixelConstants);
  FUN_14282c4d0(p);
  pEffectParamList.SetAt(1, p);
  FUN_1428cedd0(this, 1, 2, 0);
  FUN_1428ce830(this, 1, s, p, 0);
}
}   // namespace f4m_1428d3240
