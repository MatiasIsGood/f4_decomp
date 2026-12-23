// src/f4staging/f4blk_142810000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>

// @f4 0x1428185f0
namespace f4m_1428185f0 {
struct ShaderNameArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Reserve(unsigned wanted) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    SetAllocSize(functor, capacity, wanted, sizeof(const char *));
  }
  void Append(const char *name) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(name));
    if (index != ~0u)
      new (static_cast<const char **>(data) + index) const char *(name);
  }
};
class BSReloadShaderI {
public:
  virtual void Reload() = 0;
};
class BSShader : public NiRefObject, public BSReloadShaderI {
  int iShaderType;
  char techniqueMaps[240];
  const char *pFXPFilename;
};
struct EffectArray {
  void *vtable;
  void *data;
  unsigned short size, freeEntry, effectiveSize, growBy;
};
class ImageSpaceEffect {
public:
  virtual ~ImageSpaceEffect();
  bool bIsActive, bParamsChanged;
  EffectArray pEffectList, pEffectParamList, pTextures, pVSTextures,
      pEffectInputs, pEffectOutput;
  bool bIsComputeShader;
  int iNbOutput;
  bool bUseDynamicResolution;
};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
  BSImagespaceShader(const char *);
  void Reload();
  const char *pTechniqueName;
  const char *pFXFilename;
  unsigned uiVersion;
  unsigned char ucMinTempRegisters;
  ShaderNameArray VertexConstantNamesA, PixelConstantNamesA, TextureNamesA,
      VSTextureNamesA;
};
class ImageSpaceTexture {
public:
  bool bForceAniso;
  void *pTexture;
  int iRenderTarget, iDepthBuffer, iStencilBuffer;
  int iFilterMode, iClampMode;
  bool AcquiredTarget;
  ImageSpaceTexture() : bForceAniso(false), pTexture(0), iRenderTarget(-1),
      iDepthBuffer(-1), iStencilBuffer(-1), iFilterMode(0), iClampMode(0), AcquiredTarget(false) {}
};
class ImageSpaceShaderParam {
  char paramState[144];
public:
  ImageSpaceShaderParam();
  void ResizeConstantGroup(int, int);
};
class BSImagespaceShaderLensFlare : public BSImagespaceShader {
public:
  ImageSpaceShaderParam Param;
  ImageSpaceTexture RenderTarget, LensFlareSampler, DepthSampler;
  float fAngle, fLensFlareAlignment;
  BSImagespaceShaderLensFlare();
};
extern void FUN_142805d00(EffectArray *, unsigned);
extern void FUN_1428cd920(ImageSpaceTexture *, int);
extern void FUN_1428cdab0(ImageSpaceTexture *, int);
extern void FUN_1428cdac0(ImageSpaceTexture *, int);
extern void FUN_1428c8fb0(BSImagespaceShader *);
// src: PC_PDB_2019 0x1428185f0
BSImagespaceShaderLensFlare::BSImagespaceShaderLensFlare()
    : BSImagespaceShader("LensFlare"), fAngle(0), fLensFlareAlignment(0) {
  pTechniqueName = "BSLensFlare";
  pFXFilename = "LensFlare";
  Param.ResizeConstantGroup(2, 3);
  FUN_142805d00(&pTextures, 3);
  unsigned wanted = VertexConstantNamesA.size + 2;
  VertexConstantNamesA.Reserve(VertexConstantNamesA.capacity > wanted ? VertexConstantNamesA.capacity : wanted);
  VertexConstantNamesA.Append("UV");
  VertexConstantNamesA.Append("ScreenSpaceLightPos_PositionScale");
  wanted = PixelConstantNamesA.size + 3;
  PixelConstantNamesA.Reserve(PixelConstantNamesA.capacity > wanted ? PixelConstantNamesA.capacity : wanted);
  PixelConstantNamesA.Append("Color");
  PixelConstantNamesA.Append("LightIndex");
  PixelConstantNamesA.Append("VisScale");
  TextureNamesA.Append("LensFlareSampler");
  TextureNamesA.Append("VisSampler");
  FUN_1428cd920(&RenderTarget, 1);
  FUN_1428cdab0(&LensFlareSampler, 2);
  FUN_1428cdac0(&LensFlareSampler, 0);
  FUN_1428cd920(&DepthSampler, 65);
  uiVersion = 1;
  FUN_1428c8fb0(this);
}
}   // namespace f4m_1428185f0

// @f4 0x1428189b0
namespace f4m_1428189b0 {
class BSTriShape;
namespace BSGraphics {
enum TextureFilterMode { TEXTURE_FILTER_MODE_NEAREST };
}
class ImageSpaceManager;
class ImageSpaceEffectParam;
class ImageSpaceTexture {
    char textureState[0x28];
};

class ImageSpaceEffect {
public:
    struct EffectDesc;
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    void SetTexture(int aiIndex, ImageSpaceTexture* apTex, BSGraphics::TextureFilterMode aiFilterMode);
    char effectState[0xa8];
};

class BSShader {
public:
    virtual ~BSShader();
    char shaderState[0x110];
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    char imagespaceState[0x78];
};

class ImageSpaceShaderParam {
    char paramState[0x90];
};

class NiCamera;

class BSLight {
public:
    virtual ~BSLight();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    T* pObject;
    ~NiPointer()
    {
        T* pOld = pObject;
        if (pOld) {
            unsigned uiCount = _InterlockedDecrement(&pOld->refCount);
            if (uiCount == 0)
                pOld->DeleteThis();
        }
    }
    operator T*() const { return pObject; }
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};
template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline BSTArrayIterator<T> begin() const
    {
        T* first = static_cast<T*>(this->data);
        if (!size)
            first = 0;
        return BSTArrayIterator<T>(first);
    }
    __forceinline BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(this->data) + size); }
    void DestructItems(unsigned aiStartIndex, unsigned aiCount)
    {
        T* next = static_cast<T*>(this->data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++next)
            next->~T();
    }
    void Clear()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
struct NiTPrimitiveArray {
    void* vtable;
    T* data;
    unsigned short capacity, end, count, growBy;
};

class ImageSpaceManager {
public:
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    BSTriShape* spScreenTriShape;
};

namespace BSGraphics {
class RenderTargetManager {
public:
    void AcquireRenderTarget(int aRenderTarget);
    void ReleaseRenderTarget(int aRenderTarget);
};
}

extern bool DAT_1438c7b28;
extern unsigned DAT_146722bd8;
extern unsigned DAT_146722be8;
extern BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> DAT_146722bf0;
extern ImageSpaceManager* DAT_1467220e8;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern void FUN_142819f40();

class BSImagespaceShaderLensFlare : public BSImagespaceShader {
public:
    ImageSpaceShaderParam Param;
    ImageSpaceTexture RenderTarget;
    ImageSpaceTexture LensFlareSampler;
    ImageSpaceTexture DepthSampler;
    float fAngle;
    float fLensFlareAlignment;

    static void SetupVisLightData(const NiCamera& arCamera);
    static void RenderLensFlare(const NiCamera& arCamera);

private:
    static void RestoreRenderState();
    static void RenderLensFlareSprite(const NiCamera& arCamera, BSImagespaceShaderLensFlare* pshader, const BSLight* apLight);
};

// src: PC_PDB_2019 0x1428189b0
void BSImagespaceShaderLensFlare::RenderLensFlare(const NiCamera& arCamera)
{
    if (!DAT_1438c7b28)
        return;
    SetupVisLightData(arCamera);
    if (DAT_146722bd8) {
        DAT_14384fd30.AcquireRenderTarget(65);
        ImageSpaceManager* pManager = DAT_1467220e8;
        static_cast<BSImagespaceShader*>(pManager->pEffectList.data[203])->Render(pManager->spScreenTriShape, 0);
        BSImagespaceShaderLensFlare* pshader = static_cast<BSImagespaceShaderLensFlare*>(DAT_1467220e8->pEffectList.data[199]);
        FUN_142819f40();
        pshader->SetTexture(0, &pshader->RenderTarget, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        pshader->SetTexture(2, &pshader->DepthSampler, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        RenderLensFlareSprite(arCamera, pshader, 0);
        for (const NiPointer<BSLight>& light : DAT_146722bf0)
            RenderLensFlareSprite(arCamera, pshader, light);
        RestoreRenderState();
        DAT_14384fd30.ReleaseRenderTarget(65);
        if (++DAT_146722be8 > 3)
            DAT_146722be8 = 0;
    }
    DAT_146722bf0.Clear();
}
}   // namespace f4m_1428189b0
