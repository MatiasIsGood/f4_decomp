// src/f4staging/f4blk_142860000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x14286d3b0
namespace f4m_14286d3b0 {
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

void FUN_14286d3b0(ImageEffect* effect)
{
    ShaderPass* pass = effect->passes.entries[5];
    ImageShader* shader = static_cast<ImageShader*>(DAT_1467220e8->effects[178]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(5, pass);
    FUN_1428cf010(effect, 5, 5, 3, 12, 4, 2, 0, 1, 1);
    FUN_1428ce830(effect, 5, *shader, pass, 11);

    pass = effect->passes.entries[6];
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(6, pass);
    FUN_1428cf010(effect, 6, 5, 3, 11, 4, 2, 0, 1, 1);
    FUN_1428ce830(effect, 6, *shader, pass, 12);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(DAT_1467220e8->effects[187]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(7, pass);
    FUN_1428cedd0(effect, 7, 11, 0);
    FUN_1428ce830(effect, 7, *shader, pass, 13);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(DAT_1467220e8->effects[187]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(8, pass);
    FUN_1428cedd0(effect, 8, 12, 0);
    FUN_1428ce830(effect, 8, *shader, pass, 13);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(DAT_1467220e8->effects[188]);
    shader->active = true;
    FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(9, pass);
    FUN_1428cedd0(effect, 9, 13, 0);
    FUN_1428ce830(effect, 9, *shader, pass, 0);
}
}   // namespace f4m_14286d3b0

// @f4 0x14286d8a0
namespace f4m_14286d8a0 {
extern uint8_t DAT_146723be0;

void FUN_14286d8a0()
{
    DAT_146723be0 = 0;
}
}   // namespace f4m_14286d8a0

// @f4 0x14286d8b0
namespace f4m_14286d8b0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_14286d8b0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_14286d8b0

// @f4 0x14286d8d0
namespace f4m_14286d8d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14286b0f0(void*, int);

void* FUN_14286d8d0(void* apArg1, int apArg2)
{
    FUN_14286b0f0(apArg1, apArg2);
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
}   // namespace f4m_14286d8d0

// @f4 0x14286db50
namespace f4m_14286db50 {
extern void* DAT_146723bf8;
void FUN_1428dd060(void*);

void FUN_14286db50()
{
    FUN_1428dd060(DAT_146723bf8);
}
}   // namespace f4m_14286db50

// @f4 0x14286db70
namespace f4m_14286db70 {
extern unsigned char DAT_1461e0900[];
extern void* DAT_146723be8;
extern void* DAT_146723bf0;
extern void* DAT_146723bf8;
void FUN_141d0e940(void*, void*);
void FUN_1428dd060(void*);

int FUN_14286db70()
{
    FUN_1428dd060(DAT_146723bf8);
    FUN_141d0e940(DAT_1461e0900, DAT_146723be8);
    FUN_141d0e940(DAT_1461e0900, DAT_146723bf0);
    DAT_146723be8 = 0;
    DAT_146723bf0 = 0;
    DAT_146723bf8 = 0;
    return 0;
}
}   // namespace f4m_14286db70

// @f4 0x14286dbd0
namespace f4m_14286dbd0 {
struct Vec3_14286dbd0
{
	Vec3_14286dbd0& operator=(const Vec3_14286dbd0& other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}

	float x, y, z;
};

struct Record_14286dbd0
{
	uint32_t flags;           // 0x00
	Vec3_14286dbd0 a;         // 0x04
	float value;              // 0x10
	Vec3_14286dbd0 b;         // 0x14
	Vec3_14286dbd0 c;         // 0x20
	uint32_t pad2c;           // 0x2c
};

extern uint32_t DAT_146732690;                 // current lane
extern uint32_t DAT_146723c20[];               // per-lane record counters
extern Record_14286dbd0 DAT_146723c30[][0x271];  // records per lane

void FUN_14286dbd0(int mode, const Vec3_14286dbd0* a, float value, const Vec3_14286dbd0* b,
                   const Vec3_14286dbd0* c, bool f1, bool f2, bool f3, bool f4)
{
	uint32_t lane = DAT_146732690;
	uint32_t& count = DAT_146723c20[lane];
	uint32_t index = count;
	Record_14286dbd0* r = &DAT_146723c30[lane][index];
	r->flags = mode == 0;
	r->a = *a;
	r->value = value;
	r->b = *b;
	r->c = *c;
	r->flags |= (f1 ? 2 : 0) | (f2 ? 4 : 0) | (f3 ? 8 : 0) | (f4 ? 0x10 : 0);
	++count;
}
}   // namespace f4m_14286dbd0

// @f4 0x14286dea0
namespace f4m_14286dea0 {
extern void* DAT_146723c28;
void FUN_1428dd060(void*);

void FUN_14286dea0()
{
    FUN_1428dd060(DAT_146723c28);
}
}   // namespace f4m_14286dea0

// @f4 0x14286dec0
namespace f4m_14286dec0 {
extern void* DAT_146723c28;
extern void* DAT_146723c00;
extern void* DAT_146723c08;
extern void* DAT_146723c10;
extern void* DAT_146723c18;
extern char DAT_1461e0900;

void FUN_1428dd060(void* object);
void FUN_141d0e940(void* pool, void* entry);

// Shuts down DAT_146723c28 and returns the four cached entries to the pool.
void FUN_14286dec0()
{
    FUN_1428dd060(DAT_146723c28);
    FUN_141d0e940(&DAT_1461e0900, DAT_146723c00);
    FUN_141d0e940(&DAT_1461e0900, DAT_146723c08);
    FUN_141d0e940(&DAT_1461e0900, DAT_146723c10);
    FUN_141d0e940(&DAT_1461e0900, DAT_146723c18);
    DAT_146723c28 = 0;
}
}   // namespace f4m_14286dec0

// @f4 0x14286df30
namespace f4m_14286df30 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1467326a0;
extern unsigned __int64 DAT_1467326a8;
extern unsigned __int64 DAT_1467326b0;
extern unsigned __int64 DAT_1467326b8;
extern char DAT_143098820[];
extern char DAT_143098838[];
extern char DAT_143098850[];
extern char DAT_143098868[];
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1428dccb0(unsigned __int64, void*);
void FUN_1428dce00(unsigned __int64, unsigned __int64);

void FUN_14286df30(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = FUN_1428dccb0(r1, DAT_143098820);
	DAT_1467326a0 = r2;
	}
	else
	{
	DAT_1467326a0 = 0;
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (r4)
	{
	unsigned __int64 r5 = FUN_1428dccb0(r4, DAT_143098838);
	DAT_1467326a8 = r5;
	}
	else
	{
	DAT_1467326a8 = 0;
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r7 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (r7)
	{
	unsigned __int64 r8 = FUN_1428dccb0(r7, DAT_143098850);
	DAT_1467326b0 = r8;
	}
	else
	{
	DAT_1467326b0 = 0;
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r10 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (r10)
	{
	unsigned __int64 r11 = FUN_1428dccb0(r10, DAT_143098868);
	DAT_1467326b8 = r11;
	}
	else
	{
	DAT_1467326b8 = 0;
	}
	FUN_1428dce00(DAT_1467326a0, auiArg0);
	FUN_1428dce00(DAT_1467326a8, auiArg0);
	FUN_1428dce00(DAT_1467326b0, auiArg0);
	FUN_1428dce00(DAT_1467326b8, auiArg0);
}
}   // namespace f4m_14286df30
