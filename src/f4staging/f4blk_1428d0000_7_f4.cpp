// src/f4staging/f4blk_1428d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d7df0
namespace f4m_1428d7df0 {
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
struct EffectDesc;
class ImageSpaceTexture;
void FUN_1428cd910(ImageSpaceTexture*);
class ImageSpaceTexture {
public:
    bool forceAniso;
    void* texture;
    int32_t renderTarget, depthBuffer, stencilBuffer;
    uint32_t filterMode, clampMode;
    bool acquiredTarget;
    ImageSpaceTexture() : forceAniso(false), texture(0), renderTarget(-1), depthBuffer(-1),
        stencilBuffer(-1), filterMode(0), clampMode(0), acquiredTarget(false) {}
    ~ImageSpaceTexture() { FUN_1428cd910(this); }
};

// src: CommonLibF4 ImageSpaceEffect interface and array layout.
template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    uint16_t capacity, end, size, growBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, uint32_t, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(uint32_t);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);

    bool isActive, paramsChanged;
    EffectArray<ImageSpaceEffect*> effectList;
    EffectArray<ImageSpaceEffectParam*> effectParamList;
    EffectArray<ImageSpaceTexture*> textures;
    EffectArray<ImageSpaceTexture*> vsTextures;
    EffectArray<void*> effectInputs;
    EffectArray<int32_t*> effectOutput;
    bool isComputeShader;
    uint32_t nbOutput;
    bool useDynamicResolution;
};

struct ClearColor {
    float r, g, b, a;
    void Set(float value)
    {
        r = value;
        g = value;
        b = value;
        a = value;
    }
};
class ImageSpaceEffectParam { public: virtual ~ImageSpaceEffectParam(); };
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    uint32_t unknown08;
    bool clearTarget;
    ClearColor clearColor;
};
struct ShaderVector { float x, y, z, w; };
class ImageSpaceEffectVLSLight : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* geometry, ImageSpaceEffectParam* param);
    uint8_t unknownB0[0x10];
    ShaderVector lightConstants[16];
    ShaderVector compositeConstants;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unknown04[0xc4];
    uint32_t blendMode;
};
struct RenderContext {
    uint8_t unknown00[0x1b70];
    RenderState shadowState;
};
class RenderTargetManager;
extern RenderTargetManager DAT_14384fd30;
extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;
extern bool DAT_1438cbb7f;
void FUN_14282c420(ImageSpaceShaderParam*, int index, const ShaderVector&);
void FUN_1428cd940(ImageSpaceTexture*, int depthBuffer);
int FUN_141d31770(RenderTargetManager*);
void FUN_1428cf2d0(ImageSpaceEffect*, int slot, ImageSpaceTexture*, int filter);

static inline void SetBlendMode(uint32_t mode)
{
    RenderState* state = DAT_146a8cb20 ? &DAT_146a8cb20->shadowState : &DAT_1461ddc68->shadowState;
    if (state->blendMode != mode) {
        state->dirty |= 16;
        state->blendMode = mode;
    }
}

// src: ImageSpaceEffectVLSLight Render slot and CommonLibF4 ImageSpaceEffect layout.
// Render the light accumulation pass, then composite it with blending enabled.
void ImageSpaceEffectVLSLight::Render(BSTriShape* geometry, ImageSpaceEffectParam*)
{
    ImageSpaceTexture sceneDepth, input, scratch, lightDepth;
    ImageSpaceShaderParam* constants = static_cast<ImageSpaceShaderParam*>(effectParamList.data[7]);
    FUN_14282c420(constants, 0, lightConstants[0]);
    FUN_14282c420(constants, 1, lightConstants[1]);
    FUN_14282c420(constants, 2, lightConstants[2]);
    FUN_14282c420(constants, 3, lightConstants[3]);
    FUN_14282c420(constants, 4, lightConstants[4]);
    FUN_14282c420(constants, 5, lightConstants[5]);
    FUN_14282c420(constants, 6, lightConstants[6]);
    FUN_14282c420(constants, 7, lightConstants[7]);
    FUN_14282c420(constants, 8, lightConstants[8]);
    FUN_14282c420(constants, 9, lightConstants[9]);
    FUN_14282c420(constants, 10, lightConstants[10]);
    FUN_14282c420(constants, 11, lightConstants[11]);
    FUN_14282c420(constants, 12, lightConstants[12]);
    FUN_14282c420(constants, 13, lightConstants[13]);
    FUN_14282c420(constants, 14, lightConstants[14]);
    FUN_14282c420(constants, 15, lightConstants[15]);
    constants->clearColor.Set(0);
    constants->clearTarget = true;
    FUN_1428cd940(&lightDepth, 1);
    FUN_1428cd940(&sceneDepth, FUN_141d31770(&DAT_14384fd30));
    ImageSpaceEffect* pass = effectList.data[7];
    FUN_1428cf2d0(pass, 0, &input, 0);
    FUN_1428cf2d0(pass, 2, &sceneDepth, 0);
    FUN_1428cf2d0(pass, 3, &lightDepth, 0);
    pass->Render(geometry, constants);
    SetBlendMode(2);
    constants = static_cast<ImageSpaceShaderParam*>(effectParamList.data[8]);
    FUN_14282c420(constants, 2, compositeConstants);
    constants->clearTarget = DAT_1438cbb7f;
    DAT_1438cbb7f = false;
    pass = effectList.data[8];
    FUN_1428cf2d0(pass, 0, &input, 0);
    FUN_1428cf2d0(pass, 1, &sceneDepth, 0);
    FUN_1428cf2d0(pass, 3, &lightDepth, 0);
    pass->Render(geometry, effectParamList.data[8]);
    SetBlendMode(0);
}




}   // namespace f4m_1428d7df0
