// src/f4staging/f4blk_1428d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428d4a80
namespace f4m_1428d4a80 {
extern unsigned char DAT_1438cb8f8[];
extern int32_t DAT_1438cb908;
extern uint8_t DAT_146733430;

void FUN_1428cda90(void*);

void FUN_1428d4a80()
{
    if (DAT_1438cb908 >= 0) {
        FUN_1428cda90(DAT_1438cb8f8);
    }
    DAT_146733430 = 0;
}
}   // namespace f4m_1428d4a80

// @f4 0x1428d4ab0
namespace f4m_1428d4ab0 {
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

class ImageSpaceEffectHDRCS : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

struct HDRSettings {
    float eyeAdaptSpeed, bloomBlurRadius, bloomThreshold, bloomScale;
    float receiveBloomThreshold, white, sunlightScale, skyScale, eyeAdaptStrength;
};
struct CinematicSettings { float saturation, brightness, contrast; };
struct ColorOverlay { float amount, r, g, b; };
class ImageSpaceManager {
public:
    uint8_t managerState[0x80];
    HDRSettings hdr;
    CinematicSettings cinematic;
    ColorOverlay tint;
    float depthOfField[6];
    ColorOverlay fade;
};
struct ImageSpaceTextureState {
    uint8_t state[0x10];
    int target;
};

extern ImageSpaceManager* DAT_1467220e8;
extern bool DAT_146733432, DAT_146733430;
extern ImageSpaceTextureState DAT_1438cb8f8;
extern float DAT_143850cb8, DAT_143850cbc, DAT_146721b9c;
void FUN_1428cda90(ImageSpaceTextureState*);
void FUN_14282c460(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
void FUN_14282c4d0(ImageSpaceEffectParam*);

// src: ImageSpaceEffectHDRCS RTTI, UpdateParams virtual slot and CommonLibF4 image-space settings.
bool ImageSpaceEffectHDRCS::UpdateParams(ImageSpaceEffectParam*)
{
    if (DAT_146733432) {
        if (DAT_1438cb8f8.target >= 0)
            FUN_1428cda90(&DAT_1438cb8f8);
        DAT_146733430 = false;
    }

    const ImageSpaceManager& settings = *DAT_1467220e8;
    float saturation = settings.cinematic.saturation;
    float brightness = settings.cinematic.brightness;
    float contrast = settings.cinematic.contrast;
    float tintAmount = settings.tint.amount;
    float red = settings.tint.r, green = settings.tint.g, blue = settings.tint.b;
    float fadeAmount = settings.fade.amount;
    float fadeRed = settings.fade.r, fadeGreen = settings.fade.g, fadeBlue = settings.fade.b;

    float blur = settings.hdr.bloomBlurRadius;
    float threshold = settings.hdr.receiveBloomThreshold;
    float white = settings.hdr.white;
    float strength = settings.hdr.eyeAdaptStrength;
    if (blur > 1.0f)
        blur = 0.02f;
    ImageSpaceEffectParam* pass;
    if (fadeAmount > 0.0f) {
        pass = effectParamList.data[3];
        FUN_14282c460(pass, 4, fadeRed, fadeGreen, fadeBlue, fadeAmount);
    } else {
        pass = effectParamList.data[2];
    }
    FUN_14282c460(pass, 0, threshold, white, strength, blur);
    FUN_14282c460(pass, 1, saturation, 0.0f, contrast, brightness);
    FUN_14282c460(pass, 2, red, green, blue, tintAmount);
    FUN_14282c460(pass, 3, DAT_143850cb8, DAT_143850cbc, 1.0f / DAT_143850cb8, 1.0f / DAT_143850cbc);

    ImageSpaceEffectParam* adapt = effectParamList.data[8];
    float frameTime = DAT_146721b9c;
    FUN_14282c4d0(adapt);
    float fraction = 1.0f - powf(1.0f - DAT_1467220e8->hdr.eyeAdaptSpeed * 0.01f, frameTime * 30.0f);
    FUN_14282c460(adapt, 1, 0.0f, 0.0f, fraction, fraction);
    return true;
}
}   // namespace f4m_1428d4ab0

// @f4 0x1428d4d70
namespace f4m_1428d4d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d37d0(void*, int);

void* FUN_1428d4d70(void* apArg1, int apArg2)
{
    FUN_1428d37d0(apArg1, apArg2);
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
}   // namespace f4m_1428d4d70

// @f4 0x1428d4dd0
namespace f4m_1428d4dd0 {
extern unsigned char DAT_1438cb8f8[];
extern int32_t DAT_1438cb908;
extern uint8_t DAT_146733430;

void FUN_1428cda90(void*);

void FUN_1428d4dd0()
{
    if (DAT_1438cb908 >= 0) {
        FUN_1428cda90(DAT_1438cb8f8);
    }
    DAT_146733430 = 0;
}
}   // namespace f4m_1428d4dd0

// @f4 0x1428d4e00
namespace f4m_1428d4e00 {
// src: RTTI vtable ??_7ImageSpaceEffectMap@@6B@ (ImageSpaceEffectMap's virtual function table)
extern void* DAT_14309e0b8[];

// src: RTTI (ImageSpaceEffect); its constructor, which sets up the effect's arrays.
void FUN_1428ce0b0(void* effect);

// src: RTTI (ImageSpaceEffectMap, derived from ImageSpaceEffect)
struct ImageSpaceEffectMap {
    void** vtbl;
};

// Constructor of ImageSpaceEffectMap: builds the ImageSpaceEffect base, then installs the map effect's vtable.
ImageSpaceEffectMap* FUN_1428d4e00(ImageSpaceEffectMap* self)
{
    FUN_1428ce0b0(self);
    self->vtbl = DAT_14309e0b8;
    return self;
}
}   // namespace f4m_1428d4e00

// @f4 0x1428d4e30
namespace f4m_1428d4e30 {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectMap over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectMap_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectMap (src: RTTI)
extern const void* const DAT_14309e0b8[];
// ImageSpaceEffect destructor
void FUN_1428ce190(void* effect);

// src: RTTI (ImageSpaceEffectMap vtable): its destructor
void DestroyImageSpaceEffectMap(ImageSpaceEffectMap_Object* effect)
{
    effect->vtable = DAT_14309e0b8;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    FUN_1428ce190(effect);
}
}   // namespace f4m_1428d4e30

// @f4 0x1428d4fe0
namespace f4m_1428d4fe0 {
// src: reasoned layout from this function: the effect's input texture holder (the texture at +8)
struct MapEffectInput {
    void* unk00;
    void* texture;  // 08
};

// src: RTTI (.?AVImageSpaceEffectMap@@, an ImageSpaceEffect); fields from this function
struct ImageSpaceEffectMapView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void** shaders;           // 30 the effect's shader list (first entry used)
    void* unk38;
    void* unk40;
    MapEffectInput* input;    // 48
};

void FUN_1428cd9a0(void* texture, int* width, int* height);  // the texture's size in pixels
void FUN_14282c460(void* shader, int index, float x, float y, float z, float w);  // sets a four-float shader constant

// src: RTTI (slot 9 of ImageSpaceEffectMap's vtable); the function's name is not known. It sets the first shader's
// constant 0 to one texel of the input texture (1/width, 1/height, 0, 0) and reports success. The second argument
// (the effect parameters the slot is given) is not used here.
bool FUN_1428d4fe0(ImageSpaceEffectMapView* effect, void* parameters)
{
    void* shader = effect->shaders[0];
    int width;
    int height;
    FUN_1428cd9a0(effect->input->texture, &width, &height);
    FUN_14282c460(shader, 0, 1.0f / (float)width, 1.0f / (float)height, 0.0f, 0.0f);
    return true;
}
}   // namespace f4m_1428d4fe0
