// src/f4staging/f4blk_142800000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1428050a0
namespace f4m_1428050a0 {
// src: PC_PDB_2019 0x1428050a0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t DAT_146a8cb20;
extern uint64_t DAT_1461ddc68;
extern uint8_t DAT_14384fd30[];
extern uint8_t DAT_1461e0900[];
bool FUN_14287f770(uint8_t*, uint32_t, bool);
void FUN_141d0b770(uint8_t*, float, float, float, float);
void FUN_141d31940(uint8_t*, int32_t, int32_t, int32_t, bool);
void FUN_141d31ac0(uint8_t*);
void FUN_14287d2e0(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint32_t, uint8_t, uint8_t*);
void FUN_14287d350(uint8_t*);

void FUN_1428050a0(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t l68[12];
    uint64_t v0;
    uint64_t v1;
    uint32_t t0;
    FUN_141d0b770(DAT_1461e0900, 0.0f, 0.0f, 0.0f, 0.0f);
    FUN_141d31940(DAT_14384fd30, 0, (int32_t)3, 0, false);
    FUN_141d31ac0(DAT_14384fd30);
    if ((DAT_146a8cb20 != (uint64_t)0)) {
        v0 = (DAT_146a8cb20 + (uint64_t)0x1b70);
    } else {
        v0 = (DAT_1461ddc68 + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0xa8) != 0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v0) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0) | 4);
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0xa8) = 0;
    }
    if ((DAT_146a8cb20 != (uint64_t)0)) {
        v1 = (DAT_146a8cb20 + (uint64_t)0x1b70);
    } else {
        v1 = (DAT_1461ddc68 + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) == 0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4) != 0xff)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 4);
            *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) = 0;
            *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4) = 0xff;
        }
    } else {
        *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 4);
        t0 = *(uint32_t*)((uint8_t*)(uint8_t*)v1);
        *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) = 0;
        ((uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4))[0] = 0xff;
    }
    FUN_14287d2e0(((uint8_t*)l68), (self - 0x118), 0, a1, 0, (uint8_t)0x0, 0);
    FUN_14287f770(((uint8_t*)l68), 0, false);
    FUN_14287d350(((uint8_t*)l68));
}
}   // namespace f4m_1428050a0

// @f4 0x1428051e0
namespace f4m_1428051e0 {
// The per-thread render context type the unit already declares.
struct RenderContext_142808cd0;

// The renderer's cached pipeline state: which parts are dirty and which
// resources the last pass left bound.
struct ShadowState_1428051e0
{
    uint32_t dirtyFlags;        // 0x000
    uint32_t unk004[4];         // 0x004
    uint32_t unk014;            // 0x014
    uint32_t unk018[4];         // 0x018
    uint8_t unk028;             // 0x028
    uint8_t unk029[0x7f];       // 0x029
    uint32_t unk0a8;            // 0x0a8
    uint32_t unk0ac;            // 0x0ac
    uint32_t unk0b0;            // 0x0b0
    uint32_t unk0b4;            // 0x0b4
    uint32_t unk0b8[0xcc];      // 0x0b8
    void* unk3e8;               // 0x3e8
    void* unk3f0;               // 0x3f0
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct Context_1428051e0
{
    uint8_t unk0000[0x1b70];
    ShadowState_1428051e0 shadowState;   // 0x1b70
};

// A scoped render pass set up on the stack.
struct RenderPass_1428051e0
{
    uint64_t unk00;             // 0x00
    uint64_t unk08;             // 0x08
    uint64_t unk10;             // 0x10
    uint64_t unk18;             // 0x18
    uint64_t unk20;             // 0x20
    uint64_t unk28;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t unk38;             // 0x38
    uint64_t unk40;             // 0x40
    uint32_t unk48;             // 0x48
    uint32_t unk4c;             // 0x4c
    uint8_t unk50;              // 0x50
    uint8_t unk51[0x0f];        // 0x51
};

extern uint8_t DAT_1461e0900;
extern uint8_t DAT_14384fd30;
extern RenderContext_142808cd0* DAT_1461ddc68;
extern __declspec(thread) RenderContext_142808cd0* DAT_146a8cb20;

void FUN_141d0b770(void* lock, float first, float second, float third, float fourth);
void FUN_141d31940(void* bindings, int index, int slot, int flags, bool apply);
void FUN_141d31ac0(void* bindings);
uint32_t FUN_141d31770(void* bindings);
void FUN_141d31ff0(void* bindings, int index, uint32_t value);
void FUN_14287d2e0(RenderPass_1428051e0* pass, void* shader, void* geometry, void* depth,
                   int flags, bool lights, void* alphaProperty);
void FUN_14287f770(RenderPass_1428051e0* pass, uint32_t target, uint32_t flags);
void FUN_14287d350(RenderPass_1428051e0* pass);

static inline ShadowState_1428051e0* GetShadowState()
{
    Context_1428051e0* context = reinterpret_cast<Context_1428051e0*>(DAT_146a8cb20);
    return context != NULL ? &context->shadowState
                           : &reinterpret_cast<Context_1428051e0*>(DAT_1461ddc68)->shadowState;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk0a8 != value)
    {
        state->dirtyFlags |= 4;
        state->unk0a8 = value;
    }
}

// Sets the two rasterizer values the pass needs together.
static inline void SetShadowStateACB4()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk0ac != 12 || state->unk0b4 != 255)
    {
        state->dirtyFlags |= 4;
        state->unk0ac = 12;
        state->unk0b4 = 255;
    }
}

// Releases the first resource the previous pass left bound.
static inline void ClearShadowState3E8()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk3e8 != NULL)
    {
        state->unk014 |= 2;
        state->dirtyFlags |= 1;
        state->unk3e8 = NULL;
        state->unk028 = 0;
    }
}

// Releases the second resource the previous pass left bound.
static inline void ClearShadowState3F0()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk3f0 != NULL)
    {
        state->unk014 |= 4;
        state->dirtyFlags |= 1;
        state->unk3f0 = NULL;
        state->unk028 = 0;
    }
}

// Sets up and runs the slice-scatter ray imagespace pass (RTTI: slot 1 of
// BSImagespaceShaderVLSSliceScatterRay): the shader state, the two bound
// resources and the pass's own targets.
void FUN_1428051e0(uint8_t* owner, void* geometry)
{
    FUN_141d0b770(&DAT_1461e0900, 0.0f, 0.0f, 0.0f, 0.0f);
    FUN_141d31940(&DAT_14384fd30, 9, 3, 0, false);
    FUN_141d31ac0(&DAT_14384fd30);

    SetShadowStateA8(0);
    SetShadowStateACB4();

    const uint32_t value = FUN_141d31770(&DAT_14384fd30);
    FUN_141d31ff0(&DAT_14384fd30, 1, value);
    FUN_141d31ff0(&DAT_14384fd30, 2, 1);

    RenderPass_1428051e0 pass;
    FUN_14287d2e0(&pass, owner - 0x118, 0, geometry, 0, false, 0);
    FUN_14287f770(&pass, 0, 0);

    ClearShadowState3E8();
    ClearShadowState3F0();

    FUN_14287d350(&pass);
}
}   // namespace f4m_1428051e0

// @f4 0x1428053f0
namespace f4m_1428053f0 {
class BSBatchRenderer;
class BSImagespaceShaderVLSSliceStencil;
class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics {
class RenderTargetManager;
class Renderer;
enum SetRenderTargetMode {};
}
namespace BSGraphics {
class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int, int, BSGraphics::SetRenderTargetMode);
    void SetCurrentDepthStencilTarget(int, BSGraphics::SetRenderTargetMode, int, bool);
    void SetCurrentViewportDefault();
};
class Renderer {
public:
    void SetClearColor(float, float, float, float);
    void SetClearStencil(unsigned int);
};
}
class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass *, unsigned int, bool);
};
class BSImagespaceShaderVLSSliceStencil {
public:
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * __formal);
};

extern uint8_t DAT_14384fd30;
extern int64_t DAT_1461ddc68;
extern uint8_t DAT_1461e0900;
extern __declspec(thread) int64_t DAT_146a8cb20;

uint8_t FUN_14287d2e0(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);
void FUN_14287d350(uint8_t *);

// src: PC_PDB_2019 0x1428053f0
void BSImagespaceShaderVLSSliceStencil::Render(BSTriShape * apGeometry, ImageSpaceEffectParam * __formal)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apGeometry;
    uint8_t * a2 = (uint8_t *)__formal;
    int64_t v2;
    uint8_t s68[96];

    ((BSGraphics::Renderer *)((uint8_t *)&DAT_1461e0900))->SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    ((BSGraphics::Renderer *)((uint8_t *)&DAT_1461e0900))->SetClearStencil(0);
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&DAT_14384fd30))->SetCurrentRenderTarget(0, -1, (BSGraphics::SetRenderTargetMode)(3));
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&DAT_14384fd30))->SetCurrentDepthStencilTarget(9, (BSGraphics::SetRenderTargetMode)(2), 0, false);
        v2 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
    if (*(int *)(v2 + 0xa8) != 0) {
        *(uint32_t *)(v2) = *(uint32_t *)(v2) | 4;
        *(uint32_t *)(v2 + 0xa8) = 0;
    }
    v2 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
    if ((*(int *)(v2 + 0xac) != 1) || (*(int *)(v2 + 0xb4) != 0xff)) {
        *(uint32_t *)(v2) = *(uint32_t *)(v2) | 4;
        *(uint32_t *)(v2 + 0xac) = 1;
        *(uint32_t *)(v2 + 0xb4) = 0xff;
    }
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&DAT_14384fd30))->SetCurrentViewportDefault();
    v2 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
    *(uint32_t *)(v2) = *(uint32_t *)(v2) | 2;
    *(uint64_t *)(v2 + 0x90) = 0;
    *(uint32_t *)(v2 + 0x98) = 0x43000000;
    *(uint64_t *)(v2 + 0x9c) = 0x44000000;
    *(uint32_t *)(v2 + 0xa4) = 0x3f800000;
    FUN_14287d2e0(s68,(uint8_t *)(self + -0x118),(uint8_t *)0x0,(uint8_t *)a1,0, '\0',(uint8_t **)0x0);
    BSBatchRenderer::RenderPassImmediately((BSRenderPass *)(s68), 0, false);
    FUN_14287d350(s68);
    return;
}
}   // namespace f4m_1428053f0

// @f4 0x1428055b0
namespace f4m_1428055b0 {
class BSImagespaceShaderCopyShadowMapToArray;

void FUN_1428055b0(BSImagespaceShaderCopyShadowMapToArray*)
{
}
}   // namespace f4m_1428055b0

// @f4 0x1428055c0
namespace f4m_1428055c0 {
class BSImagespaceShaderCopyStencil;

void FUN_1428055c0(BSImagespaceShaderCopyStencil*)
{
}
}   // namespace f4m_1428055c0

// @f4 0x1428055d0
namespace f4m_1428055d0 {
class BSImagespaceShaderCopyWaterMask;

void FUN_1428055d0(BSImagespaceShaderCopyWaterMask*)
{
}
}   // namespace f4m_1428055d0

// @f4 0x1428055e0
namespace f4m_1428055e0 {
class BSImagespaceShaderDownsampleDepth;

void FUN_1428055e0(BSImagespaceShaderDownsampleDepth*)
{
}
}   // namespace f4m_1428055e0

// @f4 0x1428055f0
namespace f4m_1428055f0 {
class BSImagespaceShaderSSLRBlurH;

void FUN_1428055f0(BSImagespaceShaderSSLRBlurH*)
{
}
}   // namespace f4m_1428055f0

// @f4 0x142805600
namespace f4m_142805600 {
class BSImagespaceShaderSSLRBlurV;

void FUN_142805600(BSImagespaceShaderSSLRBlurV*)
{
}
}   // namespace f4m_142805600

// @f4 0x142805610
namespace f4m_142805610 {
class BSImagespaceShaderSSLRPrepass;

void FUN_142805610(BSImagespaceShaderSSLRPrepass*)
{
}
}   // namespace f4m_142805610

// @f4 0x142805620
namespace f4m_142805620 {
class BSImagespaceShaderSSLRRaytracing;

void FUN_142805620(BSImagespaceShaderSSLRRaytracing*)
{
}
}   // namespace f4m_142805620

// @f4 0x142805630
namespace f4m_142805630 {
class BSImagespaceShaderVLSScatterAccum;

void FUN_142805630(BSImagespaceShaderVLSScatterAccum*)
{
}
}   // namespace f4m_142805630

// @f4 0x142805640
namespace f4m_142805640 {
class BSImagespaceShaderVLSSliceCoord;

void FUN_142805640(BSImagespaceShaderVLSSliceCoord*)
{
}
}   // namespace f4m_142805640

// @f4 0x142805650
namespace f4m_142805650 {
class BSImagespaceShaderVLSSliceInterp;

void FUN_142805650(BSImagespaceShaderVLSSliceInterp*)
{
}
}   // namespace f4m_142805650

// @f4 0x142805660
namespace f4m_142805660 {
class BSImagespaceShaderVLSSliceScatterInterp;

void FUN_142805660(BSImagespaceShaderVLSSliceScatterInterp*)
{
}
}   // namespace f4m_142805660

// @f4 0x142805670
namespace f4m_142805670 {
class BSImagespaceShaderVLSSliceScatterRay;

void FUN_142805670(BSImagespaceShaderVLSSliceScatterRay*)
{
}
}   // namespace f4m_142805670

// @f4 0x142805680
namespace f4m_142805680 {
class BSImagespaceShaderVLSSliceStencil;

void FUN_142805680(BSImagespaceShaderVLSSliceStencil*)
{
}
}   // namespace f4m_142805680

// @f4 0x142805690
namespace f4m_142805690 {
class BSImagespaceShaderVatsTargetDebug;

bool FUN_142805690(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}
}   // namespace f4m_142805690

// @f4 0x1428056a0
namespace f4m_1428056a0 {
struct ShadowMapShaderState_1428056a0 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;

    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            dirtyFlags |= 4;
            arrayMode = mode;
            arraySlice = slice;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct ShadowMapShaderContext_1428056a0 {
    char unknown[0x1b70];
    ShadowMapShaderState_1428056a0 state;
};

extern __declspec(thread) ShadowMapShaderContext_1428056a0* DAT_146a8cb20;
extern ShadowMapShaderContext_1428056a0* DAT_1461ddc68;

struct BSImagespaceShaderCopyShadowMapToArray {
    void FUN_1428056a0();
};

void FUN_142892020(BSImagespaceShaderCopyShadowMapToArray* shader);

void BSImagespaceShaderCopyShadowMapToArray::FUN_1428056a0()
{
    ShadowMapShaderContext_1428056a0* context = DAT_146a8cb20;
    ShadowMapShaderState_1428056a0& renderState = context ? context->state : DAT_1461ddc68->state;
    renderState.SetRenderMode(3);

    context = DAT_146a8cb20;
    ShadowMapShaderState_1428056a0& arrayState = context ? context->state : DAT_1461ddc68->state;
    arrayState.SetArrayMode(0, 0xff);
    FUN_142892020(this);
}
}   // namespace f4m_1428056a0

// @f4 0x142805740
namespace f4m_142805740 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct ShadowMapShaderState_1428056a0 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;

    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            dirtyFlags |= 4;
            arrayMode = mode;
            arraySlice = slice;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct ShadowMapShaderContext_1428056a0 {
    char unknown[0x1b70];
    ShadowMapShaderState_1428056a0 state;
};

extern __declspec(thread) ShadowMapShaderContext_1428056a0* DAT_146a8cb20;
extern ShadowMapShaderContext_1428056a0* DAT_1461ddc68;

struct BSImagespaceShaderCopyShadowMapToArray {
    void FUN_142805740();
};

void FUN_142892020(BSImagespaceShaderCopyShadowMapToArray* shader);

// BSImagespaceShaderCopyStencil::RestoreTechnique in the 2019 PC symbols; placeholder name kept (member without a this parameter in the source)
void BSImagespaceShaderCopyShadowMapToArray::FUN_142805740()
{
    ShadowMapShaderContext_1428056a0* context = DAT_146a8cb20;
    ShadowMapShaderState_1428056a0& renderState = context ? context->state : DAT_1461ddc68->state;
    renderState.SetRenderMode(3);

    context = DAT_146a8cb20;
    ShadowMapShaderState_1428056a0& arrayState = context ? context->state : DAT_1461ddc68->state;
    arrayState.SetArrayMode(0, 0xff);
    FUN_142892020(this);
}
}   // namespace f4m_142805740

// @f4 0x1428057e0
namespace f4m_1428057e0 {
extern "C" __declspec(thread) void* DAT_146a8cb20;   // the thread's render context (TLS + 0xb20)
extern "C" char* DAT_1461ddc68;                       // the main-thread fallback

// The render-context flags the technique touches.  src: reasoned
struct RenderFlags
{
    uint32_t m_u0000;   // 0x000
    char m_pad004[0xa4];
    uint32_t m_u00a8;   // 0x0a8
    uint32_t m_u00ac;   // 0x0ac
    uint32_t m_u00b0;   // 0x0b0
    uint32_t m_u00b4;   // 0x0b4
};

inline RenderFlags* GetRenderFlags()
{
    void* pContext = DAT_146a8cb20;
    if (pContext != NULL)
        return (RenderFlags*)((char*)pContext + 0x1b70);
    return (RenderFlags*)(DAT_1461ddc68 + 0x1b70);
}

class BSShader
{
public:
    virtual ~BSShader() {}

protected:
    void EndTechnique() const;
};

class BSImagespaceShaderCopyWaterMask : public BSShader
{
public:
    virtual void RestoreTechnique(unsigned int auiFormal);
};

// src: PC_PDB_2019 0x1428057e0
void BSImagespaceShaderCopyWaterMask::RestoreTechnique(unsigned int)
{
    RenderFlags* pFlags = GetRenderFlags();
    if (pFlags->m_u00a8 != 3)
    {
        pFlags->m_u0000 |= 4;
        pFlags->m_u00a8 = 3;
    }

    pFlags = GetRenderFlags();
    if (pFlags->m_u00ac != 0 || pFlags->m_u00b4 != 0xff)
    {
        pFlags->m_u0000 |= 4;
        pFlags->m_u00ac = 0;
        pFlags->m_u00b4 = 0xff;
    }

    BSShader::EndTechnique();
}
}   // namespace f4m_1428057e0

// @f4 0x142805880
namespace f4m_142805880 {
struct ShaderState {
    unsigned int dirtyFlags;
    char reserved04[0xA4];
    unsigned int blendMode;
    char reservedAC[0x24];
    unsigned int samplerMode;
};

struct ShaderContext {
    char reserved[0x1B70];
    ShaderState state;
};

struct BSImagespaceShaderDownsampleDepth;
extern __declspec(thread) ShaderContext* DAT_146a8cb20;
extern ShaderContext* DAT_1461ddc68;

void FUN_142892020(BSImagespaceShaderDownsampleDepth* shader);

inline ShaderState& GetShaderState() {
    ShaderContext* context = DAT_146a8cb20;
    if (context) {
        return context->state;
    }
    return DAT_1461ddc68->state;
}

void FUN_142805880(BSImagespaceShaderDownsampleDepth* shader) {
    ShaderState& samplerState = GetShaderState();
    if (samplerState.samplerMode != 1) {
        samplerState.dirtyFlags |= 0x10;
        samplerState.samplerMode = 1;
    }

    ShaderState& blendState = GetShaderState();
    if (blendState.blendMode != 3) {
        blendState.dirtyFlags |= 4;
        blendState.blendMode = 3;
    }
    FUN_142892020(shader);
}
}   // namespace f4m_142805880

// @f4 0x142805910
namespace f4m_142805910 {
struct ShaderRenderState_142805910 {
    uint32_t dirtyFlags;
    char pad04[0xa4];
    int blendMode;          // 0xa8
    char pad_ac[0x24];
    int depthMode;          // 0xd0
};

struct RendererData_142805910 {
    char pad[0x1b70];
    ShaderRenderState_142805910 state;
};

extern __declspec(thread) RendererData_142805910* DAT_146a8cb20;
extern RendererData_142805910* DAT_1461ddc68;

class BSShader {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void RestoreTechnique(uint32_t);
protected:
    void EndTechnique() const throw();
};

class BSImagespaceShaderSSLRBlurH : public BSShader {
public:
    virtual void RestoreTechnique(uint32_t);
};

static inline ShaderRenderState_142805910& GetState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

// src: PC_PDB_2019 0x142805910
void BSImagespaceShaderSSLRBlurH::RestoreTechnique(uint32_t)
{
    EndTechnique();
    ShaderRenderState_142805910& a = GetState();
    if (a.depthMode != 1) {
        a.dirtyFlags |= 0x10;
        a.depthMode = 1;
    }
    ShaderRenderState_142805910& b = GetState();
    if (b.blendMode != 3) {
        b.dirtyFlags |= 4;
        b.blendMode = 3;
    }
}
}   // namespace f4m_142805910

// @f4 0x1428059b0
namespace f4m_1428059b0 {
struct RenderState_1428059b0 {
    uint32_t dirty;             // 0x00
    char pad04[0xa8 - 4];
    uint32_t value_a8;          // 0xa8
    char pada[0xd0 - 0xac];
    uint32_t value_d0;          // 0xd0
};

struct Context_1428059b0 {
    char pad[0x1b70];
    RenderState_1428059b0 state;
};

extern __declspec(thread) Context_1428059b0* DAT_146a8cb20;
extern Context_1428059b0* DAT_1461ddc68;

void FUN_142892020(void* self);

void FUN_1428059b0(void* self)
{
    FUN_142892020(self);
    RenderState_1428059b0& a = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    if (a.value_d0 != 1) {
        a.dirty |= 0x10;
        a.value_d0 = 1;
    }
    RenderState_1428059b0& b = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    if (b.value_a8 != 3) {
        b.dirty |= 4;
        b.value_a8 = 3;
    }
}
}   // namespace f4m_1428059b0

// @f4 0x142805a50
namespace f4m_142805a50 {
struct ShaderState_142805a50 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;
    char unknown2[0x18];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            arrayMode = mode;
            arraySlice = slice;
            dirtyFlags |= 4;
        }
    }
};

struct ShaderContext_142805a50 {
    char unknown[0x1b70];
    ShaderState_142805a50 state;
};

extern __declspec(thread) ShaderContext_142805a50* DAT_146a8cb20;
extern ShaderContext_142805a50* DAT_1461ddc68;

struct BSImagespaceShaderSSLRPrepass {
    void FUN_142805a50();
};

void FUN_142892020(BSImagespaceShaderSSLRPrepass* shader);

void BSImagespaceShaderSSLRPrepass::FUN_142805a50()
{
    ShaderContext_142805a50* context = DAT_146a8cb20;
    ShaderState_142805a50& samplerState = context ? context->state : DAT_1461ddc68->state;
    samplerState.SetSamplerMode(1);

    context = DAT_146a8cb20;
    ShaderState_142805a50& renderState = context ? context->state : DAT_1461ddc68->state;
    renderState.SetRenderMode(3);

    context = DAT_146a8cb20;
    ShaderState_142805a50& arrayState = context ? context->state : DAT_1461ddc68->state;
    arrayState.SetArrayMode(0, 0);
    FUN_142892020(this);
}
}   // namespace f4m_142805a50

// @f4 0x142805b20
namespace f4m_142805b20 {
extern __declspec(thread) char* DAT_146a8cb20;

struct State_142805b20
{
    uint32_t dirty;         // 0x00
    char pad04[0x10];
    uint32_t dirty2;        // 0x14
    char pad18[0x10];
    uint8_t enabled;        // 0x28
    char pad29[0x7f];
    uint32_t mode;          // 0xa8
    char pad_ac[0x24];
    uint32_t sampler;       // 0xd0
    char pad_d4[0x30c];
    void* target;           // 0x3e0
};

extern char* DAT_1461ddc68;

void FUN_142892020(void* self);

struct Owner_142805b20
{
    void FUN_142805b20();
};

void Owner_142805b20::FUN_142805b20()
{
    char* ctx = DAT_146a8cb20;
    State_142805b20* s = (State_142805b20*)(ctx ? ctx + 0x1b70 : DAT_1461ddc68 + 0x1b70);
    if (s->target) {
        s->dirty2 |= 1;
        s->dirty |= 1;
        s->target = 0;
        s->enabled = 0;
    }
    ctx = DAT_146a8cb20;
    s = (State_142805b20*)(ctx ? ctx + 0x1b70 : DAT_1461ddc68 + 0x1b70);
    if (s->sampler != 1) {
        s->dirty |= 0x10;
        s->sampler = 1;
    }
    ctx = DAT_146a8cb20;
    s = (State_142805b20*)(ctx ? ctx + 0x1b70 : DAT_1461ddc68 + 0x1b70);
    if (s->mode != 3) {
        s->dirty |= 4;
        s->mode = 3;
    }
    FUN_142892020(this);
}
}   // namespace f4m_142805b20

// @f4 0x142805bf0
namespace f4m_142805bf0 {
class BSImagespaceShaderVatsTargetDebug;

void FUN_142805bf0(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142805bf0

// @f4 0x142805c00
namespace f4m_142805c00 {
struct Object_142805c00
{
    void FUN_142805c00(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_142805c00::FUN_142805c00(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_142805c00

// @f4 0x142805c10
namespace f4m_142805c10 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142805c10(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142805c10(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_142805c10

// @f4 0x142805cf0
namespace f4m_142805cf0 {
class BSImagespaceShaderVatsTargetDebug;

bool FUN_142805cf0(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}
}   // namespace f4m_142805cf0

// @f4 0x142805d00
namespace f4m_142805d00 {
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

void FUN_142805d00(PointerArray* array, uint16_t newSize)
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
}   // namespace f4m_142805d00

// @f4 0x142805df0
namespace f4m_142805df0 {
struct RenderState {
    uint32_t dirty;
    unsigned char gap04[0x10];
    uint32_t dirtyResources;
    uint32_t dirtySamplers;
    unsigned char gap1c[0x344];
    uint32_t samplerFilter[2];

    void SetSamplerFilter(unsigned slot, unsigned filter) {
        if (samplerFilter[slot] != filter) {
            samplerFilter[slot] = filter;
            dirtySamplers |= 1u << slot;
        }
    }
};

struct RenderContext {
    unsigned char context[0x1b70];
    RenderState state;
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;



void FUN_140aec4b0(void* self, unsigned slot, unsigned mode);
void FUN_142805df0(void* self, unsigned slot, unsigned mode, unsigned filter) {
    FUN_140aec4b0(self, slot, mode);
    RenderContext* local = DAT_146a8cb20;
    RenderState& state = local ? local->state : DAT_1461ddc68->state;
    state.SetSamplerFilter(slot, filter);
}
}   // namespace f4m_142805df0

// @f4 0x142805e90
namespace f4m_142805e90 {
class BSImagespaceShaderVatsTargetDebug;

void FUN_142805e90(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142805e90

// @f4 0x142805ea0
namespace f4m_142805ea0 {
class BSImagespaceShaderCopyShadowMapToArray;

void FUN_142805ea0(BSImagespaceShaderCopyShadowMapToArray*)
{
}
}   // namespace f4m_142805ea0

// @f4 0x142805eb0
namespace f4m_142805eb0 {
class BSImagespaceShaderCopyStencil;

void FUN_142805eb0(BSImagespaceShaderCopyStencil*)
{
}
}   // namespace f4m_142805eb0

// @f4 0x142805ec0
namespace f4m_142805ec0 {
class BSImagespaceShaderCopyWaterMask;

void FUN_142805ec0(BSImagespaceShaderCopyWaterMask*)
{
}
}   // namespace f4m_142805ec0

// @f4 0x142805ed0
namespace f4m_142805ed0 {
class BSImagespaceShaderDownsampleDepth;

void FUN_142805ed0(BSImagespaceShaderDownsampleDepth*)
{
}
}   // namespace f4m_142805ed0

// @f4 0x142805ee0
namespace f4m_142805ee0 {
struct ImageResource;
struct TextureView;
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureBinding {
    TextureView* view;

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct LutInputs {
    TextureBinding* GetTexture(uint32_t index)
    {
        const size_t textureOffset = 0x50;
        return RenderField<TextureBinding*>(this, textureOffset + index * sizeof(TextureBinding*));
    }

    const Float4& GetBlendWeights()
    {
        const size_t weightOffset = 0x20;
        return RenderField<Float4>(this, weightOffset);
    }
};

struct LutManager {
    LutInputs& GetInputs()
    {
        const size_t activeInputsOffset = 0x1a0;
        const size_t defaultInputsOffset = 0x130;
        LutInputs* active = RenderField<LutInputs*>(this, activeInputsOffset);
        if (!active)
            active = &RenderField<LutInputs>(this, defaultInputsOffset);
        return *active;
    }

    LutInputs* GetTextureInputs()
    {
        LutInputs* active = RenderField<LutInputs*>(this, 0x1a0);
        return active ? active : &RenderField<LutInputs>(this, 0x130);
    }
};

struct TextureStage {
    void BindTexture(uint32_t slot, TextureBinding* binding, TextureView* view)
    {
        const size_t viewOffset = 0x3e0;
        const size_t formatOffset = 0x460;
        const size_t dirtyViewsOffset = 0x14;
        const size_t dirtySamplersOffset = 0x18;
        TextureView*& currentView = RenderField<TextureView*>(this, viewOffset + slot * sizeof(view));
        const uint32_t slotMask = 1u << slot;
        if (currentView != view) {
            RenderField<uint32_t>(this, dirtyViewsOffset) |= slotMask;
            currentView = view;
            if (binding) {
                const uint32_t format = binding->GetFormat();
                uint32_t& currentFormat = RenderField<uint32_t>(this, formatOffset + slot * sizeof(format));
                if (currentFormat != format) {
                    currentFormat = format;
                    RenderField<uint32_t>(this, dirtySamplersOffset) |= slotMask;
                }
            }
        }
    }

    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        const size_t addressModesOffset = 0x360;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, addressModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = DAT_146a8cb20;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(DAT_1461ddc68, textureStageOffset);
}

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct BSImagespaceShaderGammaCorrectLUT {
    void FUN_142805ee0(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* DAT_146a8cb18;
extern LutManager* DAT_1467220e8;
extern ShaderBufferLayout* DAT_146732e28;
extern Float4 DAT_146722240;
extern float DAT_143850cb8;
extern float DAT_143850cbc;

ShaderBufferSlot* FUN_141d09a70(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void FUN_141d1ebb0();
void FUN_1428cd9a0(ImageResource* image, int32_t& width, int32_t& height);
void FUN_1428cdad0(ImageResource* image, uint32_t slot);

void BSImagespaceShaderGammaCorrectLUT::FUN_142805ee0(uint32_t)
{
    const size_t imagesOffset = 0x160;
    ImageResource* source = RenderField<ShaderImages*>(this, imagesOffset)->sourceImage;
    if (source)
        FUN_1428cdad0(source, 0);

    TextureBinding* first = DAT_1467220e8->GetTextureInputs()->GetTexture(0);
    TextureView* firstView = first ? first->view : 0;
    GetTextureStage().BindTexture(3, first, firstView);
    GetTextureStage().SetAddressMode(3, 0);
    GetTextureStage().SetFilterMode(3, 1);

    TextureBinding* second = DAT_1467220e8->GetTextureInputs()->GetTexture(1);
    TextureView* secondView = second ? second->view : 0;
    GetTextureStage().BindTexture(4, second, secondView);
    GetTextureStage().SetAddressMode(4, 0);
    GetTextureStage().SetFilterMode(4, 1);

    TextureBinding* third = DAT_1467220e8->GetTextureInputs()->GetTexture(2);
    TextureView* thirdView = third ? third->view : 0;
    GetTextureStage().BindTexture(5, third, thirdView);
    GetTextureStage().SetAddressMode(5, 0);
    GetTextureStage().SetFilterMode(5, 1);

    TextureBinding* fourth = DAT_1467220e8->GetTextureInputs()->GetTexture(3);
    TextureView* fourthView = fourth ? fourth->view : 0;
    GetTextureStage().BindTexture(6, fourth, fourthView);
    GetTextureStage().SetAddressMode(6, 0);
    GetTextureStage().SetFilterMode(6, 1);

    ShaderBufferLayout* layout = DAT_146732e28;
    FUN_141d1ebb0();
    ShaderBufferSlot* slot = FUN_141d09a70(DAT_146a8cb20, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        DAT_146a8cb18->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    int32_t width;
    int32_t height;
    FUN_1428cd9a0(RenderField<ShaderImages*>(this, imagesOffset)->dimensionsSource, width, height);
    float* fallback = &DAT_146722240.x;
    float* dimensions = slot->GetParameter(DAT_146732e28->GetParameterIndex(0), fallback);
    dimensions[0] = DAT_143850cb8;
    dimensions[1] = DAT_143850cbc;
    dimensions[2] = 2.0f / (static_cast<float>(width) * DAT_143850cb8);
    dimensions[3] = 2.0f / (static_cast<float>(height) * DAT_143850cbc);

    float* weights = slot->GetParameter(DAT_146732e28->GetParameterIndex(1), fallback);
    const Float4& blend = DAT_1467220e8->GetInputs().GetBlendWeights();
    weights[0] = blend.x;
    weights[1] = blend.y;
    weights[2] = blend.z;
    weights[3] = blend.w;

    FUN_141d1ebb0();
    if (slot->buffer)
        DAT_146a8cb18->Unmap(slot->buffer);

    FUN_141d1ebb0();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        DAT_146a8cb18->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_142805ee0
