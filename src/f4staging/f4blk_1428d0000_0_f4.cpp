// src/f4staging/f4blk_1428d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1428d0420
namespace f4m_1428d0420 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Gamebryo's NiTArray (vtable, base, max, size, used count, grow-by).  src: PC_PDB_2019 (class name)
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize) {
            m_usSize = static_cast<unsigned short>(uiIndex + 1);
            if (element != T(0)) {
                m_usESize++;
            }
        } else {
            if (element != T(0)) {
                if (m_pBase[uiIndex] == T(0)) {
                    m_usESize++;
                }
            } else {
                if (m_pBase[uiIndex] != T(0)) {
                    m_usESize--;
                }
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

namespace BSGraphics {
    enum TextureFilterMode {
    };
}

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    ImageSpaceShaderParam();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void ResizeConstantGroup(int aiGroup, int aiCount);

    uint8_t unk00[0x90];
};

class ImageSpaceEffectParam;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();

    void SetEffectCount(unsigned int auiCount);
    void SetEffect(int aiIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int aiTarget);
    void SetEffectInputs(int aiIndex, int aiInputs, BSGraphics::TextureFilterMode aeFilter);
    void SetEffectInputs(int aiIndex, int aiInput0, int aiInput1, BSGraphics::TextureFilterMode aeFilter0,
                         BSGraphics::TextureFilterMode aeFilter1);

    uint8_t unk08[0x28 - 0x08];
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    NiTPrimitiveArray<void*> kTextures;
    uint8_t unk58[0xb0 - 0x58];
    uint8_t kRefractionData[8];
};

// Member of the effect's refraction block (bound in the shared symbol map)
void FUN_1428cd920(void* object, int aiValue);

// NiTArray<ImageSpaceTexture*>::SetSize (bound in the shared symbol map)
void FUN_142805d00(void* textures, unsigned int auiSize);

// src: PC_PDB_2019 (class name). Its ImageSpaceEffect base sits at +0x118, after the shader base.
class ImageSpaceShader {
public:
    ImageSpaceEffect* AsEffect() { return reinterpret_cast<ImageSpaceEffect*>(reinterpret_cast<char*>(this) + 0x118); }

    uint8_t unk000[0x120];
    bool bEnabled;
    uint8_t unk121[0x1c0 - 0x121];
    bool bUpdated;
    uint8_t unk1C1[0x1f0 - 0x1c1];
    int iConstantGroups;
    uint8_t unk1F4[0x208 - 0x1f4];
    int iConstantCount;

    static ImageSpaceShader* FromEffect(ImageSpaceEffect* apEffect)
    {
        return apEffect ? reinterpret_cast<ImageSpaceShader*>(reinterpret_cast<char*>(apEffect) - 0x118) : nullptr;
    }
};

// src: PC_PDB_2019 (class name)
class ImageSpaceManager {
public:
    ImageSpaceEffect* GetEffect(int aiIndex) const { return pEffectList.GetAt(aiIndex); }

    uint8_t unk00[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

extern int DAT_1438cacd8;   // index of the first optional image-space shader

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectRefraction : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

extern bool DAT_146733409;

// src: PC_PDB_2019 0x1428d0420
void ImageSpaceEffectRefraction::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam)
{
    SetEffectCount(1);
    FUN_142805d00(&kTextures, 3);
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam();
    ImageSpaceShader* shader = ImageSpaceShader::FromEffect(apManager->GetEffect(80));
    param->ResizeConstantGroup(shader->iConstantGroups - 1, shader->iConstantCount);
    kEffectParams.SetAt(0, param);
    SetEffectInputs(0, 1, 2, static_cast<BSGraphics::TextureFilterMode>(1), static_cast<BSGraphics::TextureFilterMode>(0));
    SetEffect(0, shader->AsEffect(), reinterpret_cast<ImageSpaceEffectParam*>(param), 0);
    FUN_1428cd920(kRefractionData, 14);
    DAT_146733409 = false;
}
}   // namespace f4m_1428d0420

// @f4 0x1428d0750
namespace f4m_1428d0750 {
template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
    {
    }
};

class ImageSpaceTexture
{
public:
    ImageSpaceTexture()
        : bAcquiredTarget(false), pTexture(0), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1),
          eFilterMode(0), eClampMode(0), bIsRenderTarget(false)
    {
    }

    bool bAcquiredTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int eFilterMode;
    int eClampMode;
    bool bIsRenderTarget;
};

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    char cUnk08[0x38];
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;   // +0x40
    char cUnk58[0x58];
};

// src: RTTI (base class)
class ImageSpaceEffectOption : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectOption();

    NiTPrimitiveArray<bool> kFlags;      // +0xb0
};

class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption
{
public:
    ImageSpaceEffectDepthOfField();
    virtual ~ImageSpaceEffectDepthOfField();
    void DoStandard();

    ImageSpaceTexture MaskBuffer;           // +0xc8
    ImageSpaceTexture pBufferA[3];          // +0xf0
    bool UseFog;                            // +0x168
};

// src: PC_PDB_2019 0x1428d0750
ImageSpaceEffectDepthOfField::ImageSpaceEffectDepthOfField() : UseFog(false)
{
    kTextures.SetSize(6);
    kFlags.SetSize(5);
    DoStandard();
}
}   // namespace f4m_1428d0750

// @f4 0x1428d0a40
namespace f4m_1428d0a40 {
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

class ImageSpaceEffectOption : public ImageSpaceEffect {};
class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption {
public:
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
};
extern float DAT_1438c9640[];
extern void FUN_14282c4d0(ImageSpaceShaderParam *);
extern void FUN_14282c4a0(ImageSpaceShaderParam *, int, float *, int);
extern void FUN_1428ce830(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);
extern void FUN_1428cedd0(ImageSpaceEffect *, int, int, int);
extern void FUN_1428cee80(ImageSpaceEffect *, int, int, int, int, int);
extern void FUN_1428cef40(ImageSpaceEffect *, int, int, int, int, int, int,
                          int);
// src: PC_PDB_2019 0x1428d0a40
void ImageSpaceEffectDepthOfField::Setup(ImageSpaceManager *apManager,
                                         ImageSpaceEffectParam *__formal) {
  SetEffectCount(5);
  ImageSpaceShaderParam *param = new ImageSpaceShaderParam;
  FUN_14282c4d0(param);
  ImageSpaceShader *shader =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[102]);
  FUN_1401e0c80(param, shader->vertexConstants - 1, shader->pixelConstants);
  FUN_14282c4a0(param, 2, DAT_1438c9640, 64);
  FUN_1428ce830(this, 0, shader, param, 2);
  pEffectParamList.SetAt(0, param);
  FUN_1428cedd0(this, 0, 1, 1);
  pEffectParamList.SetAt(1, 0);
  FUN_1428cee80(this, 1, 2, 3, 0, 0);
  FUN_1428ce830(this, 1, apManager->pEffectList.data[25], 0, 2);
  param = new ImageSpaceShaderParam;
  shader = static_cast<ImageSpaceShader *>(apManager->pEffectList.data[86]);
  FUN_1401e0c80(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(2, param);
  FUN_1428cef40(this, 2, 1, 2, 4, 0, 1, 0);
  FUN_1428ce830(this, 2, shader, param, 0);
  param = new ImageSpaceShaderParam;
  shader = static_cast<ImageSpaceShader *>(apManager->pEffectList.data[87]);
  FUN_1401e0c80(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(4, param);
  FUN_1428cef40(this, 4, 1, 2, 4, 3, 1, 0);
  FUN_1428ce830(this, 4, shader, param, 0);
}
}   // namespace f4m_1428d0a40
