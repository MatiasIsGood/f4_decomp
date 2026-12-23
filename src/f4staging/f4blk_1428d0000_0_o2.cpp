// src/f4staging/f4blk_1428d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d0050
namespace f4m_1428d0050 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_1428d0050(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_1428d0050

// @f4 0x1428d0140
namespace f4m_1428d0140 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_1428d0140(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_1428d0140

// @f4 0x1428d0230
namespace f4m_1428d0230 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_1428d0230(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_1428d0230

// @f4 0x1428d0320
namespace f4m_1428d0320 {
#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned char ub0;
	char padb1[0x7];
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned int uc8;
	unsigned __int64 ucc;
	unsigned char ud4;
};
#pragma pack(pop)
void FUN_1428ce0b0(Object* apThis);
extern void* DAT_14309de08[];

Object* FUN_1428d0320(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_14309de08;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->ucc = 0;
	apThis->ud4 = 0;
	apThis->uc0 = 0xffffffffffffffff;
	apThis->uc8 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1428d0320

// @f4 0x1428d0380
namespace f4m_1428d0380 {
struct Object;
struct Type1_30;
class Type2_0;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
	char pad3e[0x72];
	Memberb0_Object kb0;
};

struct Type1_30
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_14309de08[];
unsigned __int64 FUN_1428cda50(void*);
void FUN_1428cda90(void*);
void FUN_1428cd910(void*);
void FUN_1428ce190(Object*);

void FUN_1428d0380(Object* apThis)
{
	apThis->pVtable = DAT_14309de08;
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
	unsigned __int64 r1 = FUN_1428cda50(&apThis->kb0);
	if (r1)
	{
	FUN_1428cda90(&apThis->kb0);
	}
	FUN_1428cd910(&apThis->kb0);
	FUN_1428ce190(apThis);
}
}   // namespace f4m_1428d0380

// @f4 0x1428d0590
namespace f4m_1428d0590 {
// src: PC_PDB_2019 0x1428d0590 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_146733408;
extern uint8_t DAT_146733409;
void FUN_1428cf2d0(uint8_t*, int32_t, uint8_t*, int32_t);

void FUN_1428d0590(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    if ((*(uint8_t*)(self + 0x9) != (uint8_t)0x0)) {
        t0 = *(uint64_t*)(self);
        r1 = ((uint64_t (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x48))(self, a2);
        *(uint8_t*)(self + 0x9) = (uint8_t)r1;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18)) != (uint64_t)0)) {
        v0 = (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18)) + 0xfffffffffffffee8ull);
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(self + 0x30);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    FUN_1428cf2d0((uint8_t*)(v0 + (uint64_t)0x118), 0, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x48)), 0);
    FUN_1428cf2d0((uint8_t*)(v0 + (uint64_t)0x118), 1, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x48) + 0x8), 1);
    FUN_1428cf2d0((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 2), (self + 0xb0), 0);
    ((void (*)(uint64_t, uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)(v0 + (uint64_t)0x118)) + 0x8))((v0 + (uint64_t)0x118), a1, t3);
    FUN_1428cf2d0((uint8_t*)(v0 + (uint64_t)0x118), 0, 0, 0);
    FUN_1428cf2d0((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 1), 0, 0);
    FUN_1428cf2d0((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 2), 0, 0);
    DAT_146733408 = (uint8_t)0x0;
    DAT_146733409 = (uint8_t)0x0;
}
}   // namespace f4m_1428d0590

// @f4 0x1428d0690
namespace f4m_1428d0690 {
struct Settings_1428d0690 {
    char pad00[0x50];
    float a;  // 50
    float b;  // 54
    float c;  // 58
    float d;  // 5C
};
extern Settings_1428d0690* DAT_1467220e8;
struct Object_1428d0690 {
    char pad00[0x30];
    void** target;  // 30
};
void FUN_14282c460(void* shader, int index, float x, float y, float z, float w);

// Sets constant 0 of the target from the four settings at +0x50 of 0x1467220e8; true.
bool FUN_1428d0690(Object_1428d0690* object)
{
    Settings_1428d0690* settings = DAT_1467220e8;
    FUN_14282c460(*object->target, 0, settings->a, settings->b, settings->c, settings->d);
    return true;
}
}   // namespace f4m_1428d0690

// @f4 0x1428d06d0
namespace f4m_1428d06d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d0380(void*, int);

void* FUN_1428d06d0(void* apArg1, int apArg2)
{
    FUN_1428d0380(apArg1, apArg2);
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
}   // namespace f4m_1428d06d0

// @f4 0x1428d0740
namespace f4m_1428d0740 {
extern uint8_t DAT_146733409;

uint32_t FUN_1428d0740()
{
    return DAT_146733409;
}
}   // namespace f4m_1428d0740

// @f4 0x1428d0890
namespace f4m_1428d0890 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    Object2* m30;
    uint8_t pad38[0x2];
    unsigned short m3a;
    unsigned short m3c;
    uint8_t pad3e[0x72];
    void* mb0;
    void* mb8;
    uint8_t padc0[0x8];
    unsigned char mc8;
    uint8_t padc9[0x9f];
    unsigned char m168;
};

struct Object2
{
    Object5* m0;
    Object4* m8;
    Object3* m10;
    Object6* m18;
};

struct Object3
{
    virtual void vf0(int);
};

struct Object4
{
    virtual void vf0(int);
};

struct Object5
{
    virtual void vf0(int);
};

struct Object6
{
    virtual void vf0(int);
};

extern unsigned char DAT_143098c78[];
extern unsigned char DAT_14309de88[];
void FUN_141b3d920(void*);
void FUN_1428cd910(void*);
void FUN_1428ce190(void*);

void FUN_1428d0890(Object* apArg1)
{
    apArg1->m0 = DAT_14309de88;
    if (apArg1->m30->m10 != 0)
    {
        apArg1->m30->m10->vf0(1);
        if (((unsigned short)(1 + 1)) >= apArg1->m3a)
        {
            apArg1->m3a = 1 + 2;
        }
        else
        {
            if (apArg1->m30->m10 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m10 = 0;
    }
    if (apArg1->m30->m8 != 0)
    {
        apArg1->m30->m8->vf0(1);
        if (1 >= apArg1->m3a)
        {
            apArg1->m3a = 1 + 1;
        }
        else
        {
            if (apArg1->m30->m8 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m8 = 0;
    }
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(1);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 1;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(1);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 1;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    if (apArg1->m30->m18 != 0)
    {
        apArg1->m30->m18->vf0(1);
        if (((unsigned short)(1 + 2)) >= apArg1->m3a)
        {
            apArg1->m3a = 4;
        }
        else
        {
            if (apArg1->m30->m18 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m18 = 0;
    }
    void* cur = &apArg1->m168;
    int cur2 = 1 + 1;
    do
    {
        cur = (uint8_t*)cur - 0x28;
        FUN_1428cd910(cur);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_1428cd910(&apArg1->mc8);
    void* value13 = apArg1->mb8;
    apArg1->mb0 = DAT_143098c78;
    FUN_141b3d920(value13);
    FUN_1428ce190(apArg1);
}
}   // namespace f4m_1428d0890

// @f4 0x1428d0eb0
namespace f4m_1428d0eb0 {
struct Buffer;
struct Texture;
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

struct ImageSpaceEffectParam;
bool FUN_1428d0eb0(ImageEffect* effect, const ImageSpaceEffectParam*) {
    ImageManager* manager = DAT_1467220e8;
    const float nearPlane = DAT_146721ae0->nearPlane;
    const float farPlane = DAT_146721ae0->farPlane;
    float strength, distance, range;
    uint32_t settings;
    if (DAT_146721ccc == 3 && manager->overrideParams) {
        FocusOverride* params = manager->overrideParams;
        strength = params->strength; distance = params->distance; range = params->range;
        settings = static_cast<uint32_t>(params->mode);
    } else {
        distance = manager->distance; range = manager->range; strength = manager->strength;
        settings = static_cast<uint32_t>(manager->mode);
    }
    const float depthRange = farPlane - nearPlane;
    const float depthProduct = farPlane * nearPlane;
    const uint32_t mode = settings & 3;
    const float nearEnabled = mode > 1 ? 0.0f : 1.0f;
    const float farEnabled = (mode == 0 || mode == 2) ? 1.0f : 0.0f;
    const float useMask = (settings & 4) > 0 ? 1.0f : 0.0f;
    const float nearFocus = distance - range;
    const float farFocus = range + distance;
    Buffer* pass = effect->mode->masked ? effect->passes.entries[4] : effect->passes.entries[2];
    FUN_14282c460(pass, 0, distance - nearFocus, farFocus - distance, distance, DAT_1438cb800);
    FUN_14282c460(pass, 1, strength, nearEnabled, farEnabled, useMask);
    FUN_14282c460(pass, 2, -100000000.0f, nearPlane, depthRange, depthProduct);
    FUN_14282c460(pass, 3, DAT_143850cb8, DAT_143850cbc, 1.0f / DAT_143850cb8, 1.0f / DAT_143850cbc);
    if (effect->mode->masked) {
        const Color tint = {
            DAT_146723070.r * DAT_146732d40.r, DAT_146723070.g * DAT_146732d40.g,
            DAT_146723070.b * DAT_146732d40.b, DAT_146723070.a * DAT_146732d40.a
        };
        FUN_14282c460(pass, 4, tint.r, tint.g, tint.b, tint.a);
        FUN_14282c460(pass, 5, DAT_146732d50[0], DAT_146732d50[1], DAT_146732d50[2], 0);
    }
    int32_t height, width;
    FUN_1428cd9a0(effect->textures.entries[1], &width, &height);
    const float pixelWidth = static_cast<float>(width);
    const float pixelHeight = static_cast<float>(height);
    pass = effect->passes.entries[0];
    FUN_14282c4d0(pass);
    FUN_14282c460(pass, 1, 1.0f / pixelWidth, 1.0f / pixelHeight, 0, 0);
    FUN_14282c460(pass, 0, DAT_143850cb8, DAT_143850cbc, 2.0f / (width * DAT_143850cb8), 2.0f / (height * DAT_143850cbc));
    uint32_t kernel = settings >> 3;
    if (!kernel) kernel = 3;
    DAT_146732e50 = static_cast<float>(kernel);
    const uint32_t variant = (DAT_146732e57 ? 47 : 23) - 1 + kernel;
    FUN_1428ce830(effect, 1, DAT_1467220e8->effects[variant], 0, 2);
    Stage* stage = effect->stages.entries[1];
    for (uint32_t i = 0; i < stage->shaders.size; ++i)
        stage->shaders.entries[i]->enabled = false;
    Stage* composite;
    if (effect->mode->masked)
        composite = mode == 2 ? DAT_1467220e8->effects[95] : DAT_1467220e8->effects[87];
    else
        composite = mode == 2 ? DAT_1467220e8->effects[94] : DAT_1467220e8->effects[86];
    effect->stages.SetAt(2, composite);
    return true;
}
}   // namespace f4m_1428d0eb0
