// src/f4staging/f4blk_142890000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142898310
namespace f4m_142898310 {
struct EffectArray
{
    void* vtable;
    void** entries;
    uint16_t capacity;
    uint16_t length;
    uint16_t count;
    uint16_t growth;
};

class ImageSpaceEffect;

ImageSpaceEffect* FUN_1428ce0b0(ImageSpaceEffect* effect);
void FUN_142805d00(EffectArray* textures, uint16_t capacity);

extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern float DAT_146733040;
extern float DAT_146733044;
extern float DAT_146733048;

class __declspec(novtable) ImageSpaceEffect
{
public:
    ImageSpaceEffect() { FUN_1428ce0b0(this); }
    virtual void Render();

protected:
    uint16_t flags;
    EffectArray childEffects;
    EffectArray parameters;
    EffectArray inputTextures;
    EffectArray outputTextures;
    EffectArray inputs;
    EffectArray samplerIndices;
    bool active;
    uint32_t passCount;
    bool enabled;
};

struct TextureBinding
{
    bool enabled;
    void* texture;
    int32_t target;
    int32_t source;
    int32_t sampler;
    uint32_t width;
    uint32_t height;
    bool persistent;

    TextureBinding()
        : enabled(false), texture(0), target(-1), source(-1), sampler(-1),
          width(0), height(0), persistent(false)
    {
    }
};

class ImageSpaceEffectFullScreenBlur : public ImageSpaceEffect
{
public:
    __forceinline ImageSpaceEffectFullScreenBlur()
    {
        FUN_142805d00(&inputTextures, 4);
        DAT_146733040 = DAT_1438487d0;
        DAT_146733044 = DAT_1438487d4;
        DAT_146733048 = DAT_1438487d8;
    }
    virtual void Render();
    ImageSpaceEffectFullScreenBlur* FUN_142898310();

private:
    TextureBinding bindings[3];
};

ImageSpaceEffectFullScreenBlur* ImageSpaceEffectFullScreenBlur::FUN_142898310()
{
    this->ImageSpaceEffectFullScreenBlur::ImageSpaceEffectFullScreenBlur();
    return this;
}
}   // namespace f4m_142898310

// @f4 0x142898410
namespace f4m_142898410 {
extern "C" void FUN_1428cd910(void* self);
extern "C" void FUN_1428ce190(void* self);
extern "C" void* DAT_14309a4b8;

struct Cls_142898410 {
    void* vftable;
    uint8_t unk08[0x28];
    void** unk30;
    uint8_t unk38[2];
    uint16_t unk3a;
    uint16_t unk3c;
    uint8_t unk3e[0xea];
};

extern "C" void FUN_142898410(Cls_142898410* self)
{
    self->vftable = &DAT_14309a4b8;
    uint32_t edi = 0;
    do {
        void** arr = self->unk30;
        void* ptr = arr[edi];
        if (ptr != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(ptr, 1);
            if (edi >= self->unk3a) {
                self->unk3a = static_cast<uint16_t>(edi + 1);
            } else {
                void** arr2 = self->unk30;
                if (arr2[edi] != nullptr) {
                    self->unk3c = static_cast<uint16_t>(self->unk3c - 1);
                }
            }
            void** arr3 = self->unk30;
            arr3[edi] = nullptr;
        }
        ++edi;
    } while (static_cast<int>(edi) < 0x12);

    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x128;
    int esi = 2;
    do {
        p -= 0x28;
        FUN_1428cd910(p);
        --esi;
    } while (esi >= 0);

    FUN_1428ce190(self);
}
}   // namespace f4m_142898410

// @f4 0x142898510
namespace f4m_142898510 {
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
    char effectState[0xa0];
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
void FUN_14282c4d0(ShaderPass*);
void FUN_1401e0c80(ShaderPass*, unsigned textures, unsigned targets);
void FUN_14282c4a0(ShaderPass*, unsigned slot, const float* constants, unsigned size);
void FUN_1428ce7e0(ImageEffect*, unsigned passCount);
void FUN_142805d00(RenderTargets*, unsigned count);
void FUN_1428ce830(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);
extern const float DAT_1438c9640[];

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    return storage ? FUN_14282c200(storage) : 0;
}


void FUN_1428cedd0(ImageEffect*,unsigned,unsigned,unsigned);
void FUN_1428cee80(ImageEffect*,unsigned,unsigned,unsigned,unsigned,unsigned);
void FUN_142898510(ImageEffect* effect, ImageManager* manager) {
    FUN_1428ce7e0(effect,18);
    {
        ShaderPass* pass=NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader=static_cast<ImageShader*>(manager->effects[102]);
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        FUN_14282c4a0(pass,2,DAT_1438c9640,64);
        FUN_1428ce830(effect,0,*shader,pass,2);
        effect->passes.SetAt(0,pass);
    }
    FUN_1428cedd0(effect,0,1,1);
    effect->passes.SetAt(1,0);
    FUN_1428cee80(effect,1,2,3,0,0);
    FUN_1428ce830(effect,1,*manager->effects[23],0,2);
    effect->passes.SetAt(2,0);
    FUN_1428cee80(effect,2,2,3,0,0);
    FUN_1428ce830(effect,2,*manager->effects[24],0,2);
    effect->passes.SetAt(3,0);
    FUN_1428cee80(effect,3,2,3,0,0);
    FUN_1428ce830(effect,3,*manager->effects[25],0,2);
    effect->passes.SetAt(4,0);
    FUN_1428cee80(effect,4,2,3,0,0);
    FUN_1428ce830(effect,4,*manager->effects[26],0,2);
    effect->passes.SetAt(5,0);
    FUN_1428cee80(effect,5,2,3,0,0);
    FUN_1428ce830(effect,5,*manager->effects[27],0,2);
    effect->passes.SetAt(6,0);
    FUN_1428cee80(effect,6,2,3,0,0);
    FUN_1428ce830(effect,6,*manager->effects[28],0,2);
    effect->passes.SetAt(7,0);
    FUN_1428cee80(effect,7,2,3,0,0);
    FUN_1428ce830(effect,7,*manager->effects[29],0,2);
    effect->passes.SetAt(10,0);
    FUN_1428cee80(effect,10,2,3,0,0);
    FUN_1428ce830(effect,10,*manager->effects[47],0,2);
    effect->passes.SetAt(11,0);
    FUN_1428cee80(effect,11,2,3,0,0);
    FUN_1428ce830(effect,11,*manager->effects[48],0,2);
    effect->passes.SetAt(12,0);
    FUN_1428cee80(effect,12,2,3,0,0);
    FUN_1428ce830(effect,12,*manager->effects[49],0,2);
    effect->passes.SetAt(13,0);
    FUN_1428cee80(effect,13,2,3,0,0);
    FUN_1428ce830(effect,13,*manager->effects[50],0,2);
    effect->passes.SetAt(14,0);
    FUN_1428cee80(effect,14,2,3,0,0);
    FUN_1428ce830(effect,14,*manager->effects[51],0,2);
    effect->passes.SetAt(15,0);
    FUN_1428cee80(effect,15,2,3,0,0);
    FUN_1428ce830(effect,15,*manager->effects[52],0,2);
    effect->passes.SetAt(16,0);
    FUN_1428cee80(effect,16,2,3,0,0);
    FUN_1428ce830(effect,16,*manager->effects[53],0,2);
    {
        ShaderPass* pass=NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader=static_cast<ImageShader*>(manager->effects[102]);
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        FUN_14282c4a0(pass,2,DAT_1438c9640,64);
        FUN_1428ce830(effect,8,*shader,pass,0);
        effect->passes.SetAt(8,pass);
    }
    FUN_1428cedd0(effect,8,2,1);
    FUN_1428ce830(effect,9,*manager->effects[72],0,0);
    effect->passes.SetAt(9,0);
    FUN_1428cedd0(effect,9,1,0);
}
}   // namespace f4m_142898510
