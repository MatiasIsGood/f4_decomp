// src/f4staging/f4blk_142800000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428081e0
namespace f4m_1428081e0 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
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

struct BSImagespaceShaderVLSSliceStencil {
    void FUN_1428081e0(uint32_t technique);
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
extern ShaderBufferLayout* DAT_146732e28;

ShaderBufferSlot* FUN_141d09a70(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void FUN_141d1ebb0();

void BSImagespaceShaderVLSSliceStencil::FUN_1428081e0(uint32_t)
{
    ShaderBufferLayout* layout = DAT_146732e28;
    FUN_141d1ebb0();
    ShaderBufferSlot* slot = FUN_141d09a70(DAT_146a8cb20, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        DAT_146a8cb18->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    uint8_t index = DAT_146732e28->GetParameterIndex(0);
    if (index != UINT8_MAX) {
        float* size = slot->constants + index;
        size[0] = 0.0f;
        size[1] = 0.0f;
        size[2] = 512.0f;
        size[3] = 128.0f;
    }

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
}   // namespace f4m_1428081e0

// @f4 0x142808320
namespace f4m_142808320 {
void* FUN_142891db0(void* object, void* a, void* b, void* c, uint32_t d);

// Calls FUN_142891db0 with every other argument zero.
void* FUN_142808320(void* object)
{
    return FUN_142891db0(object, 0, 0, 0, 0);
}
}   // namespace f4m_142808320

// @f4 0x142808340
namespace f4m_142808340 {
void* FUN_142891db0(void* object, void* a, void* b, void* c, uint32_t d);

// Calls FUN_142891db0 with every other argument zero.
void* FUN_142808340(void* object)
{
    return FUN_142891db0(object, 0, 0, 0, 0);
}
}   // namespace f4m_142808340

// @f4 0x142808360
namespace f4m_142808360 {
void* FUN_142891db0(void* object, void* a, void* b, void* c, uint32_t d);

// Calls FUN_142891db0 with every other argument zero.
void* FUN_142808360(void* object)
{
    return FUN_142891db0(object, 0, 0, 0, 0);
}
}   // namespace f4m_142808360

// @f4 0x142808380
namespace f4m_142808380 {
struct ShaderState_142808380 {
    unsigned dirtyFlags;
    char unknown[0xcc];
    unsigned samplerMode;
};

struct ShaderContext_142808380 {
    char unknown[0x1b70];
    ShaderState_142808380 state;
};

struct BSImagespaceShaderDownsampleDepth;
bool FUN_142891db0(BSImagespaceShaderDownsampleDepth*, unsigned, unsigned, unsigned, unsigned);
extern __declspec(thread) ShaderContext_142808380* DAT_146a8cb20;
extern ShaderContext_142808380* DAT_1461ddc68;
extern unsigned DAT_1438cb3e8;

struct BSImagespaceShaderDownsampleDepth {
    bool FUN_142808380();
};

bool BSImagespaceShaderDownsampleDepth::FUN_142808380()
{
    const bool active = FUN_142891db0(this, 0, 0, 0, 0);
    if (active) {
        ShaderState_142808380& state = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
        const unsigned mode = DAT_1438cb3e8;
        if (state.samplerMode != mode) {
            state.dirtyFlags |= 0x10;
            state.samplerMode = mode;
        }
    }
    return active;
}
}   // namespace f4m_142808380

// @f4 0x1428083f0
namespace f4m_1428083f0 {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xa8 - 0x1c];
    unsigned int depthMode;
    unsigned char depthState[0xc8 - 0xac];
    unsigned int blendMode;
    unsigned char blendState[4];
    unsigned int writeMode;
    unsigned char pipelineBindings[0x360 - 0xd4];
    unsigned addressMode[16];
    unsigned filterMode[16];
    unsigned char otherBindings[0x620 - 0x3e0];
    void* geometryConstantBuffer;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

struct ContextMethods {
    void* deviceMethods[7];
    void (*VSSetConstantBuffers)(void*, unsigned, unsigned, void**);
    void* shaderMethods[7];
    void (*Unmap)(void*, void*, unsigned);
};
struct DeviceContext {
    ContextMethods* methods;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};
struct VertexShaderInfo {
    unsigned char shaderData[0x69];
    unsigned char constantIndex;
};

extern __declspec(thread) RenderPassContext* DAT_146a8cb20;
extern __declspec(thread) DeviceContext* DAT_146a8cb18;
extern RenderPassContext* DAT_1461ddc68;
extern VertexShaderInfo* DAT_146732e10;
extern void* DAT_146732e28;
extern char DAT_1461e0900;
extern float DAT_146722200[];

inline RenderPassState& CurrentPassState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
extern RenderTargetManager DAT_14384fd30;

class BSShader;
extern bool FUN_142891db0(BSShader* self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern void FUN_141d31e50(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern ConstantGroup* FUN_142803d20(void* self, void* apShader, int aeLevel);
extern unsigned int FUN_141d31570(void* self);
extern unsigned int FUN_141d315e0(void* self);
extern void FUN_141d1ebb0();

class BSShader {
public:
    virtual void Destroy();
    unsigned char shaderData[0x110];
};
class BSImagespaceShader : public BSShader {
public:
    unsigned char effectData[0x118];
};
class BSImagespaceShaderSSLRBlurH : public BSImagespaceShader {
public:
    virtual bool SetupTechnique(unsigned int);
};

// src: PC_PDB_2019 0x1428083f0
bool BSImagespaceShaderSSLRBlurH::SetupTechnique(unsigned int)
{
    bool success = FUN_142891db0(this, 0, 0, 0, 0);
    if (!DAT_146732e28)
        return success;
    {
        {
            RenderPassState& state = CurrentPassState();
            if (state.depthMode != 0) {
                state.dirty |= 4;
                state.depthMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.blendMode != 0) {
                state.dirty |= 0x10;
                state.blendMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.writeMode != 2) {
                state.dirty |= 0x10;
                state.writeMode = 2;
            }
        }
        FUN_141d31e50(&DAT_14384fd30, 0, 5, false);
        if (DAT_146732e10->constantIndex != 0xff) {
            ConstantGroup* group = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 0);
            unsigned char index = DAT_146732e10->constantIndex;
            float* constants = index != 0xff ? group->data + index : DAT_146722200;
            constants[0] = (float)FUN_141d31570(&DAT_14384fd30);
            constants[1] = (float)FUN_141d315e0(&DAT_14384fd30);
            FUN_141d1ebb0();
            if (group->buffer)
                DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group->buffer, 0);
            FUN_141d1ebb0();
            RenderPassState& state = CurrentPassState();
            if (group->buffer != state.geometryConstantBuffer) {
                DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 0, 1, &group->buffer);
                state.geometryConstantBuffer = group->buffer;
            }
        }
        FUN_141d31e50(&DAT_14384fd30, 1, 5, false);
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
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    }
    return success;
}
}   // namespace f4m_1428083f0

// @f4 0x1428086a0
namespace f4m_1428086a0 {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xa8 - 0x1c];
    unsigned int depthMode;
    unsigned char depthState[0xc8 - 0xac];
    unsigned int blendMode;
    unsigned char blendState[4];
    unsigned int writeMode;
    unsigned char pipelineBindings[0x360 - 0xd4];
    unsigned addressMode[16];
    unsigned filterMode[16];
    unsigned char otherBindings[0x620 - 0x3e0];
    void* geometryConstantBuffer;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* DAT_146a8cb20;
extern RenderPassContext* DAT_1461ddc68;
extern void* DAT_146732e28;

inline RenderPassState& CurrentPassState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
extern RenderTargetManager DAT_14384fd30;

class BSShader;
extern bool FUN_142891db0(BSShader* self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern void FUN_141d31e50(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);

class BSShader {
public:
    virtual void Destroy();
    unsigned char shaderData[0x110];
};
class BSImagespaceShader : public BSShader {
public:
    unsigned char effectData[0x118];
};
class BSImagespaceShaderSSLRBlurV : public BSImagespaceShader {
public:
    virtual bool SetupTechnique(unsigned int);
};

// src: PC_PDB_2019 0x1428086a0
bool BSImagespaceShaderSSLRBlurV::SetupTechnique(unsigned int)
{
    bool success = FUN_142891db0(this, 0, 0, 0, 0);
    if (!DAT_146732e28)
        return success;
    {
        {
            RenderPassState& state = CurrentPassState();
            if (state.depthMode != 0) {
                state.dirty |= 4;
                state.depthMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.blendMode != 0) {
                state.dirty |= 0x10;
                state.blendMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.writeMode != 2) {
                state.dirty |= 0x10;
                state.writeMode = 2;
            }
        }
        FUN_141d31e50(&DAT_14384fd30, 0, 6, false);
        FUN_141d31e50(&DAT_14384fd30, 1, 5, false);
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
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    }
    return success;
}
}   // namespace f4m_1428086a0

// @f4 0x142808840
namespace f4m_142808840 {
// Sets up the render state for an image-space pass: fills the pass's pixel constants
// (target size, a screen value and three fixed colour rows), binds the constant buffer
// and sets the depth, stencil, raster and sampler states the pass needs.

struct ShaderLayout {
    uint8_t header[0x58];
    uint8_t sizeSlot;
    uint8_t colorSlotA;
    uint8_t colorSlotB;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Device;
struct DeviceOps {
    void* methods[15];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x14];
    uint32_t samplersDirty;
    uint8_t unk1C[0x8c];
    uint32_t depthMode;
    uint32_t stencilMode;
    uint32_t unkB0;
    uint32_t stencilRef;
    uint8_t unkB8[0x10];
    uint32_t alphaBlend;
    uint32_t unkCC;
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    uint8_t unk3E0[0x258];
    void* pixelBuffers[3];

    void SetDepthMode(uint32_t mode)
    {
        if (depthMode != mode) {
            dirty |= 4;
            depthMode = mode;
        }
    }
    void SetStencil(uint32_t mode, uint32_t ref)
    {
        if (stencilMode != mode || stencilRef != ref) {
            dirty |= 4;
            stencilMode = mode;
            stencilRef = ref;
        }
    }
    void SetAlphaBlend(uint32_t mode)
    {
        if (alphaBlend != mode) {
            dirty |= 0x10;
            alphaBlend = mode;
        }
    }
    void SetRasterMode(uint32_t mode)
    {
        if (rasterMode != mode) {
            dirty |= 0x10;
            rasterMode = mode;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            addressMode[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            filterMode[slot] = mode;
        }
    }
    void SetSampler(uint32_t slot, uint32_t address, uint32_t filter)
    {
        SetAddressMode(slot, address);
        SetFilterMode(slot, filter);
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

struct Float2 {
    float x;
    float y;
};

struct ScreenInfo {
    uint8_t unk000[0x170];
    Float2 value;
};

extern __declspec(thread) Renderer* DAT_146a8cb20;
extern __declspec(thread) Device* DAT_146a8cb18;
extern Renderer* DAT_1461ddc68;
extern ShaderLayout* DAT_146732e28;
extern ScreenInfo* DAT_146721ae0;
extern uint32_t DAT_1438cb3e8;
extern char DAT_1461e0900;
extern char DAT_14384fd30;
extern float DAT_1438c9d88;
extern float DAT_1438c9db8;
extern float DAT_1438c9dd0;
extern float DAT_1438c9de8;
extern float DAT_1438c9e00;
extern float DAT_1438c9e30;
extern float DAT_1438c9da0;
extern float DAT_1438c9e18;

bool FUN_142891db0(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
ConstantGroup* FUN_142803c80(void* owner, ShaderLayout* layout, uint32_t index);
uint32_t FUN_141d31570(void* target);
uint32_t FUN_141d315e0(void* target);
void FUN_141d1ebb0();
void FUN_141d31ff0(void* target, uint32_t a, uint32_t b);
void FUN_141d31e50(void* target, uint32_t slot, uint32_t id, uint32_t flags);
void FUN_141d31ac0(void* target);

static inline RenderState& State()
{
    if (DAT_146a8cb20)
        return DAT_146a8cb20->state;
    return DAT_1461ddc68->state;
}

bool FUN_142808840(void* pass)
{
    bool ready = FUN_142891db0(pass, 0, 0, 0, 0);
    if (ready)
        State().SetRasterMode(DAT_1438cb3e8);
    if (DAT_146732e28) {
        ConstantGroup* group = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 0);
        if (DAT_146732e28->sizeSlot != 0xff) {
            float* c = &group->data[DAT_146732e28->sizeSlot];
            c[0] = (float)FUN_141d31570(&DAT_14384fd30);
            c[1] = (float)FUN_141d315e0(&DAT_14384fd30);
            float y = DAT_146721ae0->value.y;
            c[2] = DAT_146721ae0->value.x;
            c[3] = y;
        }
        if (DAT_146732e28->colorSlotA != 0xff) {
            float* c = &group->data[DAT_146732e28->colorSlotA];
            c[0] = DAT_1438c9d88;
            c[1] = DAT_1438c9db8;
            c[2] = DAT_1438c9dd0;
            c[3] = DAT_1438c9de8;
        }
        if (DAT_146732e28->colorSlotB != 0xff) {
            float* c = &group->data[DAT_146732e28->colorSlotB];
            c[0] = DAT_1438c9e00;
            c[1] = DAT_1438c9e30;
            c[2] = DAT_1438c9da0;
            c[3] = DAT_1438c9e18;
        }
        FUN_141d1ebb0();
        if (group->buffer)
            DAT_146a8cb18->ops->unmap(DAT_146a8cb18, group->buffer, 0);
        FUN_141d1ebb0();
        RenderState& state = State();
        if (group->buffer != state.pixelBuffers[0]) {
            DAT_146a8cb18->ops->pixelBuffer(DAT_146a8cb18, 0, 1, group);
            state.pixelBuffers[0] = group->buffer;
        }
        State().SetDepthMode(0);
        State().SetAlphaBlend(0);
        State().SetRasterMode(2);
        FUN_141d31ff0(&DAT_14384fd30, 0, 1);
        FUN_141d31e50(&DAT_14384fd30, 1, 0x1b, 0);
        FUN_141d31e50(&DAT_14384fd30, 2, 0x1d, 0);
        State().SetSampler(0, 0, 0);
        State().SetSampler(1, 0, 0);
        State().SetSampler(2, 0, 2);
        FUN_141d31ac0(&DAT_14384fd30);
        State().SetDepthMode(0);
        State().SetStencil(0xc, 0);
    }
    return ready;
}
}   // namespace f4m_142808840

// @f4 0x142808cd0
namespace f4m_142808cd0 {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState_142808cd0
{
    uint32_t dirtyFlags;           // 0x000
    uint32_t unk004[5];                  // 0x004
    uint32_t samplerChangedMask;           // 0x018
    uint8_t unk01c[0xa8 - 0x1c];
    uint32_t unk0a8;                     // 0x0a8 (flag 4)
    uint8_t unk0ac[0xc8 - 0xac];
    uint32_t unk0c8;                     // 0x0c8 (flag 0x10)
    uint32_t unk0cc;                     // 0x0cc
    uint32_t unk0d0;                     // 0x0d0 (flag 0x10)
    uint8_t unk0d4[0x360 - 0xd4];
    uint32_t samplerWrapModes[16];    // 0x360
    uint32_t samplerFilters[16];     // 0x3a0
    uint8_t unk3e0[0x638 - 0x3e0];
    void* activeShader;                 // 0x638
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext_142808cd0
{
    uint8_t unk0000[0x1b70];
    ShadowState_142808cd0 stateBlock;     // 0x1b70
};

// A compiled shader with its constant buffer.
struct ShaderProgram
{
    void* shader;                        // 0x00
    float* constants;                    // 0x08
};

// The device context the renderer issues its calls through.
class RendererDeviceContext
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void SetShader(void* shader, void* classInstances);              // 0x78
    virtual void SetConstants(int start, int count, ShaderProgram* program); // 0x80
};

// The pass's shader description: the constant slot of each parameter group.
struct PassShaderInfo
{
    uint8_t unk00[0x58];
    uint8_t viewportSlot;                // 0x58
    uint8_t colorScaleSlot;              // 0x59
    uint8_t colorBiasSlot;               // 0x5a
};

// The camera's near and far planes.
struct RenderCameraState
{
    uint8_t unk000[0x170];
    float nearPlane;                     // 0x170
    float farPlane;                      // 0x174
};

extern __declspec(thread) RenderContext_142808cd0* DAT_146a8cb20;
extern __declspec(thread) RendererDeviceContext* DAT_146a8cb18;
extern RenderContext_142808cd0* DAT_1461ddc68;

extern const uint32_t DAT_1438cb3e8;
extern PassShaderInfo* DAT_146732e28;
extern RenderCameraState* DAT_146721ae0;
extern uint8_t DAT_1461e0900;
extern uint8_t DAT_14384fd30;
extern const float DAT_1438c9d88;
extern const float DAT_1438c9db8;
extern const float DAT_1438c9dd0;
extern const float DAT_1438c9de8;
extern const float DAT_1438c9e00;
extern const float DAT_1438c9e30;
extern const float DAT_1438c9da0;
extern const float DAT_1438c9e18;

bool FUN_142891db0(void* pass, void* arg1, void* arg2, void* arg3, int flags);
ShaderProgram* FUN_142803c80(void* cache, PassShaderInfo* info, int flags);
uint32_t FUN_141d31570(void* state);
uint32_t FUN_141d315e0(void* state);
void FUN_141d1ebb0();
void FUN_141d31e50(void* state, int slot, int mode, int flags);

static inline ShadowState_142808cd0* GetShadowState()
{
    RenderContext_142808cd0* context = DAT_146a8cb20;
    return context != NULL ? &context->stateBlock : &DAT_1461ddc68->stateBlock;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->unk0a8 != value)
    {
        state->dirtyFlags |= 4;
        state->unk0a8 = value;
    }
}

static inline void SetShadowStateC8(uint32_t value)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->unk0c8 != value)
    {
        state->dirtyFlags |= 0x10;
        state->unk0c8 = value;
    }
}

static inline void SetShadowStateD0(const uint32_t& value)
{
    ShadowState_142808cd0* state = GetShadowState();
    const uint32_t mode = value;
    if (state->unk0d0 != mode)
    {
        state->dirtyFlags |= 0x10;
        state->unk0d0 = mode;
    }
}

static inline void SetSampler(uint32_t slot, uint32_t addressMode, uint32_t filterMode)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->samplerWrapModes[slot] != addressMode)
    {
        state->samplerChangedMask |= 1 << slot;
        state->samplerWrapModes[slot] = addressMode;
    }
    if (state->samplerFilters[slot] != filterMode)
    {
        state->samplerChangedMask |= 1 << slot;
        state->samplerFilters[slot] = filterMode;
    }
}

// Sets up the pass: its rasterizer state, the shader and its constants
// (viewport size, camera planes, color scale and bias), and the samplers.
bool FUN_142808cd0(void* pass)
{
    const bool ready = FUN_142891db0(pass, NULL, NULL, NULL, 0);
    if (ready)
        SetShadowStateD0(DAT_1438cb3e8);

    if (DAT_146732e28 == NULL)
        return ready;

    ShaderProgram* program = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 0);
    const uint8_t viewportSlot = DAT_146732e28->viewportSlot;
    if (viewportSlot != 0xff)
    {
        float* values = &program->constants[viewportSlot];
        values[0] = static_cast<float>(FUN_141d31570(&DAT_14384fd30));
        values[1] = static_cast<float>(FUN_141d315e0(&DAT_14384fd30));
        const RenderCameraState* camera = DAT_146721ae0;
        const float nearPlane = camera->nearPlane;
        const float farPlane = camera->farPlane;
        values[2] = nearPlane;
        values[3] = farPlane;
    }
    const uint8_t colorScaleSlot = DAT_146732e28->colorScaleSlot;
    if (colorScaleSlot != 0xff)
    {
        float* values = &program->constants[colorScaleSlot];
        values[0] = DAT_1438c9d88;
        values[1] = DAT_1438c9db8;
        values[2] = DAT_1438c9dd0;
        values[3] = DAT_1438c9de8;
    }
    const uint8_t colorBiasSlot = DAT_146732e28->colorBiasSlot;
    if (colorBiasSlot != 0xff)
    {
        float* values = &program->constants[colorBiasSlot];
        values[0] = DAT_1438c9e00;
        values[1] = DAT_1438c9e30;
        values[2] = DAT_1438c9da0;
        values[3] = DAT_1438c9e18;
    }

    FUN_141d1ebb0();
    if (program->shader != NULL)
        DAT_146a8cb18->SetShader(program->shader, NULL);
    FUN_141d1ebb0();

    ShadowState_142808cd0* state = GetShadowState();
    if (program->shader != state->activeShader)
    {
        DAT_146a8cb18->SetConstants(0, 1, program);
        state->activeShader = program->shader;
    }

    SetShadowStateA8(0);
    SetShadowStateC8(0);
    SetShadowStateD0(2);
    FUN_141d31e50(&DAT_14384fd30, 0, 40, 0);
    FUN_141d31e50(&DAT_14384fd30, 1, 4, 0);
    FUN_141d31e50(&DAT_14384fd30, 2, 8, 0);
    FUN_141d31e50(&DAT_14384fd30, 3, 2, 0);
    SetSampler(0, 0, 0);
    SetSampler(1, 0, 2);
    SetSampler(2, 0, 0);
    SetSampler(3, 0, 2);
    return ready;
}
}   // namespace f4m_142808cd0
