// src/f4staging/f4blk_142870000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142873190
namespace f4m_142873190 {
extern bool DAT_1438c9b28;
struct Object_142873190 {
    char pad00[8];
    bool enabled;  // 08
};

// True when both the global flag at 0x1438c9b28 and the object's flag are set.
bool FUN_142873190(Object_142873190* object)
{
    return DAT_1438c9b28 && object->enabled;
}
}   // namespace f4m_142873190

// @f4 0x142873570
namespace f4m_142873570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428719e0(void*, int);

void* FUN_142873570(void* apArg1, int apArg2)
{
    FUN_1428719e0(apArg1, apArg2);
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
}   // namespace f4m_142873570

// @f4 0x1428735d0
namespace f4m_1428735d0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0xa7];
	unsigned int ub0;
	unsigned int ub4;
	unsigned int ub8;
	unsigned int ubc;
};
extern void* DAT_143098b88[];
void FUN_1428ce0b0(Object* apThis);

Object* FUN_1428735d0(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_143098b88;
	apThis->ub0 = 0x3dcccccd;
	apThis->ub4 = 0x3dcccccd;
	apThis->ub8 = 0x3f800000;
	apThis->ubc = 0x3f800000;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace f4m_1428735d0

// @f4 0x142873630
namespace f4m_142873630 {
struct ImageSpaceEffectParam {
    virtual ~ImageSpaceEffectParam();
};

template <class T>
struct EffectPassArray {
    void* vtable;
    T** data;
    unsigned short capacity, extent, occupied, growBy;

    void setAt(unsigned short index, T* value) {
        if (index >= extent) {
            extent = index + 1;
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
struct ImageSpaceEffectTemporalAA;
extern void FUN_1428ce190(ImageSpaceEffectTemporalAA*);

struct ImageSpaceEffectTemporalAA {
    virtual ~ImageSpaceEffectTemporalAA();
    bool isActive;
    bool paramsChanged;
    EffectPassArray<ImageSpaceEffect> effectList;
    EffectPassArray<ImageSpaceEffectParam> effectParamList;
};

// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectTemporalAA::~ImageSpaceEffectTemporalAA() {
    if (effectParamList.data[0]) {
        delete effectParamList.data[0];
        effectParamList.setAt(0, 0);
    }
    if (effectParamList.data[1]) {
        delete effectParamList.data[1];
        effectParamList.setAt(1, 0);
    }
    if (effectParamList.data[6]) {
        delete effectParamList.data[6];
        effectParamList.setAt(6, 0);
    }
    if (effectParamList.data[7]) {
        delete effectParamList.data[7];
        effectParamList.setAt(7, 0);
    }
    if (effectParamList.data[2]) {
        delete effectParamList.data[2];
        effectParamList.setAt(2, 0);
    }
    if (effectParamList.data[3]) {
        delete effectParamList.data[3];
        effectParamList.setAt(3, 0);
    }
    if (effectParamList.data[4]) {
        delete effectParamList.data[4];
        effectParamList.setAt(4, 0);
    }
    if (effectParamList.data[5]) {
        delete effectParamList.data[5];
        effectParamList.setAt(5, 0);
    }
    FUN_1428ce190(this);
}
}   // namespace f4m_142873630

// @f4 0x142873880
namespace f4m_142873880 {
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
extern float DAT_1438c9be0, DAT_1438c9bf8, DAT_1438c9c10, DAT_1438c9c28, DAT_1438c9c40, DAT_1438c9bc4, DAT_1438c9bc8, DAT_1438c9bcc, DAT_1438c9bd0, DAT_1438c9bd4;
void FUN_1428cf0e0(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_1428ce990(ImageEffect*, unsigned, ImageEffectBase&, ShaderPass*, unsigned, unsigned);

void FUN_142873880(ImageEffect* effect, ImageManager* manager) {
    DAT_1438c9bc4 = DAT_1438c9be0;
    DAT_1438c9bc8 = DAT_1438c9bf8;
    DAT_1438c9bcc = DAT_1438c9c10;
    DAT_1438c9bd0 = DAT_1438c9c28;
    DAT_1438c9bd4 = DAT_1438c9c40;
    FUN_1428ce7e0(effect, 8);
    FUN_142805d00(&effect->targets, 7);
    {
        FUN_1428cf2d0(effect, 2, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[2];
        FUN_1428cd920(target, 58);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(effect, 3, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[3];
        FUN_1428cd920(target, 59);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(effect, 4, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[4];
        FUN_1428cd920(target, 32);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(effect, 5, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[5];
        FUN_1428cd940(target, 1);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(effect, 6, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[6];
        FUN_1428cd920(target, 30);
        FUN_1428cdac0(target, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[190]);
        shader->enabled = true;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(0, pass);
        FUN_1428cf0e0(effect, 0, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        FUN_1428ce990(effect, 0, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[191]);
        shader->enabled = true;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(2, pass);
        FUN_1428cf0e0(effect, 2, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        FUN_1428ce990(effect, 2, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[192]);
        shader->enabled = true;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(4, pass);
        FUN_1428cf0e0(effect, 4, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        FUN_1428ce990(effect, 4, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[190]);
        shader->enabled = true;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(1, pass);
        FUN_1428cf0e0(effect, 1, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        FUN_1428ce990(effect, 1, *shader, pass, 2, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[191]);
        shader->enabled = true;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(3, pass);
        FUN_1428cf0e0(effect, 3, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        FUN_1428ce990(effect, 3, *shader, pass, 2, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[192]);
        shader->enabled = true;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(5, pass);
        FUN_1428cf0e0(effect, 5, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        FUN_1428ce990(effect, 5, *shader, pass, 2, 0);
    }
}
}   // namespace f4m_142873880
