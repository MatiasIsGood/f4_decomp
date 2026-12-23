// src/f4staging/f4blk_142860000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14286b020
namespace f4m_14286b020 {
template<class T> class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class ImageSpaceTexture;
class ImageSpaceEffectParam;
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures, pVSTextures;
    class EffectInput;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned int iNbOutput;
    bool bUseDynamicResolution;
    ImageSpaceEffect();
};
extern bool DAT_1438c9b28;
class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    struct ISSAORawAOCS_CB {
        float ProgInfos[4], SSAOInfos[4], ScreenInfos[4], DynamicResolutionInfo[4];
    } RawAOData;
    struct ISSAOCameraZAndMipsCS_CB { float ClipInfos[4]; } CameraZAndMipsData;
    struct ISAOBlurCS_CB { float ScreenInfos[4]; } BlurData;
    int m_CurrentFrame;
    bool EditorMode;
    float previousDynamicWidthRatio, previousDynamicHeightRatio;
    bool DepthBufferRendering, AOEnabled;
    ImageSpaceEffectScalableAmbientObscuranceCS();
    virtual ~ImageSpaceEffectScalableAmbientObscuranceCS();
};
// src: PC_PDB_2019 0x14286b020
ImageSpaceEffectScalableAmbientObscuranceCS::ImageSpaceEffectScalableAmbientObscuranceCS()
    : DepthBufferRendering(true)
{
    previousDynamicWidthRatio = 0;
    previousDynamicHeightRatio = 0;
    memset(&CameraZAndMipsData, 0, sizeof(CameraZAndMipsData));
    memset(RawAOData.ProgInfos, 0, sizeof(RawAOData.ProgInfos));
    memset(RawAOData.SSAOInfos, 0, sizeof(RawAOData.SSAOInfos));
    memset(RawAOData.ScreenInfos, 0, sizeof(RawAOData.ScreenInfos));
    memset(RawAOData.DynamicResolutionInfo, 0, sizeof(RawAOData.DynamicResolutionInfo));
    memset(&BlurData, 0, sizeof(BlurData));
    bIsActive = true;
    EditorMode = false;
    m_CurrentFrame = 0;
    AOEnabled = DAT_1438c9b28;
    bIsActive = DAT_1438c9b28 || DepthBufferRendering;
}
}   // namespace f4m_14286b020

// @f4 0x14286b0f0
namespace f4m_14286b0f0 {
struct ImageSpaceEffectParam {
    virtual ~ImageSpaceEffectParam();
};

template <class T>
struct EffectPassArray {
    void* vtable;
    T** data;
    unsigned short capacity, extent, occupied, growBy;


    void setAt(unsigned index, T* value) {
        if (index >= extent) {
            extent = static_cast<unsigned short>(index + 1);
            if (value) ++occupied;
        } else if (data[index]) {
            if (!value) --occupied;
        } else if (value) {
            ++occupied;
        }
        data[index] = value;
    }

};

struct ImageSpaceEffect;
struct ImageSpaceEffectScalableAmbientObscuranceCS;
extern void FUN_1428ce190(ImageSpaceEffectScalableAmbientObscuranceCS*);

struct ImageSpaceEffectScalableAmbientObscuranceCS {
    virtual ~ImageSpaceEffectScalableAmbientObscuranceCS();
    bool isActive;
    bool paramsChanged;
    EffectPassArray<ImageSpaceEffect> effectList;
    EffectPassArray<ImageSpaceEffectParam> effectParamList;
};


// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectScalableAmbientObscuranceCS::~ImageSpaceEffectScalableAmbientObscuranceCS() {
    if (effectParamList.data[0]) {
        delete effectParamList.data[0];
        effectParamList.setAt(0, 0);
    }
    for (unsigned i = 1; i < 5; ++i) {
        if (effectParamList.data[i]) {
            delete effectParamList.data[i];
            effectParamList.setAt(i, 0);
        }
    }
    if (effectParamList.data[5]) {
        delete effectParamList.data[5];
        effectParamList.setAt(5, 0);
    }
    if (effectParamList.data[6]) {
        delete effectParamList.data[6];
        effectParamList.setAt(6, 0);
    }
    if (effectParamList.data[7]) {
        delete effectParamList.data[7];
        effectParamList.setAt(7, 0);
    }
    if (effectParamList.data[8]) {
        delete effectParamList.data[8];
        effectParamList.setAt(8, 0);
    }
    if (effectParamList.data[9]) {
        delete effectParamList.data[9];
        effectParamList.setAt(9, 0);
    }
    FUN_1428ce190(this);
}
}   // namespace f4m_14286b0f0

// @f4 0x14286b320
namespace f4m_14286b320 {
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
    bool enabled;
    char textureState[0xcf];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
class ImageSpaceEffectParam;
class ImageSpaceManager {
public:
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned index, ShaderPass* pass) {
        if (index >= size) {
            size = static_cast<unsigned short>(index + 1);
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTarget;
struct RenderTargets {
    const void* dispatch;
    RenderTarget** entries;
    unsigned short capacity, size, occupied, growBy;
};
class ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);
    char effectState[0x28];
    PassArray passes;
    RenderTargets targets;
};
class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);
};

ShaderPass* FUN_14282c200(void* storage);

void FUN_1428ce7e0(ImageSpaceEffect*, unsigned passCount);
void FUN_142805d00(RenderTargets*, unsigned count);
void FUN_1428ce830(ImageSpaceEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    return storage ? FUN_14282c200(storage) : 0;
}

struct RenderTarget {
    bool active;
    void* texture;
    int colorTarget, depthTarget, cubeTarget;
    unsigned filter, addressMode;
    bool external;
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    RenderTarget() : active(false), texture(0), colorTarget(-1), depthTarget(-1), cubeTarget(-1),
                     filter(0), addressMode(0), external(false) {}
};
void FUN_1428cf2d0(ImageSpaceEffect*, unsigned, RenderTarget*, unsigned);
void FUN_1428cd920(RenderTarget*, int);
void FUN_1428cd940(RenderTarget*, int);
void FUN_1428cdac0(RenderTarget*, unsigned);
void FUN_1428cdab0(RenderTarget*, unsigned);
void FUN_1428cedd0(ImageSpaceEffect*, unsigned, unsigned, unsigned);
void FUN_1428cf010(ImageSpaceEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_1428ceaf0(ImageSpaceEffect*, unsigned, ImageEffectBase&, ShaderPass*, unsigned, unsigned, unsigned);
void FUN_1428ce990(ImageSpaceEffect*, unsigned, ImageEffectBase&, ShaderPass*, unsigned, unsigned);

// src: PC_PDB_2019 0x14286b320
// Configures render targets, mip chain textures, and compute shader passes for
// scalable ambient obscurance.
void ImageSpaceEffectScalableAmbientObscuranceCS::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*) {
    FUN_1428ce7e0(this, 10);
    FUN_142805d00(&targets, 18);
    {
        FUN_1428cf2d0(this, 5, new RenderTarget, 0);
        RenderTarget* target = targets.entries[5];
        FUN_1428cd920(target, 40);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 0);
    }
    // Mip chain: texture slots 6..10 render into consecutive targets starting at 41.
    // Q14: the slot counter separate from the loop counter and the 64-bit target id
    // with a 32-bit increment are shaped for the bytes; the plain form
    // (one counter i, target 35 + i) compiles to a strength-reduced array pointer.
    unsigned slot = 6;
    unsigned __int64 targetId = 41;
    for (unsigned i = 6; i < 11; ++i, ++slot, targetId = static_cast<unsigned>(targetId + 1)) {
        FUN_1428cf2d0(this, slot, new RenderTarget, 0);
        RenderTarget* target = targets.entries[slot];
        FUN_1428cd920(target, static_cast<int>(targetId));
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 11, new RenderTarget, 0);
        RenderTarget* target = targets.entries[11];
        FUN_1428cd920(target, 52);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 14, new RenderTarget, 0);
        RenderTarget* target = targets.entries[14];
        FUN_1428cd920(target, 55);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 12, new RenderTarget, 0);
        RenderTarget* target = targets.entries[12];
        FUN_1428cd920(target, 53);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 15, new RenderTarget, 0);
        RenderTarget* target = targets.entries[15];
        FUN_1428cd920(target, 56);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 13, new RenderTarget, 0);
        RenderTarget* target = targets.entries[13];
        FUN_1428cd920(target, 54);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 16, new RenderTarget, 0);
        RenderTarget* target = targets.entries[16];
        FUN_1428cd920(target, 57);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 2, new RenderTarget, 0);
        RenderTarget* target = targets.entries[2];
        FUN_1428cd940(target, 1);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 3, new RenderTarget, 0);
        RenderTarget* target = targets.entries[3];
        FUN_1428cd920(target, 27);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 4, new RenderTarget, 0);
        RenderTarget* target = targets.entries[4];
        FUN_1428cd920(target, 32);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(this, 17, new RenderTarget, 0);
        RenderTarget* target = targets.entries[17];
        FUN_1428cd920(target, 39);
        FUN_1428cdac0(target, 0);
    }

    ShaderPass* pass = NewShaderPass();
    ImageShader* shader = static_cast<ImageShader*>(apManager->effects[184]);
    shader->enabled = true;
    passes.SetAt(0, pass);
    FUN_1428cedd0(this, 0, 2, 0);
    FUN_1428ceaf0(this, 0, *shader, pass, 6, 7, 8);
    // Each downsample pass reads the previous output and writes the next two textures.
    unsigned tex = 9;
    for (unsigned i = 1; i < 5; ++i) {
        pass = NewShaderPass();
        shader = static_cast<ImageShader*>(apManager->effects[185]);
        shader->enabled = true;
        passes.SetAt(i, pass);
        FUN_1428cedd0(this, i, tex - 1, 0);
        FUN_1428ce990(this, i, *shader, pass, tex, tex + 1);
        tex += 2;
    }
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[186]);
    shader->enabled = true;
    passes.SetAt(5, pass);
    FUN_1428cf010(this, 5, 5, 3, 15, 4, 2, 0, 1, 1);
    FUN_1428ce830(this, 5, *shader, pass, 14);
    pass = NewShaderPass();
    shader->enabled = true;
    passes.SetAt(6, pass);
    FUN_1428cf010(this, 6, 5, 3, 14, 4, 2, 0, 1, 1);
    FUN_1428ce830(this, 6, *shader, pass, 15);
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[187]);
    shader->enabled = true;
    passes.SetAt(7, pass);
    FUN_1428cedd0(this, 7, 14, 0);
    FUN_1428ce830(this, 7, *shader, pass, 16);
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[187]);
    shader->enabled = true;
    passes.SetAt(8, pass);
    FUN_1428cedd0(this, 8, 15, 0);
    FUN_1428ce830(this, 8, *shader, pass, 16);
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[188]);
    shader->enabled = true;
    passes.SetAt(9, pass);
    FUN_1428cedd0(this, 9, 16, 0);
    FUN_1428ce830(this, 9, *shader, pass, 17);
}
}   // namespace f4m_14286b320
