// src/f4staging/f4blk_142830000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x142833b20
namespace f4m_142833b20 {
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

  void SetAt(unsigned index, const T &value) {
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
  char textureAndOutputState[88];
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

class NiTexture {
public:
  virtual ~NiTexture();
  virtual void DeleteThis();
  long referenceCount;
  void IncRefCount() { _InterlockedIncrement(&referenceCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&referenceCount);
    if (remaining == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *value = 0) : ptr(value) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.ptr;
    T *old = ptr;
    if (old == next)
      return *this;
    if (next)
      next->IncRefCount();
    ptr = next;
    if (!old)
      return *this;
    old->DecRefCount();
    return *this;
  }
};
struct ImageSpaceTexture {
  bool bForceAniso;
  NiPointer<NiTexture> pTexture;
  int iRenderTarget, iDepthBuffer, iStencilBuffer;
  int iFilterMode, iClampMode;
  bool AcquiredTarget;
  ImageSpaceTexture()
      : bForceAniso(false), iRenderTarget(-1), iDepthBuffer(-1),
        iStencilBuffer(-1), iFilterMode(0), iClampMode(0),
        AcquiredTarget(false) {}
  static void *operator new(size_t size) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
class ImageSpaceEffectVatsTarget : public ImageSpaceEffect {
public:
  virtual void Setup(ImageSpaceManager *apManager, ImageSpaceEffectParam *);
  NiPointer<NiTexture> spEffectsTexture, spVScanTexture;
};
extern bool DAT_1467230d4;
extern void FUN_142805d00(void *, unsigned);
extern void FUN_1428cf2d0(ImageSpaceEffect *, int, ImageSpaceTexture *, int);
extern void FUN_1428cd920(ImageSpaceTexture *, int);
extern void FUN_1428cdac0(ImageSpaceTexture *, int);
extern void FUN_1427d61f0(const char *, bool, NiPointer<NiTexture> &, bool,
                          bool, bool);
extern void FUN_1428cd980(ImageSpaceTexture *, NiTexture *);
extern void FUN_1428cf010(ImageSpaceEffect *, int, int, int, int, int, int, int,
                          int, int);
extern void FUN_1428ce830(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);

// src: PC_PDB_2019 0x142833b20
void ImageSpaceEffectVatsTarget::Setup(ImageSpaceManager *apManager,
                                       ImageSpaceEffectParam *) {
  DAT_1467230d4 = false;
  SetEffectCount(1);
  FUN_142805d00(&pTextures, 5);
  FUN_1428cf2d0(this, 2, new ImageSpaceTexture, 0);
  ImageSpaceTexture *ptex = pTextures.data[2];
  FUN_1428cd920(ptex, 15);
  FUN_1428cdac0(ptex, 0);
  FUN_1428cf2d0(this, 3, new ImageSpaceTexture, 0);
  ptex = pTextures.data[3];
  NiPointer<NiTexture> texture;
  FUN_1427d61f0("Textures\\VatsFX\\VatsFX.dds", true, texture, false, false,
                false);
  spEffectsTexture = texture;
  FUN_1428cd980(ptex, spEffectsTexture.ptr);
  FUN_1428cdac0(ptex, 3);
  FUN_1428cf2d0(this, 4, new ImageSpaceTexture, 0);
  ptex = pTextures.data[4];
  FUN_1427d61f0("Textures\\AnimObjects\\Pipboy\\PipboyVScan.dds", true, texture,
                false, false, false);
  spVScanTexture = texture;
  FUN_1428cd980(ptex, spVScanTexture.ptr);
  FUN_1428cdac0(ptex, 0);

  ImageSpaceShaderParam *param = new ImageSpaceShaderParam;
  ImageSpaceShader *shader =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[162]);
  shader->bIsActive = true;
  FUN_1401e0c80(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(0, param);
  FUN_1428cf010(this, 0, 1, 2, 3, 4, 0, 0, 0, 0);
  FUN_1428ce830(this, 0, shader, param, 0);
}
}   // namespace f4m_142833b20
