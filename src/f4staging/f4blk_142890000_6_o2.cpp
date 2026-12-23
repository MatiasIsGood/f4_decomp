// src/f4staging/f4blk_142890000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142896320
namespace f4m_142896320 {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture;

// ImageSpaceTexture members (bound in the shared symbol map)
void FUN_1428cdab0(ImageSpaceTexture* texture, int aiMode);
int FUN_1428cda60(ImageSpaceTexture* texture);

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam;

// A render target's description in the render-target manager (32 bytes).  Reasoned layout.
struct RenderTargetProperties {
    unsigned int uiWidth;
    unsigned int uiHeight;
    uint8_t unk08[0x20 - 0x08];
};

extern RenderTargetProperties DAT_14384fd30[];      // BSGraphics::RenderTargetManager render targets
extern float DAT_143850cb8;                         // dynamic resolution width scale
extern float DAT_143850cbc;                         // dynamic resolution height scale
extern float DAT_146732e38;
extern float DAT_146732e3c;
extern float DAT_146732e40;
extern bool DAT_146732e44;
extern float DAT_1438ca428;
extern float DAT_1438ca42c;
extern float DAT_1438ca430;
extern float DAT_1438ca440;
extern float DAT_1438ca458;
extern float DAT_1438ca470;
extern float DAT_1438ca488;
extern float DAT_1438ca4a0;
extern float DAT_1438ca4b8;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectPipboyScreen {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

// src: PC_PDB_2019 0x142896320
bool ImageSpaceEffectPipboyScreen::UpdateParams(ImageSpaceEffectParam* apParam)
{
    FUN_1428cdab0(pTextures[1], 1);
    ImageSpaceShaderParam* param = pShaderParams[0];
    param->SetPixelConstant(1, DAT_146732e38, DAT_1438ca428, DAT_146732e3c, DAT_1438ca42c);
    param->SetPixelConstant(2, DAT_146732e40, DAT_1438ca430, 0.0f, 0.0f);
    const int iTarget = FUN_1428cda60(pTextures[0]);
    param->SetPixelConstant(0,
                            1.0f / static_cast<float>(static_cast<unsigned int>(static_cast<float>(DAT_14384fd30[iTarget].uiWidth) * DAT_143850cb8)),
                            1.0f / static_cast<float>(static_cast<unsigned int>(static_cast<float>(DAT_14384fd30[iTarget].uiHeight) * DAT_143850cbc)),
                            0.0f, 0.0f);
    if (DAT_146732e44) {
        param->SetPixelConstant(3, DAT_1438ca488, DAT_1438ca4a0, DAT_1438ca4b8, 0.0f);
    } else {
        param->SetPixelConstant(3, DAT_1438ca440, DAT_1438ca458, DAT_1438ca470, 0.0f);
    }
    return true;
}
}   // namespace f4m_142896320

// @f4 0x1428964b0
namespace f4m_1428964b0 {
class ImageSpaceEffectPipboyScreen {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectPipboyScreen::ReturnTextures()
{
}
}   // namespace f4m_1428964b0

// @f4 0x1428964c0
namespace f4m_1428964c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428964c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428964c0

// @f4 0x1428964d0
namespace f4m_1428964d0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428964d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428964d0

// @f4 0x142896560
namespace f4m_142896560 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142896560(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142896560

// @f4 0x142896580
namespace f4m_142896580 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142896580(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142896580

// @f4 0x1428965b0
namespace f4m_1428965b0 {
struct ImageSpaceEffectPipboyScreen;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_142895eb0(ImageSpaceEffectPipboyScreen* effect);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

ImageSpaceEffectPipboyScreen* FUN_1428965b0(ImageSpaceEffectPipboyScreen* effect, uint32_t deletionFlags)
{
    FUN_142895eb0(effect);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, effect, false);
    }
    return effect;
}
}   // namespace f4m_1428965b0

// @f4 0x142896610
namespace f4m_142896610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428cd910(void*, int);

void* FUN_142896610(void* apArg1, int apArg2)
{
    FUN_1428cd910(apArg1, apArg2);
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
}   // namespace f4m_142896610

// @f4 0x142896670
namespace f4m_142896670 {
// mov eax, dword ptr [rip -> DAT_146732e48]. // src: reasoned name

extern "C" { extern int DAT_146732e48; }

int FUN_142896670(void)
{
    return DAT_146732e48;
}
}   // namespace f4m_142896670

// @f4 0x142896680
namespace f4m_142896680 {
// Creates the renderer's colour, depth and cube render targets at start-up.

struct ColorTarget {
    unsigned width;
    unsigned height;
    unsigned format;
    unsigned multiSample;
    unsigned char copyable;
    unsigned char unorderedAccess;
    unsigned char mipGeneration;
    unsigned char unk13;
    int mipLevel;
    unsigned parentTarget;
    bool dynamicResolution;
    ColorTarget(unsigned w, unsigned h, unsigned fmt, unsigned char a, unsigned char b, unsigned char c,
                unsigned char e, int mip, unsigned parent, bool dynamic)
        : width(w), height(h), format(fmt), multiSample(0), copyable(a), unorderedAccess(b), mipGeneration(c),
          unk13(e), mipLevel(mip), parentTarget(parent), dynamicResolution(dynamic) {}
    void Create(unsigned slot, unsigned char mode = 1);
};

struct DepthTarget {
    unsigned width;
    unsigned height;
    unsigned arraySize;
    unsigned format;
    unsigned multiSample;
    unsigned char stencil;
    unsigned char unk15;
    unsigned char use16bit;
    unsigned char unk17;
    DepthTarget(unsigned w, unsigned h, unsigned fmt, unsigned char a, unsigned char b, unsigned char c,
                unsigned char e)
        : width(w), height(h), arraySize(1), format(fmt), multiSample(0), stencil(a), unk15(b), use16bit(c),
          unk17(e) {}
    void Create(unsigned slot, unsigned char mode = 1);
};

struct CubeTarget {
    unsigned width;
    unsigned height;
    unsigned format;
    unsigned multiSample;
    bool mipGeneration;
    int unk14;
    int unk18;
    int unk1C;
    unsigned unk20;
    CubeTarget(unsigned w, unsigned h, unsigned fmt)
        : width(w), height(h), format(fmt), multiSample(0), mipGeneration(false), unk14(-1), unk18(-1), unk1C(-1),
          unk20(0) {}
};

struct TargetManager;
struct RenderSettings;
extern RenderSettings DAT_1438c9838;
extern TargetManager DAT_14384fd30;
extern unsigned DAT_146541f68, DAT_146541f6c, DAT_146732e48;
extern unsigned DAT_1438ca548, DAT_1438ca54c, DAT_1438ca550, DAT_1438ca554;
extern unsigned DAT_1430953b0, DAT_1438ca508, DAT_1438ca520, DAT_1438ca538, DAT_1438c99a8;
extern bool DAT_146721bc6, DAT_146721bc7, DAT_1438c9410, DAT_1438c9ef0;
extern const float DAT_142c67568;
void FUN_1428cda90(RenderSettings*);
void FUN_141d30e90(TargetManager*, unsigned, const ColorTarget*, unsigned char);
void FUN_141d310c0(TargetManager*, unsigned, const DepthTarget*, unsigned char);
void FUN_141d312d0(TargetManager*, unsigned, const CubeTarget*, unsigned char);
void FUN_1428785a0(unsigned*, unsigned*);
inline void ColorTarget::Create(unsigned slot, unsigned char mode) { FUN_141d30e90(&DAT_14384fd30, slot, this, mode); }
inline void DepthTarget::Create(unsigned slot, unsigned char mode) { FUN_141d310c0(&DAT_14384fd30, slot, this, mode); }

void FUN_142896680() {
    FUN_1428cda90(&DAT_1438c9838);
    unsigned width = DAT_146541f68;
    unsigned height = DAT_146541f6c;
    {
        ColorTarget t(width, height, 26, 0, 0, 0, 0, -1, 0, true);
        t.Create(14);
        t.Create(13, 0);
        t.unorderedAccess = 1;
        t.Create(2);
        t.copyable = 0;
        t.Create(1);
        t.dynamicResolution = false;
        DepthTarget d(width, height, 0, 1, 0, 1, 0);
        d.Create(4, 0);
        d.unk15 = 1;
        d.Create(1);
    }
    {
        ColorTarget t(width, height, 10, 0, 0, 0, 0, -1, 0, false);
        t.Create(84);
        t.Create(85);
    }
    {
        ColorTarget t(width >> 1ull, height >> 1ull, 29, 0, 0, 0, 0, -1, 0, false);
        ColorTarget n(width >> 1ull, height >> 1ull, 34, 0, 0, 0, 0, -1, 0, false);
        ColorTarget s(width >> 1ull, height >> 1ull, 41, 0, 0, 0, 0, -1, 0, false);
        DepthTarget d(width >> 1ull, height >> 1ull, 0, 1, 0, 1, 0);
        t.Create(5);
        t.Create(6, 0);
        t.Create(7);
        n.Create(4);
        d.Create(2, 0);
        s.Create(8);
    }
    {
        bool wide = !((float)height / (float)width >= DAT_142c67568);
        ColorTarget t(wide ? DAT_1438ca550 : DAT_1438ca548, wide ? DAT_1438ca554 : DAT_1438ca54c, 28, 0, 0, 0, 1, -1,
                      0, false);
        t.Create(3);
    }
    {
        ColorTarget t(128, 102, 87, 0, 0, 0, 1, -1, 0, false);
        t.Create(99, 2);
    }
    {
        ColorTarget t(width / 4, height / 4, 26, 0, 1, 0, 0, -1, 0, false);
        t.Create(68);
        t.Create(69);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(15);
        t.Create(62);
        t.Create(63);
    }
    {
        ColorTarget t(1024, 1024, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(64);
    }
    {
        ColorTarget t(width, height, 35, 0, 0, 0, 0, -1, 0, true);
        t.Create(27);
        t.Create(28, 0);
    }
    {
        ColorTarget t(width, height, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(26);
        if (DAT_146721bc6)
            t.Create(31);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(30);
        t.dynamicResolution = false;
        t.unorderedAccess = 1;
        t.Create(37);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(58);
        t.Create(59);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(39);
    }
    {
        ColorTarget t(width, height, 34, 0, 0, 0, 0, -1, 0, true);
        t.Create(32);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(19);
    }
    {
        ColorTarget t(width / 2, height / 2, 61, 0, 0, 0, 1, -1, 0, true);
        t.Create(20);
    }
    {
        ColorTarget t(width / 2, height / 2, 35, 0, 0, 0, 0, -1, 0, true);
        t.Create(21, 0);
    }
    {
        ColorTarget t(width, height, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(22, 0);
    }
    {
        ColorTarget t(width / 2, height / 2, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(23, 0);
    }
    {
        DepthTarget d(width / 2, height / 2, 0, 1, 0, 1, 0);
        d.Create(11, 0);
    }
    {
        ColorTarget t(512, 512, 61, 0, 0, 0, 0, -1, 0, true);
        t.Create(86, 0);
    }
    {
        DepthTarget d(512, 512, 0, 1, 0, 0, 1);
        d.Create(8);
    }
    {
        ColorTarget t(width / 4, height / 4, 24, 0, 1, 0, 0, -1, 0, false);
        t.Create(24);
        t.Create(25);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(38, 0);
    }
    {
        ColorTarget t(width, height, 41, 0, 1, 1, 0, -1, 0, false);
        t.Create(40);
    }
    {
        unsigned smaller = DAT_146541f68 <= DAT_146541f6c ? DAT_146541f68 : DAT_146541f6c;
        unsigned levels = 0;
        while (smaller >= (1u << levels))
            ++levels;
        DAT_146732e48 = levels > 5 ? 5 : levels;
        for (unsigned i = 0; i < DAT_146732e48; ++i) {
            unsigned h = height >> i;
            unsigned w = width >> i;
            if (!h || !w) {
                DAT_146732e48 = i;
                break;
            }
            ColorTarget t(w, h, 41, 0, 1, 0, 0, -1, 0, false);
            t.mipLevel = (int)i;
            t.parentTarget = 40;
            t.Create(41 + i);
        }
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(52);
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(53);
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(54);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(55);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(56);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(57, 0);
    }
    {
        ColorTarget t(DAT_1430953b0, 1, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(65, 0);
    }
    {
        ColorTarget t(DAT_1438ca508, DAT_1438ca520, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(60);
        t.Create(61);
    }
    {
        DepthTarget d(DAT_1438ca508, DAT_1438ca520, 0, 1, 0, 1, 1);
        d.Create(3, 0);
    }
    {
        ColorTarget t(1024, 1024, 28, 0, 0, 1, 0, -1, 0, true);
        t.Create(16, 2);
        t.Create(17, 2);
        t.Create(18, 2);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(29);
    }
    {
        ColorTarget t(width, height, 26, 0, 0, 0, 0, -1, 0, true);
        t.Create(33);
        if (DAT_146721bc7)
            t.Create(34);
        if (DAT_1438c9410) {
            t.unorderedAccess = 1;
            t.dynamicResolution = false;
            t.Create(35);
            if (DAT_146721bc7)
                t.Create(36);
        }
    }
    {
        DepthTarget d(DAT_1438ca538, DAT_1438ca538, 0, 1, 1, 0, 1);
        d.Create(5);
        d.arraySize = DAT_1438c99a8;
        d.Create(6);
    }
    {
        ColorTarget t(512, 512, 10, 0, 0, 0, 0, -1, 0, true);
        t.Create(10);
        t.Create(11);
    }
    {
        CubeTarget c(512, 512, 26);
        FUN_141d312d0(&DAT_14384fd30, 0, &c, 1);
    }
    {
        DepthTarget d(512, 512, 0, 1, 0, 1, 0);
        d.Create(7, 0);
    }
    for (unsigned slot = 70; width > 1 || height > 1; ++slot) {
        if (width % 4 == 0)
            width = width / 4;
        else
            width = width / 4 + 1;
        if (width < 1)
            width = 1;
        if (height % 4 == 0)
            height = height / 4;
        else
            height = height / 4 + 1;
        if (height < 1)
            height = 1;
        ColorTarget t(width, height, 26, 0, 1, 0, 0, -1, 0, false);
        if (slot == 70 || (height == 1 && width == 1)) {
            t.Create(slot);
            if (height == 1 && width == 1)
                t.Create(++slot);
        } else {
            t.Create(slot, 0);
            if (height == 1 && width == 1)
                t.Create(++slot);
        }
    }
    if (DAT_1438c9ef0) {
        unsigned quality;
        unsigned format;
        FUN_1428785a0(&quality, &format);
        DepthTarget d(1, 1, format, 1, 0, 1, 0);
        d.Create(10);
    }
}
}   // namespace f4m_142896680
