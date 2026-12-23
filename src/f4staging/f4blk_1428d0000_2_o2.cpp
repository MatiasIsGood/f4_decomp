// src/f4staging/f4blk_1428d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d24c0
namespace f4m_1428d24c0 {
struct Buffer { char shaderData[0x2c]; float kernelRadius; };
struct Texture;
struct ImageSpaceEffectParam;
struct Shader { char shaderState[0xa8]; bool enabled; };
template<class T>
struct EffectList {
    T** entries;
    uint16_t capacity, size, occupied, growBy;
    void SetAt(uint16_t index, T* item) {
        if (index >= size) {
            size = index + 1;
            if (item) ++occupied;
        } else if (item) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) --occupied;
        entries[index] = item;
    }
};
struct Stage {
    char effectState[0x18];
    EffectList<Shader> shaders;
};
struct PassMode { uint32_t flags; bool masked; };
struct ImageEffect {
    char effectState[0x18];
    EffectList<Stage> stages;
    void* passAllocator;
    EffectList<Buffer> passes;
    void* textureAllocator;
    EffectList<Texture> textures;
    char additionalTargets[0x60];
    PassMode* mode;
};
struct Camera { char frustum[0x170]; float nearPlane, farPlane; };
struct FocusOverride {
    char imageSpaceValues[0x40];
    float strength, distance, range, mode;
};
struct ImageManager {
    char state[0x18];
    Stage** effects;
    char imageData[0x50];
    FocusOverride* overrideParams;
    char postProcessSettings[0x94];
    float strength, distance, range, fade, radius, mode;
};
extern ImageManager* DAT_1467220e8;
extern Camera* DAT_146721ae0;
extern uint32_t DAT_146721ccc;
extern float DAT_1438cb800, DAT_143850cb8, DAT_143850cbc;
struct Color { float r, g, b, a; };
extern Color DAT_146732d40, DAT_146723070;
extern float DAT_146732d50[3];
extern bool DAT_146732e57;
extern float DAT_146732e50;
void FUN_14282c460(Buffer* buffer, uint32_t slot, float x, float y, float z, float w);
void FUN_14282c4d0(Buffer* buffer);
void FUN_1428cd9a0(Texture* texture, int32_t* width, int32_t* height);
void FUN_1428ce830(ImageEffect* effect, uint32_t slot, Stage* stage, Buffer* setup, uint32_t flags);

bool FUN_1428d24c0(ImageEffect* effect, const ImageSpaceEffectParam*) {
    const float nearPlane = DAT_146721ae0->nearPlane;
    const float farPlane = DAT_146721ae0->farPlane;
    const float depthRange = farPlane - nearPlane;
    const float depthProduct = farPlane * nearPlane;
    ImageManager* manager = DAT_1467220e8;
    float strength = manager->strength;
    float distance = manager->distance;
    float range = manager->range;
    uint32_t settings = static_cast<uint32_t>(manager->mode);
    uint32_t mode = settings & 3;
    float nearEnabled = mode > 1 ? 0.0f : 1.0f;
    float farEnabled = (mode == 0 || mode == 2) ? 1.0f : 0.0f;
    const float useMask = (settings & 4) > 0 ? 1.0f : 0.0f;
    Buffer* pass = effect->passes.entries[3];
    FUN_14282c460(pass, 0, distance - (distance - range), (range + distance) - distance, distance, DAT_1438cb800);
    FUN_14282c460(pass, 1, strength, nearEnabled, farEnabled, useMask);
    FUN_14282c460(pass, 2, -100000000.0f, nearPlane, depthRange, depthProduct);
    {
        Buffer* blur = effect->passes.entries[1];
        uint32_t kernel = settings >> 3;
        if (!kernel) kernel = 3;
        blur->kernelRadius = static_cast<float>(kernel);
        const uint32_t variant = (DAT_146732e57 ? 47 : 23) - 1 + kernel;
        FUN_1428ce830(effect, 1, DAT_1467220e8->effects[variant], blur, 3);
        Stage* composite = mode == 2 ? DAT_1467220e8->effects[94] : DAT_1467220e8->effects[86];
        effect->stages.SetAt(3, composite);
    }
    if (FocusOverride* params = DAT_1467220e8->overrideParams) {
        strength = params->strength;
        distance = params->distance;
        range = params->range;
        settings = static_cast<uint32_t>(params->mode);
    }
    mode = settings & 3;
    nearEnabled = mode > 1 ? 0.0f : 1.0f;
    farEnabled = (mode == 0 || mode == 2) ? 1.0f : 0.0f;
    pass = effect->passes.entries[4];
    FUN_14282c460(pass, 0, distance - (distance - range), (range + distance) - distance, distance, DAT_1438cb800);
    FUN_14282c460(pass, 1, strength, nearEnabled, farEnabled, useMask);
    FUN_14282c460(pass, 2, -100000000.0f, nearPlane, depthRange, depthProduct);
    const Color tint = {
        DAT_146723070.r * DAT_146732d40.r, DAT_146723070.g * DAT_146732d40.g,
        DAT_146723070.b * DAT_146732d40.b, DAT_146723070.a * DAT_146732d40.a
    };
    FUN_14282c460(pass, 4, tint.r, tint.g, tint.b, tint.a);
    FUN_14282c460(pass, 5, DAT_146732d50[0], DAT_146732d50[1], DAT_146732d50[2], 0);
    int32_t height, width;
    FUN_1428cd9a0(effect->textures.entries[1], &width, &height);
    const float pixelWidth = static_cast<float>(width);
    const float pixelHeight = static_cast<float>(height);
    pass = effect->passes.entries[0];
    FUN_14282c4d0(pass);
    FUN_14282c460(pass, 1, 1.0f / pixelWidth, 1.0f / pixelHeight, 0, 0);
    FUN_14282c460(pass, 0, 1.0f / DAT_143850cb8, 1.0f / DAT_143850cbc, 2.0f / (width * DAT_143850cb8), 2.0f / (height * DAT_143850cbc));
    {
        Buffer* blur = effect->passes.entries[2];
        uint32_t kernel = settings >> 3;
        if (!kernel) kernel = 3;
        blur->kernelRadius = static_cast<float>(kernel);
        const uint32_t variant = (DAT_146732e57 ? 47 : 23) - 1 + kernel;
        FUN_1428ce830(effect, 2, DAT_1467220e8->effects[variant], blur, 4);
        Stage* composite = mode == 2 ? DAT_1467220e8->effects[95] : DAT_1467220e8->effects[87];
        effect->stages.SetAt(4, composite);
    }
    return true;
}
}   // namespace f4m_1428d24c0

// @f4 0x1428d2a80
namespace f4m_1428d2a80 {
extern unsigned DAT_1467347b4;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* DAT_146a8cb20;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* DAT_1461ddc68;                     // BSGraphics::pDefaultContext  // src: CommonLibF4
extern unsigned char DAT_14384fd30[];           // BSGraphics::gRenderTargetManager  // src: PDB 1.10.155
extern float DAT_146732e50;                     // ImageSpaceEffectBlur::fBlurRadius  // src: PDB 1.10.155

// BSGraphics::RenderTargetManager::SetCurrentDepthStencilTarget  // src: PDB 1.10.155
extern void FUN_141d31940(__int64 aManager, int aTarget, int aMode, int aStencilRef, bool aUnknown);

// Parameters handed to one image-space effect; the split-screen depth of field reads its own fields.
struct ImageSpaceEffectParam
{
    void* __vftable;                        // 0x00
    char pad_0008[0x18];
    bool bSplitScreen;                      // 0x20  // src: PDB 1.10.155
    char pad_0021[3];
    unsigned int eDepthStencilStencilMode;  // 0x24  // src: PDB 1.10.155
    unsigned int uiStencilRef;              // 0x28  // src: PDB 1.10.155
    float fBlurRadius;                      // 0x2C  // src: PDB 1.10.155
};

// Shadow copy of the pipeline state the renderer keeps in sync lazily.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                            // 0x0000
    char pad_0004[0xA8];
    unsigned int eDepthStencilStencilMode;  // 0x00AC  // src: PDB 1.10.155
    char pad_00B0[4];
    unsigned int uiStencilRef;              // 0x00B4  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 0x1B70
};

class ImageSpaceEffectDepthOfFieldSplitScreen
{
public:
    virtual bool SetRenderStates(ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d2a80
bool ImageSpaceEffectDepthOfFieldSplitScreen::SetRenderStates(ImageSpaceEffectParam* apParam)
{
    if (apParam != nullptr)
    {
        if (apParam->bSplitScreen)
        {
            FUN_141d31940((__int64)DAT_14384fd30, 1, 3, 0, false);

            unsigned int uiStencilRef = apParam->uiStencilRef;
            unsigned int eStencilMode = apParam->eDepthStencilStencilMode;

            BSGraphicsRendererShadowState* shadowState;
            if (DAT_146a8cb20 != nullptr)
                shadowState = &((BSGraphicsRenderer*)DAT_146a8cb20)->shadowState;
            else
                shadowState = &((BSGraphicsRenderer*)DAT_1461ddc68)->shadowState;

            if (shadowState->eDepthStencilStencilMode != eStencilMode || shadowState->uiStencilRef != uiStencilRef)
            {
                shadowState->uiDirty |= 4;
                shadowState->eDepthStencilStencilMode = eStencilMode;
                shadowState->uiStencilRef = uiStencilRef;
            }
        }
        DAT_146732e50 = apParam->fBlurRadius;
    }
    return true;
}
}   // namespace f4m_1428d2a80

// @f4 0x1428d2b30
namespace f4m_1428d2b30 {
// src: PC_PDB_2019 0x1428d2b30

// Private stand-ins until include/ has the types.

namespace BSGraphics
{
// src: PDB 1.10.155 (enumerators)
enum SetRenderTargetMode
{
    SRTM_CLEAR = 0,
    SRTM_CLEAR_DEPTH = 1,
    SRTM_CLEAR_STENCIL = 2,
    SRTM_NO_CLEAR = 3,
    SRTM_RESTORE = 3,
    SRTM_FORCE_COPY_RESTORE = 4,
    SRTM_INIT = 5
};

// src: PDB 1.10.155 (SetCurrentDepthStencilTarget with its parameters)
class RenderTargetManager
{
public:
    void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiIndex, bool abCopy);
};

// src: PDB 1.10.155 (members, size 0x910)
struct RendererShadowState
{
    unsigned int uiDirty;
    uint8_t unknown004[0xA8];
    int eDepthStencilStencilMode;
    uint8_t unknown0B0[4];
    unsigned int uiStencilRef;
    uint8_t unknown0B8[0x858];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* DAT_1461ddc68;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern BSGraphics::RenderTargetManager DAT_14384fd30;          // the renderer's render target manager

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = DAT_146a8cb20;
    return pcontext ? pcontext->ShadowState : DAT_1461ddc68->ShadowState;
}
}

// src: PDB 1.10.155 (the class and its virtual destructor)
class ImageSpaceEffectParam
{
public:
    virtual ~ImageSpaceEffectParam();
};

// the effect's own parameter type, which the PDB does not list (the name is ours); the function reads its byte at 0x20
class DepthOfFieldSplitScreenParam : public ImageSpaceEffectParam
{
public:
    uint8_t unknown008[0x18];
    bool bRestoreDepthStencil;
};

// src: PDB 1.10.155 (RestoreRenderStates with its parameter)
class ImageSpaceEffectDepthOfFieldSplitScreen
{
public:
    virtual bool RestoreRenderStates(ImageSpaceEffectParam* apParam);
};

bool ImageSpaceEffectDepthOfFieldSplitScreen::RestoreRenderStates(ImageSpaceEffectParam* apParam)
{
    const DepthOfFieldSplitScreenParam* pParam = static_cast<const DepthOfFieldSplitScreenParam*>(apParam);
    if (pParam && pParam->bRestoreDepthStencil)
    {
        DAT_14384fd30.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_RESTORE, 0, false);
        BSGraphics::RendererShadowState& rState = BSGraphics::GetRendererShadowState();
        if (rState.eDepthStencilStencilMode != 0 || rState.uiStencilRef != 0xFF)
        {
            rState.uiDirty |= 4;
            rState.eDepthStencilStencilMode = 0;
            rState.uiStencilRef = 0xFF;
        }
    }
    return true;
}
}   // namespace f4m_1428d2b30

// @f4 0x1428d2bd0
namespace f4m_1428d2bd0 {
struct ImageSpaceEffectParam;
struct ImageSpaceTexture {
    bool forceAniso;
    void* texture;
    int renderTarget, depthBuffer, stencilBuffer;
    int filterMode, clampMode;
    bool acquiredTarget;
    void FUN_1428cd920(int target);
    void FUN_1428cd940(int depth);
};

template <class T>
struct EffectArray {
    void* vtable;
    T* entries;
    unsigned short capacity, extent, occupied, growBy;

    void setAt(unsigned short index, T value) {
        if (index >= extent) {
            extent = index + 1;
            if (value) ++occupied;
        } else if (value) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = value;
    }
};

struct ImageSpaceEffectDepthOfFieldSplitScreen {
    void* vtable;
    bool isActive, paramsChanged;
    EffectArray<void*> effects, parameters;
    EffectArray<ImageSpaceTexture*> textures, vsTextures;
    EffectArray<void*> inputs, outputs;
    bool isComputeShader;
    unsigned outputCount;
    bool useDynamicResolution;
    unsigned char effectParameters[0x47];
    ImageSpaceTexture targets[4], depth;

    void BorrowTextures(ImageSpaceEffectParam*);
};

// src: RTTI class and virtual slot in ImageSpaceEffect
void ImageSpaceEffectDepthOfFieldSplitScreen::BorrowTextures(ImageSpaceEffectParam*) {
    targets[0].FUN_1428cd920(70);
    textures.setAt(2, &targets[0]);
    targets[1].FUN_1428cd920(70);
    textures.setAt(3, &targets[1]);
    targets[2].FUN_1428cd920(70);
    textures.setAt(4, &targets[2]);
    targets[3].FUN_1428cd920(68);
    textures.setAt(5, &targets[3]);
    textures.setAt(7, 0);
    depth.FUN_1428cd940(1);
    textures.setAt(6, &depth);
}
}   // namespace f4m_1428d2bd0

// @f4 0x1428d2e00
namespace f4m_1428d2e00 {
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

// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    void ClearTexture();

    bool bIsRenderTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int iFilterMode;
    int iClampMode;
    bool bCopied;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();

    uint8_t unk08[0x40 - 0x08];
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;
    uint8_t unk58[0xb0 - 0x58];
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
    uint8_t unkB0[0xc8 - 0xb0];
};

// src: PC_PDB_2019 (class layout)
class ImageSpaceEffectDepthOfFieldSplitScreen : public ImageSpaceEffectOption {
public:
    virtual void ReturnTextures();

    ImageSpaceTexture MaskBuffer;
    ImageSpaceTexture pBufferA[5];
};

// src: PC_PDB_2019 0x1428d2e00
void ImageSpaceEffectDepthOfFieldSplitScreen::ReturnTextures()
{
    kTextures.SetAt(2, nullptr);
    kTextures.SetAt(3, nullptr);
    kTextures.SetAt(4, nullptr);
    kTextures.SetAt(5, nullptr);
    kTextures.GetAt(6)->ClearTexture();
    kTextures.SetAt(6, nullptr);
    if (kTextures.GetAt(7)) {
        kTextures.SetAt(7, nullptr);
    }
}
}   // namespace f4m_1428d2e00

// @f4 0x1428d2f40
namespace f4m_1428d2f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d1810(void*, int);

void* FUN_1428d2f40(void* apArg1, int apArg2)
{
    FUN_1428d1810(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428d2f40

// @f4 0x1428d2fa0
namespace f4m_1428d2fa0 {
// src: PC_PDB_2019 0x1428d2fa0 (declaration types; members are read and written at byte offsets)

void FUN_1428d2fa0(uint8_t* self)
{
    uint64_t v0;
    if (((uint16_t)0x0 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)(0 + 1);
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        v0 = 0;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8)) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
        v0 = *(uint64_t*)(self + 0xb8);
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8)) = (uint8_t)(0 + 1);
    if (((uint16_t)(0 + 1) >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x2;
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x1) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x1) = (uint8_t)(0 + 1);
    if (((uint16_t)0x2 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x3;
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x2) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x2) = (uint8_t)0x1;
    if (((uint16_t)0x3 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x4;
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x3) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x3) = (uint8_t)0x1;
    if (((uint16_t)0x4 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x5;
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x4) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x4) = (uint8_t)0x1;
    if (((uint16_t)0x5 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x6;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x5) != (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0xffff);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x5) = (uint8_t)0x0;
    if (((uint16_t)0x6 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x7;
        *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x6) = (uint8_t)0x0;
        return;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x6) != (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0xffff);
        }
        *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x6) = (uint8_t)0x0;
        return;
    }
}
}   // namespace f4m_1428d2fa0
