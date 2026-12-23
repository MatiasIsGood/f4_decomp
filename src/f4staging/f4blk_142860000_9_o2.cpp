// src/f4staging/f4blk_142860000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142869a30
namespace f4m_142869a30 {
extern "C" {
    void FUN_1428cda90(void* param_rcx);
}

extern "C" {
    extern int32_t DAT_1438c9848;
    extern uint8_t DAT_1438c9838;
    extern uint8_t DAT_146723bae;
}

void FUN_142869a30()
{
    if (DAT_1438c9848 >= 0)
    {
        FUN_1428cda90(&DAT_1438c9838);
    }

    DAT_146723bae = 0;
}
}   // namespace f4m_142869a30

// @f4 0x142869a60
namespace f4m_142869a60 {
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

class ImageSpaceEffectHDR : public ImageSpaceEffect {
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
extern bool DAT_146723bad, DAT_146723bae;
extern ImageSpaceTextureState DAT_1438c9838;
extern float DAT_143850cb8, DAT_143850cbc, DAT_146721b9c;
void FUN_1428cda90(ImageSpaceTextureState*);
void FUN_14282c460(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
void FUN_14282c4d0(ImageSpaceEffectParam*);

// src: ImageSpaceEffectHDR RTTI, UpdateParams virtual slot and CommonLibF4 image-space settings.
bool ImageSpaceEffectHDR::UpdateParams(ImageSpaceEffectParam*)
{
    if (DAT_146723bad) {
        if (DAT_1438c9838.target >= 0)
            FUN_1428cda90(&DAT_1438c9838);
        DAT_146723bae = false;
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
}   // namespace f4m_142869a60

// @f4 0x142869d20
namespace f4m_142869d20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142868a40(void*, int);

void* FUN_142869d20(void* apArg1, int apArg2)
{
    FUN_142868a40(apArg1, apArg2);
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
}   // namespace f4m_142869d20

// @f4 0x142869d80
namespace f4m_142869d80 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x8];
	unsigned char u24;
};

extern char DAT_14384fd30[];
unsigned char FUN_141d32d00(void*, unsigned int);
void FUN_141d329d0(void*, unsigned int);
unsigned char FUN_141d32d20(void*, unsigned int);
void FUN_141d32ae0(void*, unsigned int);

void FUN_142869d80(Object* apThis)
{
	unsigned int v0 = apThis->u10;
	if ((int)v0 >= 0)
	{
	unsigned char r0 = FUN_141d32d00(DAT_14384fd30, v0);
	unsigned char v1 = !(unsigned char)r0;
	apThis->u24 = v1;
	if (!v1)
	{
	return;
	}
	FUN_141d329d0(DAT_14384fd30, apThis->u10);
	return;
	}
	unsigned int v2 = apThis->u14;
	if ((int)v2 >= 0)
	{
	unsigned char r2 = FUN_141d32d20(DAT_14384fd30, v2);
	unsigned char v3 = !(unsigned char)r2;
	apThis->u24 = v3;
	if (!v3)
	{
	return;
	}
	FUN_141d32ae0(DAT_14384fd30, apThis->u14);
	return;
	}
	unsigned int v4 = apThis->u18;
	if ((int)v4 >= 0)
	{
	unsigned char r4 = FUN_141d32d20(DAT_14384fd30, v4);
	unsigned char v5 = !(unsigned char)r4;
	apThis->u24 = v5;
	if (v5)
	{
	FUN_141d32ae0(DAT_14384fd30, apThis->u18);
	return;
	}
	}
}
}   // namespace f4m_142869d80

// @f4 0x142869e60
namespace f4m_142869e60 {
extern "C" void FUN_141d32a40(void* self, int value);
extern "C" void FUN_141d32b50(void* self, int value);
extern "C" char DAT_14384fd30;

struct Cls_142869e60 {
    uint8_t unk00[0x10];
    int32_t i10;
    int32_t i14;
    int32_t i18;
    uint8_t unk1c[0x8];
    uint8_t b24;
};

extern "C" void FUN_142869e60(Cls_142869e60* self)
{
    if (self->b24 != 0) {
        if (self->i10 >= 0) {
            FUN_141d32a40(&DAT_14384fd30, self->i10);
            self->b24 = 0;
            return;
        }
        if (self->i14 >= 0) {
            FUN_141d32b50(&DAT_14384fd30, self->i14);
            self->b24 = 0;
            return;
        }
        if (self->i18 >= 0) {
            FUN_141d32b50(&DAT_14384fd30, self->i18);
            self->b24 = 0;
            return;
        }
    }
    self->b24 = 0;
}
}   // namespace f4m_142869e60

// @f4 0x142869ec0
namespace f4m_142869ec0 {
extern "C" {
    void FUN_1428cda90(void* param_rcx);
}

extern "C" {
    extern int32_t DAT_1438c9848;
    extern uint8_t DAT_1438c9838;
    extern uint8_t DAT_146723bae;
}

void FUN_142869ec0()
{
    if (DAT_1438c9848 >= 0)
    {
        FUN_1428cda90(&DAT_1438c9838);
    }

    DAT_146723bae = 0;
}
}   // namespace f4m_142869ec0

// @f4 0x142869ef0
namespace f4m_142869ef0 {
// Stand-in for ImageSpaceEffect (src: RTTI); its constructor is FUN_1428ce0b0.
class ImageSpaceEffect_FUN_1428ce0b0
{
public:
    ImageSpaceEffect_FUN_1428ce0b0();
    virtual ~ImageSpaceEffect_FUN_1428ce0b0();

    bool isActive;          // 0x08
};

// src: RTTI (class name)
class ImageSpaceEffectAmbientOcclusion : public ImageSpaceEffect_FUN_1428ce0b0
{
public:
    ImageSpaceEffectAmbientOcclusion();
    virtual ~ImageSpaceEffectAmbientOcclusion();
};

// Starts inactive.
ImageSpaceEffectAmbientOcclusion::ImageSpaceEffectAmbientOcclusion()
{
    isActive = false;
}
}   // namespace f4m_142869ef0

// @f4 0x142869f20
namespace f4m_142869f20 {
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

// ImageSpaceEffectAmbientOcclusion over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectAmbientOcclusion_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectAmbientOcclusion (src: RTTI)
extern const void* const DAT_143098628[];
// ImageSpaceEffect destructor
void FUN_1428ce190(void* effect);

// src: RTTI (ImageSpaceEffectAmbientOcclusion vtable): its destructor
void DestroyImageSpaceEffectAmbientOcclusion(ImageSpaceEffectAmbientOcclusion_Object* effect)
{
    effect->vtable = DAT_143098628;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    FUN_1428ce190(effect);
}
}   // namespace f4m_142869f20

// @f4 0x142869f90
namespace f4m_142869f90 {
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
struct RenderTarget;
struct RenderTargets {
    const void* dispatch;
    RenderTarget** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* FUN_14282c200(void* storage);
void FUN_1401e0c80(ShaderPass*, unsigned textures, unsigned targets);

void FUN_1428ce7e0(ImageEffect*, unsigned passCount);
void FUN_142805d00(RenderTargets*, unsigned count);
void FUN_1428ce830(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);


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
            FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980,size,0,false);
    }
    RenderTarget() : active(false), texture(0), colorTarget(-1), depthTarget(-1), cubeTarget(-1),
                     filter(0), addressMode(0), external(false) {}
};
void FUN_1428cf2d0(ImageEffect*,unsigned,RenderTarget*,unsigned);
void FUN_1428cd920(RenderTarget*,int);
void FUN_1428cd940(RenderTarget*,int);
void FUN_1428cdac0(RenderTarget*,unsigned);
void FUN_1428cdab0(RenderTarget*,unsigned);

void FUN_14286ac00(float radius);
void FUN_1428cef40(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_1428cee80(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned);
extern float DAT_1438c98b8, DAT_1438c98d0, DAT_1438c98e8;
extern float DAT_146723bb8, DAT_146723bbc, DAT_146723bc0;

void FUN_142869f90(ImageEffect* effect, ImageManager* manager) {
    FUN_14286ac00(DAT_1438c98e8);
    DAT_146723bb8 = DAT_1438c98b8;
    DAT_146723bbc = DAT_1438c98d0;
    DAT_146723bc0 = DAT_1438c98e8;
    FUN_1428ce7e0(effect, 4);
    FUN_142805d00(&effect->targets, 7);
    {
        FUN_1428cf2d0(effect, 3, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[3];
        FUN_1428cd920(target, 38);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 1);
    }
    {
        FUN_1428cf2d0(effect, 4, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[4];
        FUN_1428cd920(target, 37);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 1);
    }
    {
        FUN_1428cf2d0(effect, 5, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[5];
        FUN_1428cd920(target, 62);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 1);
    }
    {
        FUN_1428cf2d0(effect, 2, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[2];
        FUN_1428cd940(target, 1);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(effect, 6, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[6];
        FUN_1428cd920(target, 27);
        FUN_1428cdac0(target, 0);
    }
    ImageShader* shader;
    ShaderPass* pass;
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(manager->effects[165]);
    shader->enabled = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(0, pass);
    FUN_1428cef40(effect, 0, 1, 2, 6, 0, 0, 0);
    FUN_1428ce830(effect, 0, *shader, pass, 3);
    shader = static_cast<ImageShader*>(manager->effects[72]);
    shader->enabled = true;
    pass = NewShaderPass();
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(1, pass);
    FUN_1428cee80(effect, 1, 3, 2, 0, 0);
    FUN_1428ce830(effect, 1, *shader, pass, 4);
    shader = static_cast<ImageShader*>(manager->effects[166]);
    shader->enabled = true;
    pass = NewShaderPass();
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(2, pass);
    FUN_1428cef40(effect, 2, 4, 2, 6, 0, 0, 0);
    FUN_1428ce830(effect, 2, *shader, pass, 5);
    pass = NewShaderPass();
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(3, pass);
    FUN_1428cef40(effect, 3, 5, 2, 6, 0, 0, 0);
    FUN_1428ce830(effect, 3, *shader, pass, 0);
}
}   // namespace f4m_142869f90
