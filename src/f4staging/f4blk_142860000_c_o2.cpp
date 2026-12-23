// src/f4staging/f4blk_142860000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPointer_NiTexture.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x14286c140
namespace f4m_14286c140 {
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  NiTimeController *m_spControllers;
  NiExtraDataContainer *pExtra;
};

class NiBound {
public:
  NiPoint3 m_kCenter;
  float m_fRadius;
};

class NiAVObject : public NiObjectNET {
public:
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  NiBound m_kWorldBound;
  NiTransform m_kPreviousWorld;
  NiCollisionObject *m_spCollisionObject;
  unsigned __int64 m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel,
      ucPreviousMeshLODLevel;
};

class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
};

class NiCamera : public NiAVObject {
public:
  float m_aafWorldToCam[4][4];
  NiFrustum m_kViewFrustum;
};

template <class T> class NiTMallocInterface;
template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  T &operator[](unsigned index) { return m_pBase[index]; }
};
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T>> {};
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};
class NiColorA {
public:
  float r, g, b, a;
};

class ImageSpaceEffectParam {
public:
  virtual ~ImageSpaceEffectParam();
};
class ImageSpaceTexture;
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  unsigned iFiltermode;
  bool bClear;
  NiColorA fClearColor;
  bool bStencil;
  unsigned eDepthStencilStencilMode, uiStencilTestRef;
  float fDOFBlurRadius;
  float *pfVertexConstantGroup;
  int iVSize;
  float *pfPixelConstantGroup;
  int iPSize;
  NiTObjectArray<NiPointer<NiTexture>> pInputTextures;
  NiTPrimitiveArray<unsigned> pInputFilterModes;
  unsigned uiDispatchX, uiDispatchY, uiSlice;
};

class ImageSpaceEffect {
public:
  class EffectInput;
  virtual bool UpdateParams(ImageSpaceEffectParam *);
  bool bIsActive, bParamsChanged;
  NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
  NiTPrimitiveArray<ImageSpaceEffectParam *> pEffectParamList;
  NiTPrimitiveArray<ImageSpaceTexture *> pTextures, pVSTextures;
  NiTPrimitiveArray<EffectInput *> pEffectInputs;
  NiTPrimitiveArray<int *> pEffectOutput;
  bool bIsComputeShader;
  unsigned iNbOutput;
  bool bUseDynamicResolution;

  ImageSpaceShaderParam *Shader(unsigned index) {
    return static_cast<ImageSpaceShaderParam *>(pEffectParamList[index]);
  }
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
  struct ISSAORawAOCS_CB {
    float ProgInfos[4], SSAOInfos[4], ScreenInfos[4], DynamicResolutionInfo[4];
  } RawAOData;
  struct ISSAOCameraZAndMipsCS_CB {
    float ClipInfos[4];
  } CameraZAndMipsData;
  struct ISAOBlurCS_CB {
    float ScreenInfos[4];
  } BlurData;
  int m_CurrentFrame;
  bool EditorMode;
  float previousDynamicWidthRatio, previousDynamicHeightRatio;
  bool DepthBufferRendering, AOEnabled;
  virtual bool UpdateParams(ImageSpaceEffectParam *);
};

extern NiCamera *DAT_146721ae0;
extern unsigned int DAT_14384fd50, DAT_14384fd54;
extern float DAT_143850cb8, DAT_143850cbc;
namespace BSShaderRenderTargets {
unsigned int GetSAOZMipCount();
}
extern const unsigned int DAT_1430987a8[];
namespace BSRandom {
float Float(float aMin, float aMax);
}
extern bool DAT_1438c9930;
extern float DAT_146732934, DAT_14673293c, DAT_146732938;

// src: PC_PDB_2019 0x14286c140
bool ImageSpaceEffectScalableAmbientObscuranceCS::UpdateParams(
    ImageSpaceEffectParam *) {
  const NiFrustum &frustum = DAT_146721ae0->m_kViewFrustum;
  float projX = 2.0f / (frustum.m_fRight - frustum.m_fLeft);
  float projY = 2.0f / (frustum.m_fTop - frustum.m_fBottom);
  float scaleX = DAT_143850cb8;
  float scaleY = DAT_143850cbc;
  float viewWidth = DAT_14384fd50 * scaleX;
  float viewHeight = DAT_14384fd54 * scaleY;
  unsigned int width = static_cast<unsigned int>(viewWidth);
  unsigned int height = static_cast<unsigned int>(viewHeight);
  // Halving an unsigned dimension puts it within the signed viewport range.
  const size_t halfHeight = static_cast<int>(height >> 1);
  const size_t halfWidth = static_cast<int>(width >> 1);
  const unsigned int eighthWidth = width >> 3;
  const unsigned int eighthHeight = height >> 3;

  const float nearClip = frustum.m_fNear;
  const float farClip = frustum.m_fFar;
  ImageSpaceShaderParam *first = Shader(0);
  CameraZAndMipsData.ClipInfos[0] = nearClip * farClip;
  CameraZAndMipsData.ClipInfos[1] = nearClip - farClip;
  CameraZAndMipsData.ClipInfos[2] = farClip;
  CameraZAndMipsData.ClipInfos[3] = 0.0f;
  first->uiDispatchX = static_cast<unsigned>(halfWidth + 7) / 8;
  first->uiDispatchY = static_cast<unsigned>(halfHeight + 7) / 8;

  const unsigned int end =
      DAT_1430987a8[BSShaderRenderTargets::GetSAOZMipCount() - 1] + 1;
  for (unsigned int i = 1; i < end; ++i) {
    unsigned int shift = (i - 1) * 2;
    ImageSpaceShaderParam *pass = Shader(i);
    pass->uiDispatchX = ((eighthWidth >> shift) + 7) / 8;
    pass->uiDispatchY = ((eighthHeight >> shift) + 7) / 8;
  }

  const float rotation = BSRandom::Float(0.0f, 3.14159265f);
  if (DAT_1438c9930) {
    width = static_cast<unsigned>(halfWidth);
    height = static_cast<unsigned>(halfHeight);
    viewWidth *= 0.5f;
    viewHeight *= 0.5f;
  }

  ImageSpaceShaderParam *obscurance = Shader(m_CurrentFrame ? 6 : 5);
  RawAOData.ProgInfos[0] = -2.0f / (width * projX);
  RawAOData.ProgInfos[1] = -2.0f / (height * projY);
  RawAOData.ProgInfos[2] = 1.0f / projX;
  RawAOData.ProgInfos[3] = 1.0f / projY;
  RawAOData.SSAOInfos[0] = rotation;
  RawAOData.SSAOInfos[1] = DAT_146732934;
  RawAOData.SSAOInfos[2] = DAT_14673293c;
  RawAOData.SSAOInfos[3] = DAT_146732938;
  RawAOData.ScreenInfos[0] = viewWidth;
  RawAOData.ScreenInfos[1] = viewHeight;
  RawAOData.ScreenInfos[2] = 1.0f / viewWidth;
  RawAOData.ScreenInfos[3] = 1.0f / viewHeight;
  RawAOData.DynamicResolutionInfo[0] = scaleX;
  RawAOData.DynamicResolutionInfo[1] = scaleY;
  RawAOData.DynamicResolutionInfo[2] = previousDynamicWidthRatio / scaleX;
  RawAOData.DynamicResolutionInfo[3] = previousDynamicHeightRatio / scaleY;
  obscurance->uiDispatchX = (width + 15) / 16;
  obscurance->uiDispatchY = (height + 15) / 16;

  ImageSpaceShaderParam *horizontal = Shader(m_CurrentFrame ? 8 : 7);
  BlurData.ScreenInfos[0] = static_cast<float>(width);
  BlurData.ScreenInfos[1] = static_cast<float>(height);
  BlurData.ScreenInfos[2] = 1.0f / width;
  BlurData.ScreenInfos[3] = 1.0f / height;
  horizontal->uiDispatchX = width / 960 + (width % 960 != 0);
  horizontal->uiDispatchY = height;
  ImageSpaceShaderParam *vertical = Shader(9);
  vertical->uiDispatchX = width;
  vertical->uiDispatchY = height / 540 + (height % 540 != 0);
  return true;
}
}   // namespace f4m_14286c140

// @f4 0x14286c540
namespace f4m_14286c540 {
struct Object_14286c540 {
    char pad00[8];
    bool visible;     // 08
    char pad09[0x117];
    bool forced;      // 120
    bool toggled;     // 121
};

// Flips the toggle and updates visibility (visible when forced or toggled).
void FUN_14286c540(Object_14286c540* object)
{
    bool toggled = !object->toggled;
    object->toggled = toggled;
    if (object->forced || toggled) {
        object->visible = true;
    } else {
        object->visible = toggled;
    }
}
}   // namespace f4m_14286c540

// @f4 0x14286c570
namespace f4m_14286c570 {
class BSGraphicsRenderer;
extern BSGraphicsRenderer DAT_1461e0900;  // the renderer

void FUN_141d11a40(BSGraphicsRenderer* renderer, const void* data, uint32_t size);  // uploads shader constants

// src: RTTI (.?AVImageSpaceEffectScalableAmbientObscuranceCS@@); fields from this function
class ImageSpaceEffectScalableAmbientObscuranceCS {
public:
    virtual ~ImageSpaceEffectScalableAmbientObscuranceCS();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    float projection[16];   // B0
    float parameters[4];    // F0
    float viewParams[4];    // 100
};

// src: RTTI (slot 7 of ImageSpaceEffectScalableAmbientObscuranceCS's vtable) and a reasoned name. Hands the constants
// the given compute pass reads to the renderer: the parameters (passes 0-4), the projection (5-6) or the view
// parameters (7-9).
void SetupPassConstants(ImageSpaceEffectScalableAmbientObscuranceCS* effect, uint32_t pass)
{
    switch (pass) {
    case 5:
    case 6:
        FUN_141d11a40(&DAT_1461e0900, effect->projection, 0x40);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        FUN_141d11a40(&DAT_1461e0900, effect->parameters, 0x10);
        break;
    case 7:
    case 8:
    case 9:
        FUN_141d11a40(&DAT_1461e0900, effect->viewParams, 0x10);
        break;
    }
}
}   // namespace f4m_14286c570

// @f4 0x14286c920
namespace f4m_14286c920 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int* state);
void* FUN_141b0efd0(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool active;
    char effectState[0x9f];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
    char setupState[0xbc];
    bool initialized;
};

ShaderPass* FUN_14282c200(void* storage);
void FUN_1401e0c80(ShaderPass*, unsigned textures, unsigned targets);
void FUN_1428ce830(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    return storage ? FUN_14282c200(storage) : 0;
}

extern ImageManager* DAT_1467220e8;
void FUN_1428cf010(ImageEffect*, unsigned pass, unsigned inputs, unsigned input0, unsigned input1,
                   unsigned input2, unsigned input3, unsigned input4, unsigned mode, unsigned flags);
void FUN_1428cedd0(ImageEffect*, unsigned pass, unsigned target, unsigned flags);

extern float DAT_14673293c;

void FUN_14286c920(ImageEffect* effect)
{
    if (effect->initialized) return;
    ShaderPass* pass = NewShaderPass();
    ImageShader* shader = static_cast<ImageShader*>(DAT_1467220e8->effects[186]);
    shader->active = true;
    effect->passes.SetAt(5, pass);
    FUN_1428cf010(effect, 5, 5, 3, 15, 4, 2, 0, 1, 1);
    FUN_1428ce830(effect, 5, *shader, pass, 14);

    pass = NewShaderPass();
    shader->active = true;
    effect->passes.SetAt(6, pass);
    FUN_1428cf010(effect, 6, 5, 3, 14, 4, 2, 0, 1, 1);
    FUN_1428ce830(effect, 6, *shader, pass, 15);

    pass = NewShaderPass();
    ImageEffectBase* const& entry = DAT_1467220e8->effects[187];
    shader = static_cast<ImageShader*>(entry);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(7, pass);
    FUN_1428cedd0(effect, 7, 14, 0);
    FUN_1428ce830(effect, 7, *shader, pass, 16);

    pass = NewShaderPass();
    ImageEffectBase* const& entry2 = DAT_1467220e8->effects[187];
    shader = static_cast<ImageShader*>(entry2);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(8, pass);
    FUN_1428cedd0(effect, 8, 15, 0);
    FUN_1428ce830(effect, 8, *shader, pass, 16);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(DAT_1467220e8->effects[188]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(9, pass);
    FUN_1428cedd0(effect, 9, 16, 0);
    FUN_1428ce830(effect, 9, *shader, pass, 17);
    DAT_14673293c = 5.0f;
    effect->initialized = true;
}
}   // namespace f4m_14286c920

// @f4 0x14286ceb0
namespace f4m_14286ceb0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int* state);
void* FUN_141b0efd0(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool active;
    char effectState[0x9f];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* FUN_14282c200(void* storage);
void FUN_1401e0c80(ShaderPass*, unsigned textures, unsigned targets);
void FUN_1428ce830(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    return storage ? FUN_14282c200(storage) : 0;
}

extern ImageManager* DAT_1467220e8;
void FUN_1428cf010(ImageEffect*, unsigned pass, unsigned inputs, unsigned input0, unsigned input1,
                   unsigned input2, unsigned input3, unsigned input4, unsigned mode, unsigned flags);
void FUN_1428cedd0(ImageEffect*, unsigned pass, unsigned target, unsigned flags);

void FUN_14286ceb0(ImageEffect* effect)
{
    ShaderPass* pass = effect->passes.entries[5];
    ImageShader* shader = static_cast<ImageShader*>(DAT_1467220e8->effects[178]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(5, pass);
    FUN_1428cf010(effect, 5, 5, 3, 15, 4, 2, 0, 1, 1);
    FUN_1428ce830(effect, 5, *shader, pass, 14);

    pass = effect->passes.entries[6];
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(6, pass);
    FUN_1428cf010(effect, 6, 5, 3, 14, 4, 2, 0, 1, 1);
    FUN_1428ce830(effect, 6, *shader, pass, 15);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(DAT_1467220e8->effects[187]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(7, pass);
    FUN_1428cedd0(effect, 7, 14, 0);
    FUN_1428ce830(effect, 7, *shader, pass, 16);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(DAT_1467220e8->effects[187]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(8, pass);
    FUN_1428cedd0(effect, 8, 15, 0);
    FUN_1428ce830(effect, 8, *shader, pass, 16);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(DAT_1467220e8->effects[188]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(9, pass);
    FUN_1428cedd0(effect, 9, 16, 0);
    FUN_1428ce830(effect, 9, *shader, pass, 17);
}
}   // namespace f4m_14286ceb0
