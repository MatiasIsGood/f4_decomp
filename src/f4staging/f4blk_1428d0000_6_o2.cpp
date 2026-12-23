// src/f4staging/f4blk_1428d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428d6320
namespace f4m_1428d6320 {
extern float DAT_14309e188;

// base raised to log(x) times the constant at 0x14309e188.
float FUN_1428d6320(void* unused, float base, float x)
{
    return powf(base, logf(x) * DAT_14309e188);
}
}   // namespace f4m_1428d6320

// @f4 0x1428d6430
namespace f4m_1428d6430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d5270(void*, int);

void* FUN_1428d6430(void* apArg1, int apArg2)
{
    FUN_1428d5270(apArg1, apArg2);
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
}   // namespace f4m_1428d6430

// @f4 0x1428d6490
namespace f4m_1428d6490 {
class ImageSpaceEffectNoise;

bool FUN_1428d6490(const ImageSpaceEffectNoise*)
{
    return true;
}
}   // namespace f4m_1428d6490

// @f4 0x1428d64a0
namespace f4m_1428d64a0 {
// FUN_1428d64a0: returns the byte at +0x370.
// src: reasoned (name unknown)
struct Object_1428d64a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint8_t  value;  // 370

    uint8_t FUN_1428d64a0();
};

uint8_t Object_1428d64a0::FUN_1428d64a0()
{
    return value;
}
}   // namespace f4m_1428d64a0

// @f4 0x1428d64b0
namespace f4m_1428d64b0 {
class ImageSpaceEffectNoise {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectNoise::Shutdown()
{
}
}   // namespace f4m_1428d64b0

// @f4 0x1428d64c0
namespace f4m_1428d64c0 {
float fade(float afArg0)
{

	return ((((afArg0 * 6.0f) - 15.0f) * afArg0) + 10.0f) * ((afArg0 * afArg0) * afArg0);
}
}   // namespace f4m_1428d64c0

// @f4 0x1428d6500
namespace f4m_1428d6500 {
// Combines two values according to the low three bits of a mode word.
float FUN_1428d6500(int mode, float a, float b)
{
    switch (mode & 7) {
    case 0:
        return a + b;
    case 1:
        return a - b;
    case 2:
        return b - a;
    case 3:
        return -a - b;
    case 4:
        return a;
    case 5:
        return -a;
    case 6:
        return b;
    default:
        return -b;
    }
}
}   // namespace f4m_1428d6500

// @f4 0x1428d6570
namespace f4m_1428d6570 {
// Gradient function of improved Perlin noise: picks two of x, y, z from the low four bits of the hash
// and adds them with signs taken from bits 0 and 1. // src: reasoned (Ken Perlin's reference grad())
float FUN_1428d6570(int aiHash, float afX, float afY, float afZ)
{
    int h = aiHash & 15;
    float u = h < 8 ? afX : afY;
    float v = h < 4 ? afY : (h == 12 || h == 14) ? afX : afZ;
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}
}   // namespace f4m_1428d6570

// @f4 0x1428d65c0
namespace f4m_1428d65c0 {
// Linear interpolation from a to b by t.
float lerp(float t, float a, float b)
{
    return (b - a) * t + a;
}
}   // namespace f4m_1428d65c0

// @f4 0x1428d65d0
namespace f4m_1428d65d0 {
// Does nothing (an empty override or callback).
void FUN_1428d65d0()
{
}
}   // namespace f4m_1428d65d0

// @f4 0x1428d65e0
namespace f4m_1428d65e0 {
struct ImageSpaceTexture;
struct BSDynamicTriShape;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1461e0900; // the renderer
extern ImageSpaceTexture DAT_1438cbab0; // Blur1Tex
extern ImageSpaceTexture DAT_1438cbad8; // Blur2Tex
extern void* DAT_14309e1a8[]; // ImageSpaceEffectHUDGlass vtable

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateAligned(size_t size, uint32_t alignment)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, alignment, true);
}

// NiTArray<ImageSpaceTexture*>: the element setter is inline.
struct ImageSpaceTextureArray
{
    void* vtable;
    ImageSpaceTexture** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    void SetAt(uint32_t index, ImageSpaceTexture* element)
    {
        if (index >= m_usSize) {
            m_usSize = static_cast<uint16_t>(index + 1);
            if (element)
                ++m_usESize;
        } else if (element && !m_pBase[index]) {
            ++m_usESize;
        }
        m_pBase[index] = element;
    }
};

struct ImageSpaceEffectHUDGlass
{
    void** vtable;
    uint8_t effectData[0x38];
    ImageSpaceTextureArray textures;
    uint8_t effectState[0x50];
    bool bIsActive;
    uint8_t unkA9[7];
    bool bClearMode;
    uint32_t uiCurrentGeometry;
    BSDynamicTriShape* pGeometry[5];
    BSDynamicTriShape* pClearGeometry[5];
    const void* pUIShaderFXInfoArray;
    bool UsedQuads;
};

void FUN_1428ce0b0(ImageSpaceEffectHUDGlass* effect);
void FUN_142805d00(ImageSpaceTextureArray* textures, uint32_t size);
void FUN_1428cd920(ImageSpaceTexture* texture, uint32_t format);
void FUN_1428ce7e0(ImageSpaceEffectHUDGlass* effect, int32_t count);
BSDynamicTriShape* FUN_141bc3230(void* memory, uint64_t vertexDesc, uint32_t vertexCount, uint32_t triangleCount, uint32_t dataSize);
void* FUN_141d0c740(void* renderer, uint64_t vertexDesc, uint32_t vertexCount);
void FUN_141bb15e0(BSDynamicTriShape* shape, void* rendererData);

inline BSDynamicTriShape* CreateQuadGeometry(uint64_t vertexDesc)
{
    void* memory = AllocateAligned(0x1b0, 0x10);
    BSDynamicTriShape* shape = memory ? FUN_141bc3230(memory, vertexDesc, 0x400, 0x200, 0x3000) : 0;
    return shape;
}

// Builds the HUD glass effect: two blur textures and five pairs of dynamic quad shapes.
ImageSpaceEffectHUDGlass* FUN_1428d65e0(ImageSpaceEffectHUDGlass* effect)
{
    FUN_1428ce0b0(effect);
    effect->vtable = DAT_14309e1a8;
    effect->pUIShaderFXInfoArray = 0;
    effect->UsedQuads = false;

    FUN_142805d00(&effect->textures, 4);
    FUN_1428cd920(&DAT_1438cbab0, 0x18);
    FUN_1428cd920(&DAT_1438cbad8, 0x19);
    effect->textures.SetAt(2, &DAT_1438cbab0);
    effect->textures.SetAt(3, &DAT_1438cbad8);
    FUN_1428ce7e0(effect, 8);

    const uint64_t vertexDesc = 0x840000002000030ull;
    for (size_t index = 0; index < 5; ++index) {
        effect->pGeometry[index] = CreateQuadGeometry(vertexDesc);
        FUN_141bb15e0(effect->pGeometry[index], FUN_141d0c740(&DAT_1461e0900, vertexDesc, 0x400));
        effect->pClearGeometry[index] = CreateQuadGeometry(vertexDesc);
        FUN_141bb15e0(effect->pClearGeometry[index], FUN_141d0c740(&DAT_1461e0900, vertexDesc, 0x400));
    }

    effect->bIsActive = false;
    effect->bClearMode = false;
    effect->uiCurrentGeometry = 0;
    return effect;
}
}   // namespace f4m_1428d65e0

// @f4 0x1428d6810
namespace f4m_1428d6810 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    uint8_t pad38[0x2];
    unsigned short m3a; // +0x3a
    unsigned short m3c; // +0x3c
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_14309e1a8[];
void FUN_1428ce190(void*);

void FUN_1428d6810(Object* apArg1)
{
    apArg1->m0 = DAT_14309e1a8;
    int cur = 0;
    do
    {
        if ((*(void**)((uint8_t*)apArg1->m30 + (((unsigned __int64)(unsigned int)cur) * 8))) != 0)
        {
            Object2* sub = (Object2*)(*(void**)((uint8_t*)apArg1->m30 + (((unsigned __int64)(unsigned int)cur) * 8)));
            sub->vf0(1);
            if ((unsigned int)cur >= (unsigned int)apArg1->m3a)
            {
                apArg1->m3a = cur + 1;
            }
            else
            {
                if ((*(void**)((uint8_t*)apArg1->m30 + (((unsigned __int64)(unsigned int)cur) * 8))) != 0)
                {
                    apArg1->m3c += 0xffff;
                }
            }
            (*(void**)((uint8_t*)apArg1->m30 + (((unsigned __int64)(unsigned int)cur) * 8))) = 0;
        }
        cur = cur + 1;
    } while ((cur) < 8);
    FUN_1428ce190(apArg1);
}
}   // namespace f4m_1428d6810

// @f4 0x1428d68c0
namespace f4m_1428d68c0 {
// MemoryManager instance storage  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_141b0efd0(unsigned char* buffer, __int64 size, unsigned int flags, bool clear);
// ImageSpaceShaderParam constructor  // src: PDB 1.10.155
extern void* FUN_14282c200(void* block);
// ImageSpaceShaderParam::SetBlurClearMode  // src: PDB 1.10.155
extern void FUN_14282c4d0(void* param);
// ImageSpaceShaderParam::ResizeConstantGroup  // src: PDB 1.10.155
extern void FUN_1401e0c80(void* param, unsigned int vertexSize, unsigned int pixelSize);
// ImageSpaceEffect::SetEffect  // src: PDB 1.10.155
extern void FUN_1428ce830(void* self, unsigned int index, void* effect, void* param, unsigned int destTarget);
// ImageSpaceEffect::SetEffectInputs  // src: PDB 1.10.155
extern void FUN_1428cedd0(void* self, unsigned int index, unsigned int input, unsigned int filter);
extern void FUN_1428cee80(void* self, unsigned int index, unsigned int input1, unsigned int input2, unsigned int filter1, unsigned int filter2);

struct ImageSpaceEffect;
struct ImageSpaceShaderParam;

// NiTArray<ImageSpaceEffect *>  // src: PDB 1.10.155
struct EffectArray {
    void* vftable;              // 0x00
    ImageSpaceEffect** m_pBase; // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// NiTArray<ImageSpaceEffectParam *>  // src: PDB 1.10.155
struct ParamArray {
    void* vftable;  // 0x00
    void** m_pBase; // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect {
    void* vftable;             // 0x00
    char pad[0x08];            // 0x08
    EffectArray pEffectList;   // 0x10
    ParamArray pEffectParamList; // 0x28
    ParamArray pTextures;      // 0x40
    char tail[0x58];           // 0x58
};

// Constant group state following an effect's texture array  // src: PDB 1.10.155
struct EffectConstants {
    char pad0[0x1c0];        // 0x000
    unsigned char bClear;    // 0x1c0
    char pad1[0x2f];         // 0x1c1
    unsigned int uiVSize;    // 0x1f0
    char pad2[0x14];         // 0x1f4
    unsigned int uiPSize;    // 0x208
};

// ImageSpaceManager  // src: PDB 1.10.155
struct ImageSpaceManager {
    char pad0[0x10];          // 0x00
    EffectArray pEffectList;  // 0x10
    char tail[0x100];         // 0x28
};

// ImageSpaceEffectHUDGlass  // src: PDB 1.10.155
struct ImageSpaceEffectHUDGlass {
    char pad0[0x28];              // 0x00
    ParamArray pEffectParamList;  // 0x28
    char tail[0x100];             // 0x40

    ImageSpaceShaderParam* SetupHelper(ImageSpaceManager* apManager, unsigned int auiIndex,
        unsigned int auiEffectIndex, unsigned int auiDestTarget,
        unsigned int auiInputTarget1, unsigned int auiInputTarget2);
};

// ImageSpaceEffectHUDGlass::SetupHelper  // src: PC_PDB_2019 0x1428d68c0
ImageSpaceShaderParam* ImageSpaceEffectHUDGlass::SetupHelper(
    ImageSpaceManager* apManager,
    unsigned int auiIndex,
    unsigned int auiEffectIndex,
    unsigned int auiDestTarget,
    unsigned int auiInputTarget1,
    unsigned int auiInputTarget2)
{
    if (DAT_1438cce00 != 2u)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* block = FUN_141b0efd0(DAT_1438cc980, 0x90, 0, false);
    void*** pTextureBases = nullptr;
    ImageSpaceShaderParam* param;
    if (block != nullptr)
        param = (ImageSpaceShaderParam*)FUN_14282c200(block);
    else
        param = nullptr;
    FUN_14282c4d0(param);

    ImageSpaceEffect* effect = apManager->pEffectList.m_pBase[auiEffectIndex];
    if (effect != nullptr)
        pTextureBases = &effect[-2].pTextures.m_pBase;

    unsigned int vertexSize = ((EffectConstants*)pTextureBases)->uiVSize - 1u;
    unsigned int pixelSize = ((EffectConstants*)pTextureBases)->uiPSize;
    ((EffectConstants*)pTextureBases)->bClear = 0;
    FUN_1401e0c80(param, vertexSize, pixelSize);

    if (auiIndex >= this->pEffectParamList.m_usSize) {
        this->pEffectParamList.m_usSize = (unsigned short)(auiIndex + 1u);
        if (param != nullptr)
            ++this->pEffectParamList.m_usESize;
    } else {
        if (param != nullptr) {
            if (this->pEffectParamList.m_pBase[auiIndex] == nullptr)
                ++this->pEffectParamList.m_usESize;
        } else if (this->pEffectParamList.m_pBase[auiIndex] != nullptr) {
            --this->pEffectParamList.m_usESize;
        }
    }
    this->pEffectParamList.m_pBase[auiIndex] = param;
    FUN_1428ce830(this, auiIndex, (void*)(pTextureBases + 35), param, auiDestTarget);

    if (auiInputTarget1 != 0xffffffffu) {
        if (auiInputTarget2 == 0xffffffffu)
            FUN_1428cedd0(this, auiIndex, auiInputTarget1, 1u);
        else
            FUN_1428cee80(this, auiIndex, auiInputTarget1, auiInputTarget2, 1u, 1u);
    }
    return param;
}
}   // namespace f4m_1428d68c0

// @f4 0x1428d6a30
namespace f4m_1428d6a30 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern unsigned char DAT_1438c9640[];
void* FUN_142805d00(void*, int);
void FUN_14282c4a0(void*, int, void*, int);
void* FUN_1428ce7e0(void*, int);
void* FUN_1428d68c0(void*, void*, int, int, int, int, int);

void FUN_1428d6a30(Object* apArg1, void* apArg2)
{
    FUN_1428ce7e0(apArg1, 8);
    FUN_142805d00(&apArg1->m40, 4);
    FUN_1428d68c0(apArg1, apArg2, 0, 0x9d, 0, 1, -1);
    void* result4 = FUN_1428d68c0(apArg1, apArg2, 0 + 1, 0 + 0x66, 2, 0, -1);
    FUN_1428d68c0(apArg1, apArg2, 0 + 2, 0x9e, 3, 2, -1);
    FUN_1428d68c0(apArg1, apArg2, 0 + 3, 0x9f, 2, 3, -1);
    FUN_1428d68c0(apArg1, apArg2, 0 + 4, 0x9c, 1, 0, 2);
    FUN_1428d68c0(apArg1, apArg2, 0 + 5, 0 + 0x48, 0, 1, -1);
    FUN_1428d68c0(apArg1, apArg2, 0 + 7, 0xce, 0, -1, -1);
    FUN_14282c4a0(result4, 0 + 2, DAT_1438c9640, 0 + 0x40);
}
}   // namespace f4m_1428d6a30

// @f4 0x1428d6bc0
namespace f4m_1428d6bc0 {
// ImageSpaceEffectHUDGlass::Render  // src: PDB 1.10.155

extern "C" const char DAT_14309e280[];    // "HUDGlass Clear"
extern "C" void* DAT_1461ddc68;           // BSGraphics::pDefaultContext  // src: CommonLibF4
extern "C" unsigned char DAT_1461e0900[]; // BSGraphics::gRenderer  // src: PDB 1.10.155
extern "C" unsigned DAT_1467347b4;        // _tls_index  // src: PDB 1.10.155

namespace BSGraphics
{
enum RasterStateCullMode : int
{
    RASTER_STATE_CULL_MODE_NONE = 0,
    RASTER_STATE_CULL_MODE_BACK = 1,
    RASTER_STATE_CULL_MODE_FRONT = 2,
};

struct RendererShadowState
{
    int uiDirty;                                          // 0x00
    char pad_0004[0x10];                                  // 0x04
    int uiPSTextureDirty;                                 // 0x14
    char pad_0018[0xA4];                                  // 0x18
    BSGraphics::RasterStateCullMode eRasterStateCullMode; // 0xBC
    char pad_00C0[0x320];                                 // 0xC0
    void* pPSTexture[16];                                 // 0x3E0
};

struct Context
{
    char pad_0000[0x1B70];
    RendererShadowState ShadowState;                      // 0x1B70
};
}

extern "C" __declspec(thread) BSGraphics::Context* DAT_146a8cb20; // BSGraphics::pCurrentContext  // src: PDB 1.10.155

struct BSDynamicTriShape;
struct ImageSpaceEffectParam;

struct ImageSpaceManager
{
    char pad_0000[0x30];
    BSDynamicTriShape* spScreenTriShapeColors;            // 0x30
};
extern "C" ImageSpaceManager* DAT_1467220e8;

struct ImageSpaceEffect
{
    virtual ~ImageSpaceEffect();                          // slot 0
    virtual void Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam); // slot 1
    virtual void Dispatch();                              // slot 2
    virtual void Setup();                                 // slot 3
    virtual void Shutdown();                              // slot 4
    virtual void BorrowTextures();                        // slot 5
    virtual void ReturnTextures();                        // slot 6
    virtual void UpdateComputeShaderParam();              // slot 7
    virtual bool IsActive();                              // slot 8
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam); // slot 9
    virtual bool SetRenderStates();                       // slot 10
    virtual bool RestoreRenderStates();                   // slot 11

    bool bIsActive;                                       // 0x08
    bool bParamsChanged;                                  // 0x09
    char pad_000A[6];                                     // 0x0A
    void* pEffectList_vtbl;                               // 0x10
    ImageSpaceEffect** pEffectList_base;                  // 0x18
    char pad_0020[0x10];                                  // 0x20
    ImageSpaceEffectParam** pEffectParamList_base;        // 0x30
    char pad_0038[0x78];                                  // 0x38
};

struct ImageSpaceEffectHUDGlass : ImageSpaceEffect
{
    bool bClearMode;                                      // 0xB0
    unsigned int uiCurrentGeoemtry;                       // 0xB4
    BSDynamicTriShape* pGeometry[5];                      // 0xB8
    BSDynamicTriShape* pClearGeometry[5];                 // 0xE0

    // src: PDB 1.10.155
    void Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// BSGraphics::Renderer::PushDebugMarker  // src: PDB 1.10.155
extern "C" void FUN_141d0a870(void* apRenderer, const char* apText);

// BSGraphics::Renderer::PopDebugMarker  // src: PDB 1.10.155
extern "C" void FUN_141d0a880(void* apRenderer);

// ImageSpaceEffect::ApplyEffectTextures  // src: PDB 1.10.155
extern "C" void FUN_1428ce670(ImageSpaceEffect* apEffect, unsigned int auiStage);

// ImageSpaceEffectHUDGlass::UpdateGeometry  // src: PDB 1.10.155
extern "C" bool FUN_1428d6ff0(ImageSpaceEffectHUDGlass* apThis, BSDynamicTriShape* apGeometry);

// src: PDB 1.10.155
void ImageSpaceEffectHUDGlass::Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    if (this->bClearMode)
    {
        if (++this->uiCurrentGeoemtry == 5)
            this->uiCurrentGeoemtry = 0;
    }

    BSDynamicTriShape* shape = this->bClearMode ? this->pClearGeometry[this->uiCurrentGeoemtry] : this->pGeometry[this->uiCurrentGeoemtry];
    if (!FUN_1428d6ff0(this, shape))
    {
        shape = DAT_1467220e8->spScreenTriShapeColors;
    }

    if (this->bClearMode)
    {
        FUN_141d0a870(DAT_1461e0900, DAT_14309e280);
        FUN_1428ce670(this, 7);

        for (int i = 0; i < 15; ++i)
        {
            BSGraphics::RendererShadowState* shadowState;
            if (DAT_146a8cb20 != nullptr)
                shadowState = &DAT_146a8cb20->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)DAT_1461ddc68)->ShadowState;

            if (shadowState->pPSTexture[i] != nullptr)
            {
                shadowState->pPSTexture[i] = nullptr;
                shadowState->uiPSTextureDirty |= (1 << i);
            }
        }

        ImageSpaceEffect* effect = this->pEffectList_base[7];
        BSGraphics::RendererShadowState* shadowState;
        if (DAT_146a8cb20 != nullptr)
            shadowState = &DAT_146a8cb20->ShadowState;
        else
            shadowState = &((BSGraphics::Context*)DAT_1461ddc68)->ShadowState;

        if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_NONE)
        {
            shadowState->uiDirty |= 8;
            shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_NONE;
        }

        effect->Render(shape, this->pEffectParamList_base[7]);

        if (DAT_146a8cb20 != nullptr)
            shadowState = &DAT_146a8cb20->ShadowState;
        else
            shadowState = &((BSGraphics::Context*)DAT_1461ddc68)->ShadowState;

        if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_BACK)
        {
            shadowState->uiDirty |= 8;
            shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_BACK;
        }

        FUN_141d0a880(DAT_1461e0900);
    }
    else
    {
        this->UpdateParams(apParam);

        for (int i = 0; i < 5; ++i)
        {
            FUN_1428ce670(this, i);

            ImageSpaceEffect* effect = this->pEffectList_base[i];

            BSGraphics::RendererShadowState* shadowState;
            if (DAT_146a8cb20 != nullptr)
                shadowState = &DAT_146a8cb20->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)DAT_1461ddc68)->ShadowState;

            if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_NONE)
            {
                shadowState->uiDirty |= 8;
                shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_NONE;
            }

            BSDynamicTriShape* renderGeo = shape;
            if (i == 1)
            {
                renderGeo = apGeometry;
            }
            else if ((unsigned int)(i - 2) <= 1 && shape != apGeometry)
            {
                renderGeo = this->pClearGeometry[this->uiCurrentGeoemtry];
            }

            effect->Render(renderGeo, this->pEffectParamList_base[i]);

            if (DAT_146a8cb20 != nullptr)
                shadowState = &DAT_146a8cb20->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)DAT_1461ddc68)->ShadowState;

            if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_BACK)
            {
                shadowState->uiDirty |= 8;
                shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_BACK;
            }
        }
    }
}
}   // namespace f4m_1428d6bc0

// @f4 0x1428d6e60
namespace f4m_1428d6e60 {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    void GetDimensions(int& aiWidth, int& aiHeight) const;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam;

extern float DAT_143850cb8;   // dynamic resolution width scale
extern float DAT_143850cbc;   // dynamic resolution height scale

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectHUDGlass {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

extern float DAT_1467334a0;   // fSrcWidth
extern float DAT_1467334a4;   // fSrcHeight

// src: PC_PDB_2019 0x1428d6e60
bool ImageSpaceEffectHUDGlass::UpdateParams(ImageSpaceEffectParam* apParam)
{
    const float fOne = 1.0f;
    const float fZero = 0.0f;
    int iwidth;
    int iheight;
    pTextures[1]->GetDimensions(iwidth, iheight);
    DAT_1467334a0 = fOne / static_cast<float>(iwidth);
    DAT_1467334a4 = fOne / static_cast<float>(iheight);
    ImageSpaceShaderParam* param = pShaderParams[1];
    param->SetPixelConstant(1, DAT_1467334a0, DAT_1467334a4, fZero, fZero);
    param->SetPixelConstant(0, DAT_143850cb8, DAT_143850cbc, 2.0f / (static_cast<float>(iwidth) * DAT_143850cb8),
                            2.0f / (static_cast<float>(iheight) * DAT_143850cbc));

    pTextures[2]->GetDimensions(iwidth, iheight);
    const float fWidth = static_cast<float>(iwidth);
    const float fHeight = static_cast<float>(iheight);
    pShaderParams[3]->SetPixelConstant(0, fOne / fWidth, fOne / fHeight, fZero, fZero);
    pShaderParams[2]->SetPixelConstant(0, fOne / fWidth, fOne / fHeight, fZero, fZero);
    return false;
}
}   // namespace f4m_1428d6e60

// @f4 0x1428d6ff0
namespace f4m_1428d6ff0 {
struct ScreenElement {
  float bounds[4];
  float parameters[8];
  float red, green, blue, alpha;
  unsigned mode, flags;
  unsigned trailing[2];
  static unsigned channel(float value) {
    return static_cast<unsigned>(value * 255.0f);
  }
  static unsigned byteValue(float value) {
    return static_cast<unsigned char>(channel(value));
  }
  static unsigned finishColor(unsigned ab, unsigned g, unsigned r) {
    return (((ab << 8) | g) << 8) | r;
  }
  unsigned packedColor() const {
    return hasAlpha() ? finishColor(((channel(alpha) << 8) | byteValue(blue)),
                                    byteValue(green), byteValue(red))
                      : finishColor((0xffffff00u | channel(blue)),
                                    byteValue(green), byteValue(red));
  }

  bool hasAlpha() const { return ((flags >> 3) & 1) != 0; }
};

struct ScreenElements {
  ScreenElement *data;
  unsigned capacity;
  unsigned allocatorState;
  unsigned size;
};

struct HUDGlassPass {
  char passState[0xb0];
  bool enlarged;
  char renderState[0x57];
  ScreenElements *elements;
  bool active;
};

struct QuadBuffer {
  char geometry[0x160];
  unsigned triangleCount;
  char drawState[0x10];
  unsigned firstTriangle;
};

struct QuadVertex {
  unsigned short x, y, z, w;
  unsigned color;
  void set(unsigned short horizontal, unsigned short vertical,
           unsigned short scale, unsigned rgba) {
    x = horizontal;
    y = vertical;
    z = 0;
    w = scale;
    color = rgba;
  }
};

extern bool DAT_1438cbb08, DAT_1438cbb48;
extern float DAT_1438cbb38, DAT_1467334a0, DAT_1467334a4;
extern const __m128 DAT_14309e210, DAT_142cebca0, DAT_14309e220;
extern QuadVertex *FUN_141bc3430(QuadBuffer *);
extern void FUN_141bc3490(QuadBuffer *);
extern unsigned short FUN_1403aa990(float);

bool FUN_1428d6ff0(HUDGlassPass *pass, QuadBuffer *buffer) {
  pass->active = false;
  ScreenElements *elements = pass->elements;
  if (elements && elements->size && DAT_1438cbb08) {
    pass->active = true;
    float scale = pass->enlarged ? 2.0f : 1.0f;
    unsigned count = elements->size;
    scale *= DAT_1438cbb38;
    __declspec(align(16)) float expansion[4] = {
        -(DAT_1467334a0 * scale), DAT_1467334a0 * scale,
        -(DAT_1467334a4 * scale), DAT_1467334a4 * scale};
    __m128 offset = _mm_load_ps(expansion);
    if (count > 256)
      count = 256;
    if (DAT_1438cbb48)
      DAT_1438cbb48 = elements->size > 256 ? false : DAT_1438cbb48;
    __m128 bounds[256];
    for (unsigned i = 0; i < count; ++i)
      bounds[i] = _mm_add_ps(_mm_loadu_ps(elements->data[i].bounds), offset);

    buffer->triangleCount = count * 2 < 2 ? 2 : count * 2;
    QuadVertex *vertices = FUN_141bc3430(buffer);
    if (vertices) {
      unsigned one = FUN_1403aa990(1.0f);
      for (unsigned i = 0; i < count; ++i) {
        __m128 clip = _mm_mul_ps(
            _mm_add_ps(_mm_mul_ps(DAT_14309e210, bounds[i]), DAT_142cebca0),
            DAT_14309e220);
        unsigned short left = FUN_1403aa990(clip.m128_f32[0]);
        unsigned short right = FUN_1403aa990(clip.m128_f32[1]);
        unsigned short top = FUN_1403aa990(clip.m128_f32[2]);
        unsigned short bottom = FUN_1403aa990(clip.m128_f32[3]);
        const ScreenElement &element = pass->elements->data[i];
        unsigned color = element.packedColor();
        vertices->set(left, bottom, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(left, top, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(right, top, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(right, bottom, static_cast<unsigned short>(one), color);
        ++vertices;
      }
      FUN_141bc3490(buffer);
      buffer->firstTriangle = 0;
    }
  }
  return pass->active;
}
}   // namespace f4m_1428d6ff0
