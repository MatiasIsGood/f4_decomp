// src/f4staging/f4blk_142860000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142868320
namespace f4m_142868320 {
struct Result1;
class Type_146a8cb18;
struct Localm18;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66(unsigned int, unsigned int, Result1*);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern __declspec(thread) unsigned __int64 DAT_146a8cb20;
extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
void FUN_141d1ebb0();
Result1* FUN_141d09b00(unsigned __int64, unsigned __int64, unsigned int);

Result1* FUN_142868320(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	FUN_141d1ebb0();
	Result1* r1 = FUN_141d09b00(DAT_146a8cb20, auiArg1, (unsigned int)auiArg2);
	if (r1->u0)
	{
	DAT_146a8cb18->V66((unsigned int)auiArg2, 1, r1);
	DAT_146a8cb18->V14(r1->u0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace f4m_142868320

// @f4 0x1428683e0
namespace f4m_1428683e0 {
struct Result1;
class Type_146a8cb18;
struct Localm18;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62(unsigned int, unsigned int, Result1*);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern __declspec(thread) unsigned __int64 DAT_146a8cb20;
extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
void FUN_141d1ebb0();
Result1* FUN_141d09b90(unsigned __int64, unsigned __int64, unsigned int);

Result1* FUN_1428683e0(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	FUN_141d1ebb0();
	Result1* r1 = FUN_141d09b90(DAT_146a8cb20, auiArg1, (unsigned int)auiArg2);
	if (r1->u0)
	{
	DAT_146a8cb18->V62((unsigned int)auiArg2, 1, r1);
	DAT_146a8cb18->V14(r1->u0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace f4m_1428683e0

// @f4 0x1428688f0
namespace f4m_1428688f0 {
extern unsigned __int64 DAT_1461ddc68;
extern __declspec(thread) void* DAT_146a8cb20;

namespace BSGraphics {

enum TextureAddressMode {
    TAM_WRAP = 0,
    TAM_CLAMP = 1,
    TAM_MIRROR = 2,
    TAM_BORDER = 3
};

enum TextureFilterMode {
    TFM_POINT = 0,
    TFM_BILINEAR = 1,
    TFM_TRILINEAR = 2,
    TFM_ANISOTROPIC = 3
};

struct RendererShadowState {
    unsigned char pad0[0x10];
    unsigned int uiDSTextureStateDirty;
    unsigned char pad14[0x20c];
    TextureAddressMode eDSTextureAddressMode[16];
    TextureFilterMode eDSTextureFilterMode[16];
};

struct Context {
    unsigned char pad[0x1b70];
    RendererShadowState ShadowState;
};

class Renderer {
public:
    void SetDSTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode);
};

} // namespace BSGraphics

void BSGraphics::Renderer::SetDSTextureMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeAddrMode, BSGraphics::TextureFilterMode aeFilterMode) // src: PC_PDB_2019 0x1428688f0
{
    void* tlsContext = DAT_146a8cb20;
    BSGraphics::Context* context;
    BSGraphics::RendererShadowState* shadowState;
    if (tlsContext != nullptr) {
        context = (BSGraphics::Context*)tlsContext;
        shadowState = &context->ShadowState;
    } else {
        context = (BSGraphics::Context*)DAT_1461ddc68;
        shadowState = &context->ShadowState;
    }

    unsigned int bit = 1u;
    if (shadowState->eDSTextureAddressMode[auiStage] != aeAddrMode) {
        shadowState->eDSTextureAddressMode[auiStage] = aeAddrMode;
        shadowState->uiDSTextureStateDirty |= bit << auiStage;
    }
    if (shadowState->eDSTextureFilterMode[auiStage] != aeFilterMode) {
        shadowState->eDSTextureFilterMode[auiStage] = aeFilterMode;
        shadowState->uiDSTextureStateDirty |= bit << auiStage;
    }
}
}   // namespace f4m_1428688f0

// @f4 0x1428689f0
namespace f4m_1428689f0 {
extern "C" void FUN_1428ce0b0(void* self);
extern "C" void FUN_142805d00(void* self, int mode);
extern "C" void* DAT_143098588;
extern "C" uint8_t DAT_1438c9868;

struct ImageSpaceEffectHDR_1428689f0 {
    void* vtable;
    uint8_t flag08;
    uint8_t unk09[0x37];
    uint8_t unk40[0x10];
};

extern "C" ImageSpaceEffectHDR_1428689f0* FUN_1428689f0(ImageSpaceEffectHDR_1428689f0* self)
{
    FUN_1428ce0b0(self);
    self->vtable = &DAT_143098588;
    FUN_142805d00(&self->unk40, 3);
    self->flag08 = (DAT_1438c9868 == 0) ? 1 : 0;
    return self;
}
}   // namespace f4m_1428689f0

// @f4 0x142868a40
namespace f4m_142868a40 {
extern "C" void FUN_1428ce190(void* self);
extern "C" void* DAT_143098588;

struct Cls_142868a40 {
    void* vtable;
    uint8_t unk08[0x28];
    void** unk30;
    uint16_t unk38;
    uint16_t unk3a;
    uint16_t unk3c;
};

extern "C" void FUN_142868a40(Cls_142868a40* self)
{
    self->vtable = &DAT_143098588;
    uint32_t esi = 0;
    uint32_t edi = 0;
    do {
        void** arr = self->unk30;
        void* rcx = arr[edi];
        if (rcx != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            uint16_t ax = self->unk3a;
            if (esi >= ax) {
                self->unk3a = static_cast<uint16_t>(esi + 1);
            } else {
                void** arr2 = self->unk30;
                if (arr2[edi] != nullptr) {
                    self->unk3c = static_cast<uint16_t>(self->unk3c - 1);
                }
            }
            void** arr3 = self->unk30;
            arr3[edi] = nullptr;
        }
        ++esi;
        ++edi;
    } while (esi < 9);
    FUN_1428ce190(self);
}
}   // namespace f4m_142868a40

// @f4 0x142868af0
namespace f4m_142868af0 {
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
extern const float DAT_1438c9680[];

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    return storage ? FUN_14282c200(storage) : 0;
}

void FUN_142868af0(ImageEffect* effect, ImageManager* manager)
{
    FUN_1428ce7e0(effect, 9);
    FUN_142805d00(&effect->targets, 3);
    {
        ShaderPass* pass = NewShaderPass();
        FUN_14282c4d0(pass);
        ImageEffectBase* const& base = manager->effects[102];
        ImageShader* shader = static_cast<ImageShader*>(base);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        FUN_14282c4a0(pass, 2, DAT_1438c9640, 64);
        shader->enabled = false;
        FUN_1428ce830(effect, 4, *shader, pass, 0);
        effect->passes.SetAt(4, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[104]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        FUN_14282c4a0(pass, 2, DAT_1438c9640, 64);
        shader->enabled = false;
        FUN_1428ce830(effect, 5, *shader, pass, 0);
        effect->passes.SetAt(5, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[103]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        FUN_14282c4a0(pass, 2, DAT_1438c9680, 256);
        shader->enabled = false;
        FUN_1428ce830(effect, 6, *shader, pass, 0);
        effect->passes.SetAt(6, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        FUN_14282c4d0(pass);
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[108]);
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        FUN_14282c4a0(pass, 3, DAT_1438c9680, 256);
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
}   // namespace f4m_142868af0
