// src/f4staging/f4blk_1428d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d3130
namespace f4m_1428d3130 {
// The blur effect's vftable.  // src: RTTI
extern const unsigned char DAT_14309dfb8[];

// ImageSpaceEffect's constructor.  // src: PDB 1.10.155
extern "C" void FUN_1428ce0b0(void* self);

// NiTArray<ImageSpaceTexture*>::SetSize.  // src: PDB 1.10.155
extern "C" void FUN_142805d00(void* array, unsigned int count);

// ImageSpaceEffectBlurCS object layout.  // src: PDB 1.10.155
struct ImageSpaceEffectBlurCS {
    const void* vftable;   // +0x00
    char base[0x38];       // +0x08
    char pTextures[0x70];  // +0x40
    int iRadius;           // +0xb0
    bool bBrightPass;      // +0xb4
    bool bHDRPass;         // +0xb5
    char padB6[2];         // +0xb6
    int iBlurWidth;        // +0xb8
    int iBlurHeight;       // +0xbc
};

// ImageSpaceEffectBlurCS::ImageSpaceEffectBlurCS.  // src: PDB 1.10.155
ImageSpaceEffectBlurCS* FUN_1428d3130(ImageSpaceEffectBlurCS* self)
{
    FUN_1428ce0b0(self);
    self->vftable = DAT_14309dfb8;
    self->iBlurWidth = 0;
    self->iBlurHeight = 0;
    FUN_142805d00(&self->pTextures, 4);
    self->iRadius = -1;
    self->bBrightPass = false;
    self->bHDRPass = true;
    return self;
}
}   // namespace f4m_1428d3130

// @f4 0x1428d3180
namespace f4m_1428d3180 {
struct Object;
struct Type1_30;
class Type2_0;
class Type3_8;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
};

struct Type1_30
{
	Type2_0* p0;
	Type3_8* p8;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

class Type3_8
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_14309dfb8[];
void FUN_1428ce190(Object*);

void FUN_1428d3180(Object* apThis)
{
	apThis->pVtable = DAT_14309dfb8;
	Type2_0* v0 = apThis->p30->p0;
	if (v0)
	{
	v0->V0(1);
	if (0 >= apThis->u3a)
	{
	apThis->u3a = 1;
	}
	else
	{
	if (apThis->p30->p0)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p0 = 0;
	}
	Type3_8* v1 = apThis->p30->p8;
	if (v1)
	{
	v1->V0(1);
	if (1 >= apThis->u3a)
	{
	apThis->u3a = 2;
	}
	else
	{
	if (apThis->p30->p8)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p8 = 0;
	}
	FUN_1428ce190(apThis);
}
}   // namespace f4m_1428d3180

// @f4 0x1428d3520
namespace f4m_1428d3520 {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    void GetDimensions(int& aiWidth, int& aiHeight) const;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);

    uint8_t unk00[0x80];
    int iDispatchX;
    int iDispatchY;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam;

extern float DAT_1438cb894;   // blur setting
extern float DAT_1438cb898;   // blur setting

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectBlurCS {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

// src: PC_PDB_2019 0x1428d3520
bool ImageSpaceEffectBlurCS::UpdateParams(ImageSpaceEffectParam* apParam)
{
    int iwidth;
    int iheight;
    pTextures[2]->GetDimensions(iwidth, iheight);
    const float fWidth = static_cast<float>(iwidth);
    const float fHeight = static_cast<float>(iheight);

    ImageSpaceShaderParam* param = pShaderParams[0];
    param->SetBlurClearMode();
    param->SetPixelConstant(1, DAT_1438cb894, DAT_1438cb898, 0.0f, 0.0f);
    const float fInvHeight = 1.0f / fHeight;
    param->SetPixelConstant(2, 0.0f, fInvHeight, 0.0f, 0.0f);
    const float fInvWidth = 1.0f / fWidth;
    param->SetPixelConstant(0, static_cast<float>(iwidth), static_cast<float>(iheight), fInvWidth, fInvHeight);
    param->iDispatchX = iwidth;
    param->iDispatchY = 1;

    param = pShaderParams[1];
    param->SetBlurClearMode();
    param->SetPixelConstant(1, fInvWidth, 0.0f, 0.0f, 0.0f);
    param->SetPixelConstant(0, static_cast<float>(iwidth), static_cast<float>(iheight), fInvWidth, fInvHeight);
    param->iDispatchX = 1;
    param->iDispatchY = iheight;
    return false;
}
}   // namespace f4m_1428d3520

// @f4 0x1428d36e0
namespace f4m_1428d36e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d3180(void*, int);

void* FUN_1428d36e0(void* apArg1, int apArg2)
{
    FUN_1428d3180(apArg1, apArg2);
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
}   // namespace f4m_1428d36e0

// @f4 0x1428d3740
namespace f4m_1428d3740 {
struct Obj {
    char m_pad_0x0[0xbc];
    int m_value;
};

void FUN_1428d3740(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1428d3740

// @f4 0x1428d3750
namespace f4m_1428d3750 {
struct Obj {
    char m_pad_0x0[0xb8];
    int m_value;
};

void FUN_1428d3750(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1428d3750

// @f4 0x1428d3760
namespace f4m_1428d3760 {
struct Obj {
    char m_pad_0x0[0xb4];
    unsigned char m_value;
};

void FUN_1428d3760(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428d3760

// @f4 0x1428d3770
namespace f4m_1428d3770 {
struct Obj {
    char m_pad_0x0[0xb5];
    unsigned char m_value;
};

void FUN_1428d3770(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428d3770

// @f4 0x1428d3780
namespace f4m_1428d3780 {
struct Obj {
    char m_pad_0x0[0xb0];
    int m_value;
};

void FUN_1428d3780(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1428d3780

// @f4 0x1428d3790
namespace f4m_1428d3790 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x37];
	Member40_Object k40;
};

extern unsigned char DAT_1438c9868;
extern void* DAT_14309e048[];
void FUN_1428ce0b0();
void FUN_142805d00(void*, unsigned int);

Object* FUN_1428d3790(Object* apThis)
{
	FUN_1428ce0b0();
	apThis->pVtable = DAT_14309e048;
	FUN_142805d00(&apThis->k40, 3);
	apThis->u8 = (unsigned char)DAT_1438c9868;
	return apThis;
}
}   // namespace f4m_1428d3790

// @f4 0x1428d37d0
namespace f4m_1428d37d0 {
// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    void SetAt(uint32_t index, const T& element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != T(0))
                ++usedSize;
        }
        else if (element != T(0))
        {
            if (base[index] == T(0))
                ++usedSize;
        }
        else if (base[index] != T(0))
        {
            --usedSize;
        }
        base[index] = element;
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

class ImageSpaceTexture
{
public:
    virtual ~ImageSpaceTexture();
};

class ImageSpaceEffect_FUN_1428ce190
{
public:
    virtual ~ImageSpaceEffect_FUN_1428ce190();

    char pad08[0x28 - 0x8];
    NiTArray<ImageSpaceTexture*> textures;          // 0x28
};

// src: RTTI (class name)
class ImageSpaceEffectHDRCS : public ImageSpaceEffect_FUN_1428ce190
{
public:
    virtual ~ImageSpaceEffectHDRCS() throw();
};

ImageSpaceEffectHDRCS::~ImageSpaceEffectHDRCS() throw()
{
    for (uint32_t i = 0; i < 9; ++i)
    {
        if (textures.base[i])
        {
            delete textures.base[i];
            textures.SetAt(i, 0);
        }
    }
}
}   // namespace f4m_1428d37d0

// @f4 0x1428d3880
namespace f4m_1428d3880 {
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

void FUN_1428d3880(ImageEffect* effect, ImageManager* manager)
{
    FUN_1428ce7e0(effect, 9);
    FUN_142805d00(&effect->targets, 3);
    {
        ShaderPass* pass = NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[102]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        FUN_14282c4a0(pass, 2, DAT_1438c9640, 64);
        shader->enabled = false;
        FUN_1428ce830(effect, 4, *shader, pass, 0);
        effect->passes.SetAt(4, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[110]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        FUN_1428ce830(effect, 5, *shader, pass, 0);
        effect->passes.SetAt(5, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[111]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        FUN_1428ce830(effect, 6, *shader, pass, 0);
        effect->passes.SetAt(6, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[113]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        FUN_1428ce830(effect, 8, *shader, pass, 0);
        effect->passes.SetAt(8, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[99]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = true;
        FUN_1428ce830(effect, 2, *shader, pass, 0);
        effect->passes.SetAt(2, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[100]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = true;
        FUN_1428ce830(effect, 3, *shader, pass, 0);
        effect->passes.SetAt(3, pass);
    }
}
}   // namespace f4m_1428d3880
