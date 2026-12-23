// src/f4staging/f4blk_142800000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142804030
namespace f4m_142804030 {
struct ImageSpacePreRenderStateBlock
{
    uint32_t flags;
    char pad04[0xcc];
    uint32_t mode;
};

struct ImageSpacePreRenderContext
{
    char pad0000[0x1b70];
    ImageSpacePreRenderStateBlock state;
};

extern __declspec(thread) ImageSpacePreRenderContext* DAT_146a8cb20;
extern ImageSpacePreRenderContext* DAT_1461ddc68;

class BSImagespaceShader
{
public:
    virtual ~BSImagespaceShader();
    virtual void PreRender();
};

class BSImagespaceShaderNoiseNormalmap : public BSImagespaceShader
{
public:
    // src: PC_PDB_2019 0x142804030
    virtual void PreRender();
};

void BSImagespaceShaderNoiseNormalmap::PreRender()
{
    ImageSpacePreRenderContext* context = DAT_146a8cb20;
    ImageSpacePreRenderStateBlock* state;
    if (context)
        state = &context->state;
    else
        state = &DAT_1461ddc68->state;
    if (state->mode != 2) {
        state->flags |= 0x10;
        state->mode = 2;
    }
}
}   // namespace f4m_142804030

// @f4 0x142804080
namespace f4m_142804080 {
struct ImageSpaceStateBlock
{
    uint32_t dirtyFlags;
    char pad04[0xcc];
    uint32_t blendMode;
};

struct ImageSpaceContext
{
    char pad0000[0x1b70];
    ImageSpaceStateBlock state;
};

extern __declspec(thread) ImageSpaceContext* DAT_146a8cb20;
extern ImageSpaceContext* DAT_1461ddc68;

struct BSImagespaceShader
{
    char pad0000[0x240];
};

struct BSImagespaceShaderNoiseScrollAndBlend : BSImagespaceShader
{
    virtual void PreRender();
};

// src: PC_PDB_2019 0x142804080
void BSImagespaceShaderNoiseScrollAndBlend::PreRender()
{
    ImageSpaceContext* context = DAT_146a8cb20;
    ImageSpaceStateBlock* state;
    if (context)
        state = &context->state;
    else
        state = &DAT_1461ddc68->state;
    if (state->blendMode != 2) {
        state->dirtyFlags |= 0x10;
        state->blendMode = 2;
    }
}
}   // namespace f4m_142804080

// @f4 0x1428040d0
namespace f4m_1428040d0 {
// Reader of a 32-bit field at offset 8 of the object in rcx.
class Object
{
public:
    int32_t unk00;
    int32_t unk04;
    int32_t value;
};

int32_t FUN_1428040d0(Object *self)
{
    return self->value;
}
}   // namespace f4m_1428040d0

// @f4 0x1428040e0
namespace f4m_1428040e0 {
// src: PC_PDB_2019 0x1428040e0

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    NiPlane& operator=(const NiPlane& other)
    {
        m_kNormal.x = other.m_kNormal.x;
        m_kNormal.y = other.m_kNormal.y;
        m_kNormal.z = other.m_kNormal.z;
        m_fConstant = other.m_fConstant;
        return *this;
    }
};

class NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6];      // 0x00
    unsigned int m_uiActivePlanes;     // 0x60
    unsigned int m_uiBasePlaneStates;  // 0x64
    unsigned int m_Pad[2];             // 0x68
};

struct ShadowMapData
{
    unsigned char pad_00[0x58];   // 0x00
    NiFrustumPlanes kPlanes;      // 0x58
    unsigned char pad_c8[0x28];   // 0xc8
};

class BSShadowLight
{
public:
    void QClipPlanes(unsigned int auiMapIndex, NiFrustumPlanes& akPlanes) const;

    unsigned char pad_00[0x198];     // 0x000
    ShadowMapData* m_pShadowMapData; // 0x198
};

void BSShadowLight::QClipPlanes(unsigned int auiMapIndex, NiFrustumPlanes& akPlanes) const
{
    akPlanes = m_pShadowMapData[auiMapIndex].kPlanes;
}
}   // namespace f4m_1428040e0

// @f4 0x142804230
namespace f4m_142804230 {
float FUN_142804230(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}
}   // namespace f4m_142804230

// @f4 0x142804240
namespace f4m_142804240 {
void* FUN_142804240(void* self) {
    return self;
}
}   // namespace f4m_142804240

// @f4 0x142804250
namespace f4m_142804250 {
struct Object_142804250 {
    char pad00[0x200];
    uint32_t width;   // 200
    uint32_t height;  // 204
};

// Reads the two values at +0x200 and +0x204.
void FUN_142804250(Object_142804250* object, uint32_t* width, uint32_t* height)
{
    *width = object->width;
    *height = object->height;
}
}   // namespace f4m_142804250

// @f4 0x142804270
namespace f4m_142804270 {
// Stand-in for the object whose pointer field at +0x28 is handed back.
struct SlotRef28 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* ptr28;    // +0x28
};

void* FUN_142804270(SlotRef28* self)
{
    return self->ptr28;
}
}   // namespace f4m_142804270

// @f4 0x142804280
namespace f4m_142804280 {
struct EntryArray
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x2];
    uint16_t count;
    uint16_t unknown014;
};

void FUN_142804280(EntryArray* object)
{
    for (uint16_t index = 0; index < object->count; ++index)
    {
        object->entries[index] = 0;
    }
    object->count = 0;
    object->unknown014 = 0;
}
}   // namespace f4m_142804280

// @f4 0x1428042b0
namespace f4m_1428042b0 {
struct RenderPipeline;
struct RenderGeometry;
class BSImagespaceShader;
struct RenderPass {
    unsigned char state[0x60];
};

struct RenderState {
    uint32_t dirty;
    unsigned char gap04[0x10];
    uint32_t dirtyResources;
    uint32_t dirtySamplers;
    unsigned char gap1c[0xc];
    bool resourcesApplied;
    unsigned char gap29[0x7f];
    uint32_t depthMode;
    uint32_t stencilMode;
    uint32_t stencilWriteMask;
    uint32_t stencilReadMask;
    unsigned char gapB8[0x2a8];
    uint32_t samplerFilter[2];
    unsigned char gap368[0x38];
    uint32_t samplerAddressMode[2];
    unsigned char gap3a8[0x38];
    void* texture;

    void SetSampler(unsigned slot, unsigned filter, unsigned addressing) {
        const unsigned bit = 1u << slot;
        if (samplerFilter[slot] != filter) {
            dirtySamplers |= bit;
            samplerFilter[slot] = filter;
        }
        if (samplerAddressMode[slot] != addressing) {
            dirtySamplers |= bit;
            samplerAddressMode[slot] = addressing;
        }
    }

    void SetDepthMode(unsigned mode) {
        if (depthMode != mode) {
            dirty |= 4;
            depthMode = mode;
        }
    }

    void SetStencilMode(unsigned mode, unsigned readMask) {
        if (stencilMode != mode || stencilReadMask != readMask) {
            dirty |= 4;
            stencilMode = mode;
            stencilReadMask = readMask;
        }
    }

    void ClearTexture() {
        if (texture) {
            dirtyResources |= 1;
            dirty |= 1;
            texture = 0;
            resourcesApplied = false;
        }
    }
};

struct RenderContext {
    unsigned char context[0x1b70];
    RenderState state;
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;
extern RenderPipeline DAT_14384fd30;

void FUN_141d31ff0(RenderPipeline*, unsigned, unsigned);
unsigned FUN_141d31770(RenderPipeline*);
void FUN_141d31940(RenderPipeline*, unsigned, unsigned, unsigned, bool);
void FUN_141d31ac0(RenderPipeline*);
void FUN_141d318b0(RenderPipeline*, unsigned, int, unsigned);
void FUN_14287d2e0(RenderPass*, BSImagespaceShader*, void*, RenderGeometry*, unsigned, bool, void*);
void FUN_14287f770(RenderPass*, unsigned, unsigned);
void FUN_14287d350(RenderPass*);

static RenderState& ActiveState()
{
    RenderContext* context = DAT_146a8cb20;
    return context ? context->state : DAT_1461ddc68->state;
}

struct ShadowArrayDestination {
    unsigned char setup[0x88];
    unsigned slice;
};

class CopyShadowMapEffect {
public:
    void CopyShadowMapToArray(RenderGeometry*, const ShadowArrayDestination*);
};

struct CopyShadowMapShaderView {
    unsigned char shader[0x118];
    CopyShadowMapEffect effect;
};

// src: RTTI (BSImagespaceShaderCopyShadowMapToArray), selected slice and render-state bindings.
void CopyShadowMapEffect::CopyShadowMapToArray(RenderGeometry* geometry,
                                       const ShadowArrayDestination* destination)
{
    FUN_141d31ff0(&DAT_14384fd30, 0, 5);
    ActiveState().SetSampler(0, 0, 0);
    FUN_141d318b0(&DAT_14384fd30, 0, -1, 3);
    unsigned slice = 0;
    if (destination)
        slice = destination->slice;
    const unsigned target = FUN_141d31770(&DAT_14384fd30);
    FUN_141d31940(&DAT_14384fd30, target, 5, slice, false);
    FUN_141d31ac0(&DAT_14384fd30);
    ActiveState().SetDepthMode(2);
    ActiveState().SetStencilMode(0, 255);

    CopyShadowMapShaderView* owner = reinterpret_cast<CopyShadowMapShaderView*>(
        reinterpret_cast<unsigned char*>(this) - offsetof(CopyShadowMapShaderView, effect));
    RenderPass pass;
    FUN_14287d2e0(&pass, reinterpret_cast<BSImagespaceShader*>(owner), 0, geometry, 0, false, 0);
    FUN_14287f770(&pass, 0, 0);
    ActiveState().ClearTexture();
    ActiveState().SetDepthMode(3);
    ActiveState().SetStencilMode(0, 255);
    FUN_14287d350(&pass);
}
}   // namespace f4m_1428042b0

// @f4 0x142804530
namespace f4m_142804530 {
struct RenderPipeline;
struct RenderGeometry;
class BSImagespaceShader;
struct RenderPass {
    unsigned char state[0x60];
};

struct RenderState {
    uint32_t dirty;
    unsigned char gap04[0x10];
    uint32_t dirtyResources;
    uint32_t dirtySamplers;
    unsigned char gap1c[0xd];
    bool resourcesApplied;
    unsigned char gap2a[0x7e];
    uint32_t depthMode;
    uint32_t stencilMode;
    uint32_t stencilWriteMask;
    uint32_t stencilReadMask;
    unsigned char gapB8[0x2a8];
    uint32_t samplerFilter[2];
    unsigned char gap368[0x38];
    uint32_t samplerAddressMode[2];
    unsigned char gap3a8[0x40];
    void* texture;

    void SetSampler(unsigned slot, unsigned filter, unsigned addressing) {
        const unsigned bit = 1u << slot;
        if (samplerFilter[slot] != filter) {
            dirtySamplers |= bit;
            samplerFilter[slot] = filter;
        }
        if (samplerAddressMode[slot] != addressing) {
            dirtySamplers |= bit;
            samplerAddressMode[slot] = addressing;
        }
    }

    void SetDepthMode(unsigned mode) {
        if (depthMode != mode) {
            dirty |= 4;
            depthMode = mode;
        }
    }

    void SetStencilMode(unsigned mode, unsigned readMask) {
        if (stencilMode != mode || stencilReadMask != readMask) {
            dirty |= 4;
            stencilMode = mode;
            stencilReadMask = readMask;
        }
    }

    void ClearTexture() {
        if (texture) {
            dirtyResources |= 2;
            dirty |= 1;
            texture = 0;
            resourcesApplied = false;
        }
    }
};

struct RenderContext {
    unsigned char context[0x1b70];
    RenderState state;
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;
extern RenderPipeline DAT_14384fd30;

void FUN_141d31e50(RenderPipeline*, unsigned, unsigned, unsigned);
void FUN_141d32170(RenderPipeline*, unsigned, unsigned);
void FUN_141d31940(RenderPipeline*, unsigned, unsigned, unsigned, bool);
void FUN_141d31ac0(RenderPipeline*);
void FUN_141d318b0(RenderPipeline*, unsigned, int, unsigned);
void FUN_14287d2e0(RenderPass*, BSImagespaceShader*, void*, RenderGeometry*, unsigned, bool, void*);
void FUN_14287f770(RenderPass*, unsigned, unsigned);
void FUN_14287d350(RenderPass*);

static inline RenderState& ActiveState() {
    RenderContext* local = DAT_146a8cb20;
    return local ? local->state : DAT_1461ddc68->state;
}

class CopyStencilEffect {
public:
    void FUN_142804530(RenderGeometry*);
};

struct CopyStencilShaderView {
    unsigned char shader[0x118];
    CopyStencilEffect effect;
};

// src: RTTI (BSImagespaceShaderCopyStencil effect virtual function)
void CopyStencilEffect::FUN_142804530(RenderGeometry* geometry) {
    FUN_141d31e50(&DAT_14384fd30, 0, 1, 0);
    FUN_141d32170(&DAT_14384fd30, 1, 1);
    ActiveState().SetSampler(0, 0, 1);
    ActiveState().SetSampler(1, 0, 0);
    FUN_141d31940(&DAT_14384fd30, 0, 3, 0, false);
    FUN_141d31ac0(&DAT_14384fd30);
    ActiveState().SetDepthMode(0);
    ActiveState().SetStencilMode(0, 255);

    CopyStencilShaderView* owner = reinterpret_cast<CopyStencilShaderView*>(
        reinterpret_cast<unsigned char*>(this) - offsetof(CopyStencilShaderView, effect));
    RenderPass pass;
    FUN_14287d2e0(&pass, reinterpret_cast<BSImagespaceShader*>(owner), 0, geometry, 0, false, 0);
    FUN_14287f770(&pass, 0, 0);
    ActiveState().ClearTexture();
    FUN_141d318b0(&DAT_14384fd30, 0, -1, 3);
    FUN_14287d350(&pass);
}
}   // namespace f4m_142804530

// @f4 0x142804750
namespace f4m_142804750 {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xd];
    bool useTexture;
    unsigned char renderBindings[0xa8 - 0x2a];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned char rasterBindings[0x360 - 0xb8];
    unsigned addressMode[16];
    unsigned filterMode[16];
    void* vertexViews[16];
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* DAT_146a8cb20;
extern RenderPassContext* DAT_1461ddc68;

inline RenderPassState& CurrentPassState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
extern RenderTargetManager DAT_14384fd30;
extern void FUN_141d31e50(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern void FUN_141d32170(void* self, unsigned int aStage, int aStencilTarget);
extern void FUN_141d0b770(void* self, float r, float g, float b, float a);
extern void FUN_141d0b800(void* self);
extern char DAT_1461e0900;
extern void FUN_141d318b0(void* self, int aIndex, int aRenderTarget, int aMode);
extern void FUN_141d31940(void* self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void FUN_141d31ac0(void* self);

struct BSTriShape;
struct BSShader {
    virtual void Destroy();
    unsigned char shaderData[0x110];
};
struct ImageSpaceEffectParam {
    unsigned char paramData[0x88];
};
struct ImageSpaceEffect {
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};
struct BSRenderPass {
    unsigned char passData[0x60];
    void FUN_14287d2e0(void* shader, void* property, BSTriShape* geometry, unsigned technique,
                       unsigned char numLights, void* lights);
    void FUN_14287d350();
};
extern bool FUN_14287f770(BSRenderPass* apRenderpass, unsigned int uicurrentPass, bool abAlphaPass);

struct BSImagespaceShaderCopyWaterMask : BSShader, ImageSpaceEffect {
    void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x142804750
void BSImagespaceShaderCopyWaterMask::Render(BSTriShape* apGeometry, ImageSpaceEffectParam*)
{
    FUN_141d31e50(&DAT_14384fd30, 0, 1, false);
    FUN_141d32170(&DAT_14384fd30, 1, 1);
    {
        RenderPassState& state = CurrentPassState();
        if (state.addressMode[0] != 0) {
            state.samplerDirty |= 1;
            state.addressMode[0] = 0;
        }
        if (state.filterMode[0] != 1) {
            state.samplerDirty |= 1;
            state.filterMode[0] = 1;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.addressMode[1] != 0) {
            state.samplerDirty |= 2;
            state.addressMode[1] = 0;
        }
        if (state.filterMode[1] != 0) {
            state.samplerDirty |= 2;
            state.filterMode[1] = 0;
        }
    }
    FUN_141d0b770(&DAT_1461e0900, 0, 0, 0, 0);
    FUN_141d318b0(&DAT_14384fd30, 1, 30, 3);
    FUN_141d31940(&DAT_14384fd30, 0, 3, 0, false);
    FUN_141d31ac0(&DAT_14384fd30);
    {
        RenderPassState& state = CurrentPassState();
        if (state.depthMode != 0) {
            state.dirty |= 4;
            state.depthMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    BSRenderPass pass;
    pass.FUN_14287d2e0(static_cast<BSShader*>(this), 0, apGeometry, 0, 0, 0);
    FUN_14287f770(&pass, 0, false);
    {
        RenderPassState& state = CurrentPassState();
        if (state.vertexViews[1]) {
            state.vertexViewsDirty |= 2;
            state.dirty |= 1;
            state.vertexViews[1] = 0;
            state.useTexture = false;
        }
    }
    FUN_141d318b0(&DAT_14384fd30, 0, -1, 3);
    FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
    FUN_141d0b800(&DAT_1461e0900);
    pass.FUN_14287d350();
}
}   // namespace f4m_142804750

// @f4 0x1428049d0
namespace f4m_1428049d0 {
// src: PC_PDB_2019 0x1428049d0

class BSGeometry;
class BSTriShape;
class BSShader;
class BSShaderProperty;
class BSLight;
class ImageSpaceEffectParam;

struct BSRenderPass { unsigned char data[0x60]; };

struct RenderTargetState
{
    unsigned int flags2;         // +0x00
    unsigned char pad04[0x14];
    unsigned int flags;          // +0x18
    unsigned char pad1c[0x8c];
    unsigned int mode;           // +0xa8
    unsigned char padac[0x2b4];
    unsigned int field360;       // +0x360
    unsigned char pad364[0x3c];
    unsigned int field3a0;       // +0x3a0
};

struct RenderTargetManager { unsigned char data[0x10]; };

extern RenderTargetManager DAT_14384fd30;
extern RenderTargetState* DAT_1461ddc68;
extern "C" __declspec(thread) unsigned char DAT_146a8cb20[8];

void FUN_141d31940(RenderTargetManager*, int, int, int, bool);
void FUN_141d31ac0(RenderTargetManager*);
void FUN_141d31ff0(RenderTargetManager*, unsigned int, int);
void FUN_14287d2e0(BSRenderPass*, BSShader*, BSShaderProperty*, BSGeometry*, unsigned int, bool, BSLight**);
void FUN_14287d350(BSRenderPass*);
bool FUN_14287f770(BSRenderPass*, unsigned int, bool);

class BSImagespaceShader
{
public:
    virtual ~BSImagespaceShader();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
};
class BSImagespaceShaderDownsampleDepth : public BSImagespaceShader
{
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam*);
};

void BSImagespaceShaderDownsampleDepth::Render(BSTriShape* apGeometry, ImageSpaceEffectParam*)
{
    BSRenderPass pass;
    FUN_141d31ff0(&DAT_14384fd30, 0, 1);

    unsigned char* p = *(unsigned char**)DAT_146a8cb20;
    RenderTargetState* state;
    if (p)
        state = (RenderTargetState*)(p + 0x1b70);
    else
        state = (RenderTargetState*)((unsigned char*)DAT_1461ddc68 + 0x1b70);
    if (state->field360) { state->flags |= 1; state->field360 = 0; }
    if (state->field3a0 != 1) { state->flags |= 1; state->field3a0 = 1; }

    FUN_141d31940(&DAT_14384fd30, 2, 0, 0, false);
    FUN_141d31ac0(&DAT_14384fd30);

    p = *(unsigned char**)DAT_146a8cb20;
    if (p)
        state = (RenderTargetState*)(p + 0x1b70);
    else
        state = (RenderTargetState*)((unsigned char*)DAT_1461ddc68 + 0x1b70);
    if (state->mode != 2) { state->flags2 |= 4; state->mode = 2; }

    FUN_14287d2e0(&pass, (BSShader*)((unsigned char*)this - 0x118), 0, (BSGeometry*)apGeometry, 0, false, 0);
    FUN_14287f770(&pass, 0, false);
    FUN_14287d350(&pass);
}
}   // namespace f4m_1428049d0

// @f4 0x142804b10
namespace f4m_142804b10 {
extern uint32_t DAT_146541f68;
extern uint32_t DAT_146541f6c;

struct Unknown142804b10Point2 {
    Unknown142804b10Point2(float x, float y) : x(x), y(y) {}

    float x;
    float y;
};

class Unknown142804b10Arg;
class Unknown142804b10Target;

// A set of shader constants.
class Unknown142804b10Constants {
public:
    void FUN_14282c460(uint32_t index, float x, float y, float z, float w);

    uint64_t unk00;
};

struct Unknown142804b10Pass {
    uint64_t unk00;
    Unknown142804b10Target* unk08;
};

void FUN_1428cdab0(Unknown142804b10Target* target, uint32_t value);

// The pass being set up; the class is not identified yet.
class Unknown142804b10 {
public:
    void FUN_1428cf2d0(uint32_t slot, Unknown142804b10Target* target, uint32_t value);
    void FUN_1428c8b30(Unknown142804b10Arg* arg, Unknown142804b10Constants* constants);
    void FUN_142804b10(Unknown142804b10Arg* arg);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Unknown142804b10Pass* unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    Unknown142804b10Constants constants;
};

// Binds the targets, then sets the texel size and three scaled offsets from the screen size.
void Unknown142804b10::FUN_142804b10(Unknown142804b10Arg* arg)
{
    FUN_1428cdab0(unk48->unk08, 1);
    FUN_1428cf2d0(2, unk48->unk08, 1);
    FUN_1428cf2d0(3, unk48->unk08, 1);
    Unknown142804b10Point2 size(static_cast<float>(DAT_146541f68), static_cast<float>(DAT_146541f6c));
    float texelY = 1.0f / size.y;
    float texelX = 1.0f / size.x;
    constants.FUN_14282c460(0, texelX, texelY, 0.0f, 0.0f);
    constants.FUN_14282c460(1, texelX * -0.5f, texelY * -0.5f, texelX * 0.5f, texelY * 0.5f);
    constants.FUN_14282c460(2, texelX * -2.0f, texelY * -2.0f, texelX * 2.0f, texelY * 2.0f);
    constants.FUN_14282c460(3, texelX * 8.0f, texelY * 8.0f, texelX * -4.0f, texelY * -4.0f);
    FUN_1428c8b30(arg, &constants);
}
}   // namespace f4m_142804b10

// @f4 0x142804cd0
namespace f4m_142804cd0 {
struct ShaderState;
struct ShaderArgument;
struct ShaderObject;

extern ShaderState DAT_14384fd30;
extern void FUN_141d318b0(ShaderState*, unsigned, unsigned, unsigned);
extern void FUN_141d31ac0(ShaderState*);
extern void FUN_14287d2e0(void*, ShaderObject*, unsigned, ShaderArgument*, unsigned, bool, void*);
extern void FUN_14287f770(void*, unsigned, unsigned);
extern void FUN_14287d350(void*);

class BSImagespaceShaderSSLRBlurH {
public:
    void FUN_142804cd0(ShaderArgument* argument);
};

void BSImagespaceShaderSSLRBlurH::FUN_142804cd0(ShaderArgument* argument)
{
    FUN_141d318b0(&DAT_14384fd30, 0, 6, 3);
    FUN_141d31ac0(&DAT_14384fd30);

    ShaderObject* shader = reinterpret_cast<ShaderObject*>(reinterpret_cast<char*>(this) - 0x118);
    __declspec(align(16)) unsigned char context[0x60];
    FUN_14287d2e0(context, shader, 0, argument, 0, false, nullptr);
    FUN_14287f770(context, 0, 0);
    FUN_14287d350(context);
}
}   // namespace f4m_142804cd0

// @f4 0x142804d60
namespace f4m_142804d60 {
extern "C" void FUN_141d318b0(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void FUN_141d31ac0(void* self);
extern "C" void FUN_14287d2e0(void* self, void* a, uint32_t b, void* c, uint32_t d, uint8_t e, void* f);
extern "C" void FUN_14287f770(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_14287d350(void* self);

extern "C" uint8_t DAT_14384fd30;

extern "C" void FUN_142804d60(uint8_t* self, void* arg)
{
    FUN_141d318b0(&DAT_14384fd30, 0, 7, 3);
    FUN_141d31ac0(&DAT_14384fd30);
    uint8_t buf[0x60];
    FUN_14287d2e0(buf, self - 0x118, 0, arg, 0, 0, nullptr);
    FUN_14287f770(buf, 0, 0);
    FUN_14287d350(buf);
}
}   // namespace f4m_142804d60

// @f4 0x142804df0
namespace f4m_142804df0 {
struct Request_142804df0 {
    char data[0x58];
};
void FUN_14287d2e0(Request_142804df0* request, void* owner, void* a, void* b, uint32_t c, bool d, void* e);
void FUN_14287f770(Request_142804df0* request, void* a, void* b);
void FUN_14287d350(Request_142804df0* request);

// Builds a request for the owning object (0x118 before this part) and target, runs it, then destroys it.
void FUN_142804df0(char* part, void* target)
{
    Request_142804df0 request;
    FUN_14287d2e0(&request, part - 0x118, 0, target, 0, false, 0);
    FUN_14287f770(&request, 0, 0);
    FUN_14287d350(&request);
}
}   // namespace f4m_142804df0

// @f4 0x142804e40
namespace f4m_142804e40 {
struct RenderPipeline;
struct RenderGeometry;
class BSImagespaceShader;
struct RenderPass {
    unsigned char state[0x60];
};

extern RenderPipeline DAT_14384fd30;

void FUN_141d31ac0(RenderPipeline*);
void FUN_141d318b0(RenderPipeline*, unsigned, int, unsigned);
void FUN_14287d2e0(RenderPass*, BSImagespaceShader*, void*, RenderGeometry*, unsigned, bool, void*);
void FUN_14287f770(RenderPass*, unsigned, unsigned);
void FUN_14287d350(RenderPass*);

class SSLREffect {
public:
    void FUN_142804e40(RenderGeometry*);
};

struct SSLRShaderView {
    unsigned char shader[0x118];
    SSLREffect effect;
};

void SSLREffect::FUN_142804e40(RenderGeometry* geometry) {
    FUN_141d318b0(&DAT_14384fd30, 0, 5, 3);
    FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
    FUN_141d31ac0(&DAT_14384fd30);

    SSLRShaderView* owner = reinterpret_cast<SSLRShaderView*>(
        reinterpret_cast<unsigned char*>(this) - offsetof(SSLRShaderView, effect));
    RenderPass pass;
    FUN_14287d2e0(&pass, reinterpret_cast<BSImagespaceShader*>(owner), 0, geometry, 0, false, 0);
    FUN_14287f770(&pass, 0, 0);
    FUN_14287d350(&pass);
}
}   // namespace f4m_142804e40

// @f4 0x142804ee0
namespace f4m_142804ee0 {
class BSImagespaceShaderVLSScatterAccum;

void FUN_142804ee0(BSImagespaceShaderVLSScatterAccum*)
{
}
}   // namespace f4m_142804ee0

// @f4 0x142804ef0
namespace f4m_142804ef0 {
// Render state block inside the per-thread renderer context; flags at +0 record which fields changed.
struct RenderStateBlock {
    uint32_t dirty;
    uint8_t pad04[0x10];
    uint32_t textureFlags;
    uint8_t pad18[0x10];
    uint8_t textureSlotSet;
    uint8_t pad29[0x3b7];
    void* textures[4];
};

struct RenderContext {
    uint8_t pad0000[0x1b70];
    RenderStateBlock state;
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

// The calling thread's render state, or the default context's when the thread has none.
inline RenderStateBlock* CurrentState()
{
    RenderContext* context = DAT_146a8cb20;
    return context ? &context->state : &DAT_1461ddc68->state;
}

// Unbinds the texture in one slot, marking the slot changed.
inline void ClearTexture(uint32_t slot)
{
    RenderStateBlock* state = CurrentState();
    if (state->textures[slot]) {
        state->textureFlags |= 1 << slot;
        state->dirty |= 1;
        state->textures[slot] = 0;
        state->textureSlotSet = 0;
    }
}

struct ClearColorTarget {
    void FUN_141d0b770(float red, float green, float blue, float alpha);
};

struct RenderStateManager {
    void FUN_141d31940(uint32_t a, uint32_t mode, uint32_t b, bool c);
    void FUN_141d31ac0();
    void FUN_141d31ff0(uint32_t a, uint32_t b);
};

extern ClearColorTarget DAT_1461e0900;
extern RenderStateManager DAT_14384fd30;

struct DrawPass;

// Scoped draw helper the pass builds on the stack.
struct DrawScope {
    uint8_t data[0x60];

    void FUN_14287d2e0(DrawPass* pass, void* target, void* source, int flags, bool option, void* extra);
    void FUN_14287f770(void* a, void* b);
    void FUN_14287d350();
};

struct PassBase {
    virtual void FUN_142804ef0(void* source);
};

struct PassPrimary {
    virtual ~PassPrimary();
    uint8_t pad08[0x110];
};

struct DrawPass : PassPrimary, PassBase {
    void FUN_142804ef0(void* source);
};

// Clears colour, resets the render state, draws the source through a scoped helper and unbinds texture slot 1.
void DrawPass::FUN_142804ef0(void* source)
{
    DAT_1461e0900.FUN_141d0b770(0.0f, 0.0f, 0.0f, 0.0f);
    DAT_14384fd30.FUN_141d31940(0, 3, 0, false);
    DAT_14384fd30.FUN_141d31ac0();
    DAT_14384fd30.FUN_141d31ff0(1, 1);
    DrawScope scope;
    scope.FUN_14287d2e0(this, 0, source, 0, false, 0);
    scope.FUN_14287f770(0, 0);
    ClearTexture(1);
    scope.FUN_14287d350();
}
}   // namespace f4m_142804ef0

// @f4 0x142804ff0
namespace f4m_142804ff0 {
// The engine heap and a global render-state block.
extern char DAT_1461e0900;
extern char DAT_14384fd30;

extern "C" {
void FUN_141d0b770(void* heap, float a, float b, float c, float d);
void FUN_141d318b0(void* block, uint32_t a, uint32_t b, uint32_t c);
void FUN_141d31ac0(void* block);
void* FUN_14287d2e0(void* object, void* data, void* owner, void* param, int a5, bool a6, void* a7);
void FUN_14287f770(void* object, void* a, void* b);
void FUN_14287d350(void* object);
}

// FUN_142804ff0: temporary shader setup for the VLS slice interpolation shader.
void FUN_142804ff0(char* self, void* param)
{
    float zero = 0.0f;
    FUN_141d0b770(&DAT_1461e0900, zero, zero, zero, zero);

    uint32_t count = 3;
    FUN_141d318b0(&DAT_14384fd30, count - 2, (uint32_t)-1, count);
    FUN_141d31ac0(&DAT_14384fd30);

    char temp[0x60];
    FUN_14287d2e0(temp, self - 0x118, nullptr, param, 0, false, nullptr);
    FUN_14287f770(temp, nullptr, nullptr);
    FUN_14287d350(temp);
}
}   // namespace f4m_142804ff0
