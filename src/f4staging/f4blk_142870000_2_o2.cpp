// src/f4staging/f4blk_142870000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142872da0
namespace f4m_142872da0 {

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
struct EffectDesc;
class ImageSpaceTexture;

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

class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
    uint32_t mode;
};

struct CameraFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
};
struct SceneCamera {
    uint8_t beforeFrustum[0x160];
    CameraFrustum frustum;
};
extern SceneCamera* DAT_146721ae0;
extern uint32_t DAT_14384fd50, DAT_14384fd54;
extern float DAT_143850cb8, DAT_143850cbc;
extern float DAT_146732934, DAT_146732938, DAT_14673293c;

void FUN_14282c460(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
float FUN_141b12e50(float minimum, float maximum);

static inline void SetDimensions(ImageSpaceEffectParam* pass, int index, uint32_t width, uint32_t height)
{
    FUN_14282c460(pass, index, float(width), float(height), 1.0f / width, 1.0f / height);
}

// src: ImageSpaceEffectScalableAmbientObscurance RTTI, UpdateParams virtual slot.
// Supply the depth reconstruction, mip dimensions, and projection constants to the AO passes.
bool ImageSpaceEffectScalableAmbientObscurance::UpdateParams(ImageSpaceEffectParam*)
{
    const CameraFrustum& frustum = DAT_146721ae0->frustum;
    const float nearPlane = frustum.nearPlane, farPlane = frustum.farPlane;
    const uint32_t width = uint32_t(DAT_14384fd50 * DAT_143850cb8);
    const uint32_t height = uint32_t(DAT_14384fd54 * DAT_143850cbc);
    const uint32_t halfWidth = width >> 1, halfHeight = height >> 1;
    const uint32_t quarterWidth = width >> 2, quarterHeight = height >> 2;
    const uint32_t eighthWidth = width >> 3, eighthHeight = height >> 3;
    const uint32_t sixteenthWidth = width >> 4, sixteenthHeight = height >> 4;
    const float xScale = 2.0f / (frustum.right - frustum.left);
    const float yScale = 2.0f / (frustum.top - frustum.bottom);

    ImageSpaceEffectParam* pass = effectParamList.data[0];
    FUN_14282c460(pass, 0, farPlane * nearPlane, nearPlane - farPlane,
                  farPlane, 0);
    FUN_14282c460(pass, 1, float(width), float(height), 0, 0);
    SetDimensions(effectParamList.data[1], 0, halfWidth, halfHeight);
    SetDimensions(effectParamList.data[2], 0, quarterWidth, quarterHeight);
    SetDimensions(effectParamList.data[3], 0, eighthWidth, eighthHeight);
    SetDimensions(effectParamList.data[4], 0, sixteenthWidth, sixteenthHeight);

    const float angle = FUN_141b12e50(0, 3.14159265358979323846f);
    pass = effectParamList.data[5 + (mode != 0)];
    FUN_14282c460(pass, 0, -2.0f / (float(width) * xScale), -2.0f / (float(height) * yScale),
                  1.0f / xScale, 1.0f / yScale);
    FUN_14282c460(pass, 1, angle, DAT_146732934, DAT_14673293c, DAT_146732938);
    SetDimensions(pass, 2, width, height);
    SetDimensions(effectParamList.data[7 + (mode != 0)], 0, width, height);
    SetDimensions(effectParamList.data[9], 0, width, height);
    return true;
}
}   // namespace f4m_142872da0
