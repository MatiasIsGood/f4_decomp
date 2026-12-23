// src/f4staging/f4blk_1428c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8040
namespace f4m_1428c8040 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};
extern void* DAT_14309d838[];
void FUN_141c65180(Object* apThis);

Object* FUN_1428c8040(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_14309d838;
	apThis->u30 = 0x3f800000;
	apThis->u34 = 0x3f800000;
	apThis->u38 = 0x3f800000;
	apThis->u3c = 0x3f800000;
	return apThis;
}
}   // namespace f4m_1428c8040

// @f4 0x1428c8090
namespace f4m_1428c8090 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1428c7e40();

void FUN_1428c8090(void)
{
    FUN_1428c7e40();
    return;
}
}   // namespace f4m_1428c8090

// @f4 0x1428c80b0
namespace f4m_1428c80b0 {
struct MemoryManager;
class NiPSysModifier;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141c65250(NiPSysModifier* modifier);

NiPSysModifier* FUN_1428c80b0(NiPSysModifier* modifier, uint32_t flags)
{
    FUN_141c65250(modifier);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, modifier, false);
    }
    return modifier;
}
}   // namespace f4m_1428c80b0

// @f4 0x1428c8110
namespace f4m_1428c8110 {
struct NiRTTI;
extern const NiRTTI DAT_146733310;

class BSPSysLODModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysLODModifier::GetRTTI() const
{
    return &DAT_146733310;
}
}   // namespace f4m_1428c8110

// @f4 0x1428c8120
namespace f4m_1428c8120 {
// A float kept in a one-member struct.
struct FUN_1428c8120_Value
{
    float value;
};

// Reasoned: sets the value at 0x188, keeping the old one at 0x18c.
struct FUN_1428c8120_Object
{
    void FUN_1428c8120(float value);

    uint8_t unk000[0x188];
    FUN_1428c8120_Value current;  // 0x188
    FUN_1428c8120_Value previous; // 0x18c
};

void FUN_1428c8120_Object::FUN_1428c8120(float value)
{
    FUN_1428c8120_Value old = current;
    current.value = value;
    previous = old;
}
}   // namespace f4m_1428c8120

// @f4 0x1428c8140
namespace f4m_1428c8140 {
void FUN_1428c8140(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x190) = value;
}
}   // namespace f4m_1428c8140

// @f4 0x1428c8290
namespace f4m_1428c8290 {
extern uint8_t DAT_14309d9a8[];
extern uint8_t DAT_14309da40[];
extern uint8_t DAT_14309da58[];
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);
extern void FUN_142890d10(uint64_t);
extern void FUN_142891bf0(void);
extern void FUN_1428ce190(uint64_t);

void FUN_1428c8290(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_14309d9a8);
  argument1[2] = reinterpret_cast<uint64_t>(DAT_14309da40);
  argument1[0x23] = reinterpret_cast<uint64_t>(DAT_14309da58);
  FUN_142891bf0();
  if (argument1[0x45] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0x45));
    *(uint32_t *)(argument1 + 0x47) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x47));
  FUN_141b11250((uint64_t)(argument1 + 0x45));
  if (argument1[0x42] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0x42));
    *(uint32_t *)(argument1 + 0x44) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x44));
  FUN_141b11250((uint64_t)(argument1 + 0x42));
  if (argument1[0x3f] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0x3f));
    *(uint32_t *)(argument1 + 0x41) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x41));
  FUN_141b11250((uint64_t)(argument1 + 0x3f));
  if (argument1[0x3c] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0x3c));
    *(uint32_t *)(argument1 + 0x3e) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x3e));
  FUN_141b11250((uint64_t)(argument1 + 0x3c));
  FUN_1428ce190((uint64_t)(argument1 + 0x23));
  FUN_142890d10((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1428c8290

// @f4 0x1428c83d0
namespace f4m_1428c83d0 {
// Sets up an image-space shader's technique: when the technique begins, the renderer state takes the image-space
// alpha-blend write mode (marking it dirty, bit 0x10, when it changes) and depth testing is switched off (dirty bit 4
// when it was on).
// Paired with the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0); Fallout 4's body differs and is
// written from the game's code.


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (namespace, type, member and enumerator names)
namespace BSGraphics
{
    enum AlphaBlendWriteMode
    {
        ALPHA_BLEND_WRITE_MODE_DISABLED = 0,
        ALPHA_BLEND_WRITE_MODE_RGB = 1,
        ALPHA_BLEND_WRITE_MODE_RGBA = 2
    };

    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED = 0,
        DEPTH_STENCIL_DEPTH_MODE_TEST = 1,
        DEPTH_STENCIL_DEPTH_MODE_WRITE = 2,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE = 3
    };

    struct RendererShadowState
    {
        int uiDirty;                                    // 000
        uint8_t unknown004[0xA4];
        DepthStencilDepthMode eDepthStencilDepthMode;   // 0A8
        uint8_t unknown0AC[0x24];
        AlphaBlendWriteMode eAlphaBlendWriteMode;       // 0D0
    };

    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* DAT_1461ddc68;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern BSGraphics::AlphaBlendWriteMode DAT_1438cb3e8;          // BSImagespaceShader::kAlphaBlendWriteMode (src: PDB 1.10.155)

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    // src: PDB 1.10.155 (function name)
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* context = DAT_146a8cb20;
        return context ? context->ShadowState : DAT_1461ddc68->ShadowState;
    }
}

// src: RTTI (BSShader)
class BSShader
{
public:
    // BSShader::BeginTechnique (src: PDB 1.10.155)
    bool FUN_142891db0(uint32_t vertexShader, uint32_t hullShader, uint32_t domainShader, uint32_t pixelShader);
};

// src: RTTI (BSImagespaceShader)
class BSImagespaceShader : public BSShader
{
public:
    bool SetupTechnique(uint32_t);
};

// src: PDB 1.10.155 (function name)
bool BSImagespaceShader::SetupTechnique(uint32_t)
{
    bool ready = FUN_142891db0(0, 0, 0, 0);
    if (ready) {
        BSGraphics::RendererShadowState& blendState = BSGraphics::GetRendererShadowState();
        BSGraphics::AlphaBlendWriteMode writeMode = DAT_1438cb3e8;
        if (blendState.eAlphaBlendWriteMode != writeMode) {
            blendState.uiDirty |= 0x10;
            blendState.eAlphaBlendWriteMode = writeMode;
        }
        BSGraphics::RendererShadowState& depthState = BSGraphics::GetRendererShadowState();
        if (depthState.eDepthStencilDepthMode != BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED) {
            depthState.uiDirty |= 4;
            depthState.eDepthStencilDepthMode = BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED;
        }
    }
    return ready;
}
}   // namespace f4m_1428c83d0

// @f4 0x1428c8490
namespace f4m_1428c8490 {
struct DebugShaderState_1428c8490 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    char unknown1[0x24];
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
};

struct DebugShaderContext_1428c8490 {
    char unknown[0x1b70];
    DebugShaderState_1428c8490 state;
};

extern __declspec(thread) DebugShaderContext_1428c8490* DAT_146a8cb20;
extern DebugShaderContext_1428c8490* DAT_1461ddc68;

struct BSImagespaceShaderVatsTargetDebug {
    void FUN_1428c8490();
};

void FUN_142892020(BSImagespaceShaderVatsTargetDebug* shader);

void BSImagespaceShaderVatsTargetDebug::FUN_1428c8490()
{
    DebugShaderContext_1428c8490* context = DAT_146a8cb20;
    DebugShaderState_1428c8490& samplerState = context ? context->state : DAT_1461ddc68->state;
    samplerState.SetSamplerMode(1);

    context = DAT_146a8cb20;
    DebugShaderState_1428c8490& renderState = context ? context->state : DAT_1461ddc68->state;
    renderState.SetRenderMode(3);

    FUN_142892020(this);
}
}   // namespace f4m_1428c8490

// @f4 0x1428c8520
namespace f4m_1428c8520 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetVertexConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x620;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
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

struct ImageResource;
struct ShaderResource;

struct BSImagespaceShader {
    void FUN_1428c8520(uint32_t technique);
};

struct RenderTargetInfo {
    uint32_t width;
    uint32_t height;
    uint8_t rest[24];
};

struct RendererState {
    RenderTargetInfo targets[1];
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct ShaderConstantStore {
    Float4* GetVertexConstants()
    {
        return RenderField<Float4*>(this, 0x30);
    }

    Float4* GetPixelConstants()
    {
        return RenderField<Float4*>(this, 0x40);
    }
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }

    uint8_t GetVertexParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x68;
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

    void BindVertexConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[7](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* DAT_146a8cb18;
extern ShaderBufferLayout* DAT_146732e28;
extern ShaderBufferLayout* DAT_146732e10;
extern ShaderConstantStore* DAT_146733330;
extern RendererState DAT_14384fd30;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
int32_t FUN_1428cda60(ImageResource* image);
void FUN_1428cdad0(ImageResource* image, uint32_t slot);
void FUN_1428cdcb0(ShaderResource* resource, uint32_t slot);
void FUN_141d31ac0(RendererState* state);
void FUN_141d31b20(RendererState* state);
ShaderBufferSlot* FUN_141d099e0(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);

ShaderBufferSlot* FUN_141d09a70(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void FUN_141d1ebb0();

static inline void MapBuffer(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedResource mapped;
        DAT_146a8cb18->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

static inline void StoreConstant(const Float4& value, float* target)
{
    target[0] = value.x;
    target[1] = value.y;
    target[2] = value.z;
    target[3] = value.w;
}

void BSImagespaceShader::FUN_1428c8520(uint32_t)
{
    ImageResource** images = RenderField<ImageResource**>(this, 0x160);
    RendererState* renderer = &DAT_14384fd30;
    int32_t targetIndex = FUN_1428cda60(images[0]);
    float width = static_cast<float>(static_cast<uint32_t>(static_cast<float>(renderer->targets[targetIndex].width) * DAT_143850cb8));
    if (!(width > 1.0f))
        width = 1.0f;
    float halfTexelX = 0.5f / width;
    float height = static_cast<float>(static_cast<uint32_t>(static_cast<float>(renderer->targets[targetIndex].height) * DAT_143850cbc));
    if (!(height > 1.0f))
        height = 1.0f;
    float halfTexelY = 0.5f / height;

    ShaderBufferLayout* vertexLayout = DAT_146732e10;
    FUN_141d1ebb0();
    ShaderBufferSlot* vertexSlot = FUN_141d099e0(DAT_146a8cb20, vertexLayout, 2);
    MapBuffer(vertexSlot);
    ShaderBufferLayout* pixelLayout = DAT_146732e28;
    FUN_141d1ebb0();
    ShaderBufferSlot* pixelSlot = FUN_141d09a70(DAT_146a8cb20, pixelLayout, 2);
    MapBuffer(pixelSlot);

    uint8_t index = DAT_146732e10->GetVertexParameterIndex(0);
    if (index != UINT8_MAX) {
        float* offset = vertexSlot->constants + index;
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = halfTexelX;
        offset[3] = halfTexelY;
    }
    for (uint32_t i = 1; i < RenderField<uint32_t>(this, 0x1f0); ++i) {
        uint8_t vertexIndex = DAT_146732e10->GetVertexParameterIndex(i);
        if (vertexIndex != UINT8_MAX)
            StoreConstant(DAT_146733330->GetVertexConstants()[static_cast<int32_t>(i) - 1], vertexSlot->constants + vertexIndex);
    }
    for (int32_t i = 0; static_cast<uint32_t>(i) < RenderField<uint32_t>(this, 0x208); ++i) {
        uint8_t pixelIndex = DAT_146732e28->GetParameterIndex(i);
        if (pixelIndex != UINT8_MAX)
            StoreConstant(DAT_146733330->GetPixelConstants()[i], pixelSlot->constants + pixelIndex);
    }

    FUN_141d1ebb0();
    if (vertexSlot->buffer)
        DAT_146a8cb18->Unmap(vertexSlot->buffer);
    if (pixelSlot->buffer)
        DAT_146a8cb18->Unmap(pixelSlot->buffer);

    FUN_141d1ebb0();
    const uint32_t constantBufferSlot = 2;
    TextureStage& stage = GetTextureStage();
    GpuBuffer*& vertexBinding = stage.GetVertexConstantBuffer(constantBufferSlot);
    if (vertexSlot->buffer != vertexBinding) {
        DAT_146a8cb18->BindVertexConstantBuffer(constantBufferSlot, &vertexSlot->buffer);
        vertexBinding = vertexSlot->buffer;
    }
    GpuBuffer*& pixelBinding = stage.GetPixelConstantBuffer(constantBufferSlot);
    if (pixelSlot->buffer != pixelBinding) {
        DAT_146a8cb18->BindPixelConstantBuffer(constantBufferSlot, &pixelSlot->buffer);
        pixelBinding = pixelSlot->buffer;
    }

    for (uint32_t i = 0; i < RenderField<uint32_t>(this, 0x220); ++i) {
        ImageResource* image = RenderField<ImageResource**>(this, 0x160)[RenderField<uint32_t>(this, 0x1bc) + i];
        if (image)
            FUN_1428cdad0(image, i);
    }
    if (RenderField<bool>(this, 0x1c0))
        FUN_141d31ac0(renderer);
    else
        FUN_141d31b20(renderer);
    for (uint32_t i = 0; i < RenderField<uint32_t>(this, 0x238); ++i) {
        ShaderResource* resource = RenderField<ShaderResource**>(this, 0x178)[i];
        if (resource)
            FUN_1428cdcb0(resource, i);
    }
}
}   // namespace f4m_1428c8520

// @f4 0x1428c8920
namespace f4m_1428c8920 {
struct Object_1428c8920 {
    char pad00[0x160];
    void** passes;       // 160
    char pad168[0xb8];
    uint32_t count;      // 220
};
void FUN_1428cdd90(void* pass, uint32_t index);

// Runs FUN_1428cdd90 on each pass (they start at index 1) that exists.
void FUN_1428c8920(Object_1428c8920* object)
{
    for (uint32_t i = 0; i < object->count; ++i) {
        void* pass = object->passes[i + 1];
        if (pass) {
            FUN_1428cdd90(pass, i);
        }
    }
}
}   // namespace f4m_1428c8920

// @f4 0x1428c8980
namespace f4m_1428c8980 {
class ImageSpaceTexture
{
public:
    void SetCSTextureToDevice(unsigned int slot);  // src: PC_PDB_2019 0x1428cdbd0
};

namespace BSGraphics
{
    // src: reasoned names for the compute shader's constant buffer and mapped data.
    class ConstantGroup
    {
    public:
        ID3D11Buffer* buffer;
        float* data;
    };

    class ComputeShader
    {
    public:
        std::aligned_storage<0x68, 8>::type shaderState;
        uint8_t constantOffsets[32];  // src: reasoned name for the constant register lookup.
    };

    enum ConstantGroupLevel
    {
        kGeometry = 2  // src: reasoned name for the per-dispatch constant group.
    };

    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x1428c9120
        ConstantGroup* GetShaderConstantGroup(ComputeShader* shader, ConstantGroupLevel level);
    };

    void CheckCurrentThread();  // src: PC_PDB_2019 0x141d1ebb0
}

struct ImageSpaceConstant
{
    float values[4];  // src: reasoned name for the four components of a shader constant.
};

class ImageSpaceShaderParam
{
public:
    std::aligned_storage<0x40, 8>::type parameterState;
    ImageSpaceConstant* pixelConstants;  // src: reasoned name from the shader parameter setters.
};

extern BSGraphics::ComputeShader* DAT_146732e30;
extern BSGraphics::Renderer DAT_1461e0900;
extern ImageSpaceShaderParam* DAT_146733330;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

// src: PC_PDB_2019 base and member layouts of BSImagespaceShader.
class BSShader
{
protected:
    bool BeginTechniqueCS(unsigned int technique);  // src: PC_PDB_2019 0x142891fb0

private:
    virtual void ReloadShaders(bool reloadAll);  // src: PC_PDB_2019 0x142891430
    std::aligned_storage<0x110, 8>::type shaderState;
};

class ImageSpaceEffect
{
protected:
    std::aligned_storage<0x48, 8>::type effectState;
    ImageSpaceTexture** textures;
    std::aligned_storage<0x54, 4>::type textureState;
    unsigned int firstTexture;
    std::aligned_storage<0x8, 8>::type effectFlags;
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    virtual void SetupComputeShaderResources(bool aUpdateConstantBuffers);

private:
    const char* pTechniqueName;
    const char* pFXFilename;
    unsigned int uiVersion;
    unsigned char ucMinTempRegisters;
    struct ConstantNames : BSTArrayHeapAllocator, BSTArrayBase {};
    ConstantNames VertexConstantNamesA;
    ConstantNames PixelConstantNamesA;
    ConstantNames TextureNamesA;
    ConstantNames VSTextureNamesA;
};

// src: PC_PDB_2019 0x1428c8980
void BSImagespaceShader::SetupComputeShaderResources(bool aUpdateConstantBuffers)
{
    BeginTechniqueCS(0);
    if (!DAT_146732e30)
        return;

    unsigned int textureIndex = 0;
    if (aUpdateConstantBuffers)
    {
        BSGraphics::ConstantGroup* group =
            DAT_1461e0900.GetShaderConstantGroup(DAT_146732e30, BSGraphics::kGeometry);
        unsigned int index = 0;
        if (index < PixelConstantNamesA.size)
        {
            // Q14: Advance the source byte offset separately from the register index.
            size_t sourceOffset = 0;
            do
            {
                uint8_t offset = DAT_146732e30->constantOffsets[index];
                if (offset != UINT8_MAX)
                {
                    const uint8_t* constants =
                        reinterpret_cast<const uint8_t*>(DAT_146733330->pixelConstants);
                    float* destination = group->data + offset;
                    const ImageSpaceConstant& source =
                        *reinterpret_cast<const ImageSpaceConstant*>(constants + sourceOffset);
                    destination[0] = source.values[0];
                    destination[1] = source.values[1];
                    destination[2] = source.values[2];
                    destination[3] = source.values[3];
                }

                ++index;
                sourceOffset += sizeof(ImageSpaceConstant);
            } while (index < PixelConstantNamesA.size);
        }

        BSGraphics::CheckCurrentThread();
        if (group->buffer)
            DAT_146a8cb18->Unmap(group->buffer, 0);

        BSGraphics::CheckCurrentThread();
        DAT_146a8cb18->CSSetConstantBuffers(BSGraphics::kGeometry, 1, &group->buffer);
    }

    for (; textureIndex < TextureNamesA.size; ++textureIndex)
    {
        ImageSpaceTexture* texture = textures[firstTexture + textureIndex];
        if (texture)
            texture->SetCSTextureToDevice(textureIndex);
    }
}
}   // namespace f4m_1428c8980

// @f4 0x1428c8b00
namespace f4m_1428c8b00 {
void FUN_142891430();

void FUN_1428c8b00(void)
{
    FUN_142891430();
    return;
}
}   // namespace f4m_1428c8b00

// @f4 0x1428c8b10
namespace f4m_1428c8b10 {
void FUN_1400431d0(void* buffer, uint32_t size, const char* text);

// Writes "Imagespace" into the buffer.
void FUN_1428c8b10(void* unused1, void* unused2, void* buffer, uint32_t size)
{
    FUN_1400431d0(buffer, size, "Imagespace");
}
}   // namespace f4m_1428c8b10

// @f4 0x1428c8d90
namespace f4m_1428c8d90 {
struct RenderView
{
	char unk00[0x0C];
	bool clearTarget;
	char unk0D[0x10 - 0x0D];
	float clearColor[4];
	char unk20[0x80 - 0x20];
	uint32_t width;
	uint32_t height;
};

struct PassObject;

struct PassObjectVtbl
{
	char unk00[0x38];
	void (*Apply)(PassObject* self, uint32_t mode);
};

struct PassObject
{
	PassObjectVtbl* vtbl;
};

struct PassHolder
{
	void* unk00;
	PassObject* pass;
};

struct RenderOwner;

struct RenderOwnerVtbl
{
	char unk00[0x68];
	void (*SetDefaultPass)(RenderOwner* self, bool useDefault);
	void (*Begin)(RenderOwner* self);
	void (*End)(RenderOwner* self);
};

struct RenderOwner
{
	RenderOwnerVtbl* vtbl;
};

struct RenderTargetSet
{
	char unk000[0x48];
	void** targets;
	char unk050[0xA4 - 0x50];
	uint32_t targetCount;
};

extern RenderView* DAT_146733330;
extern RenderView DAT_146733340;
extern bool DAT_146541f91;
extern char DAT_1461e0900;
extern char DAT_14384fd30;
extern void* DAT_146732e30;
extern const float DAT_142c48d60;

int FUN_1428cda60(void* target);
void FUN_141d0b770(void* renderer, float r, float g, float b, float a);
void FUN_141d0b8b0(void* renderer);
void FUN_141d0b800(void* renderer);
void FUN_141d318b0(void* state, int slot, int value, int mode);
void FUN_141d327f0(void* state, uint32_t slot, int value);
void FUN_141d100e0(void* renderer, void* target, uint32_t width, uint32_t height, int mode);
void FUN_14287fbb0();

void FUN_1428c8d90(RenderTargetSet* self, RenderView* view, void* unused, uint32_t mode, PassHolder* holder)
{
	DAT_146733330 = view ? view : &DAT_146733340;
	int target = FUN_1428cda60(self->targets[0]);
	bool clear = DAT_146733330->clearTarget;
	if (target == 0 && DAT_146541f91)
	{
		clear = true;
		FUN_141d0b770(&DAT_1461e0900, 0.0f, 0.0f, 0.0f, DAT_142c48d60);
	}
	else if (DAT_146733330->clearTarget)
	{
		RenderView* current = DAT_146733330;
		FUN_141d0b770(&DAT_1461e0900, current->clearColor[0], current->clearColor[1], current->clearColor[2], current->clearColor[3]);
	}
	if (clear)
	{
		FUN_141d318b0(&DAT_14384fd30, 0, target, 0);
		FUN_141d0b8b0(&DAT_1461e0900);
	}
	FUN_141d318b0(&DAT_14384fd30, 0, -1, 3);

	RenderOwner* owner = (RenderOwner*)((char*)self - 0x118);
	owner->vtbl->Begin(owner);
	PassObject* pass = holder ? holder->pass : 0;
	owner->vtbl->SetDefaultPass(owner, pass == 0);
	if (!DAT_146732e30)
		return;
	for (uint32_t i = 0; i < self->targetCount; ++i)
		FUN_141d327f0(&DAT_14384fd30, i, FUN_1428cda60(self->targets[i]));
	if (pass)
		pass->vtbl->Apply(pass, mode);
	FUN_141d100e0(&DAT_1461e0900, DAT_146732e30, DAT_146733330->width, DAT_146733330->height, 1);
	owner->vtbl->End(owner);
	for (uint32_t i = 0; i < self->targetCount; ++i)
		FUN_141d327f0(&DAT_14384fd30, i, -1);
	if (clear || DAT_146733330->clearTarget != clear)
		FUN_141d0b800(&DAT_1461e0900);
	DAT_146733330 = 0;
	FUN_14287fbb0();
}
}   // namespace f4m_1428c8d90

// @f4 0x1428c8fb0
namespace f4m_1428c8fb0 {
extern void* DAT_146733320;
void FUN_142891450(void*, void*);

void FUN_1428c8fb0(void* apArg1)
{
    FUN_142891450(apArg1, DAT_146733320);
}
}   // namespace f4m_1428c8fb0

// @f4 0x1428c8fd0
namespace f4m_1428c8fd0 {
class BSShader {
public:
    virtual ~BSShader();
    char pad[0x110];
protected:
    void DeleteShaders();
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
protected:
    virtual void Shutdown();
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
protected:
    virtual void Shutdown();
};

// src: PC_PDB_2019 0x1428c8fd0
void BSImagespaceShader::Shutdown() {
    DeleteShaders();
}
}   // namespace f4m_1428c8fd0

// @f4 0x1428c8ff0
namespace f4m_1428c8ff0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1428c8ff0(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428c8ff0
