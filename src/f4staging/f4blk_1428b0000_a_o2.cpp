// src/f4staging/f4blk_1428b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1428ba020
namespace f4m_1428ba020 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1428ba020(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1428ba020(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1428ba020

// @f4 0x1428ba060
namespace f4m_1428ba060 {
uint64_t FUN_142890c10(uint64_t, uint64_t);

extern unsigned char DAT_142db3410[];
extern unsigned char DAT_14309ba48[];
extern unsigned char DAT_14309bab8[];
extern uint64_t DAT_1467331b0;

uint64_t FUN_1428ba060(uint64_t arg1)
{
    FUN_142890c10(arg1, reinterpret_cast<uintptr_t>(DAT_142db3410));
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 1;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14309ba48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_14309bab8);
    DAT_1467331b0 = arg1;
    return arg1;
}
}   // namespace f4m_1428ba060

// @f4 0x1428ba0e0
namespace f4m_1428ba0e0 {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& StateB0() { return RenderField<uint32_t>(this, 0xb0); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;
extern uint32_t DAT_1438c9560;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct BSUtilityShader {
    void FUN_1428ba0e0(uint32_t technique);
};

void FUN_142892020(BSUtilityShader* shader);

void BSUtilityShader::FUN_1428ba0e0(uint32_t technique)
{
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    StateOf(DAT_146a8cb20).SetDepthMode(1);
    if ((technique & 0x2000) || (technique & 0x4000)) {
        {
            RenderStateBlock& state = StateOf(DAT_146a8cb20);
            if (state.ModeC0() != 0) {
                state.Dirty() |= 8;
                state.ModeC0() = 0;
            }
        }
        StateOf(DAT_146a8cb20).SetDepthMode(1);
    }
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    FUN_142892020(this);
}
}   // namespace f4m_1428ba0e0

// @f4 0x1428ba800
namespace f4m_1428ba800 {
// BSUtilityShader, virtual function slot 4: maps the shader constant buffers, sets the
// textures and texture coordinate constants of one material, then binds the buffers.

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
};

// A texture of a material: the renderer's binding sits at +0x38.
struct MaterialTexture {
    TextureBinding* GetBinding()
    {
        const size_t bindingOffset = 0x38;
        return RenderField<TextureBinding*>(this, bindingOffset);
    }
};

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

// What a buffer map hands back (D3D11_MAPPED_SUBRESOURCE).
struct MappedBuffer {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedBuffer* mapped)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedBuffer*);
        static_cast<const Method*>(methods)[14](this, buffer, subresource, mapType, mapFlags, mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindVertexConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[7](this, slot, 1, buffer);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* DAT_146a8cb18;

struct Float2 {
    float x;
    float y;
};

// The material drawn by the utility shader.
struct UtilityMaterial {
    const void* methods;              // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c

    int32_t GetFeature()
    {
        typedef int32_t (*Method)(UtilityMaterial*);
        return static_cast<const Method*>(methods)[6](this);
    }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    uint32_t GetAddressMode() { return RenderField<uint32_t>(this, 0x70); }
    float GetAlpha() { return RenderField<float>(this, 0x84); }
    float GetFeatureAlpha() { return RenderField<float>(this, 0xb0); }
    uint8_t GetFeatureAddressMode() { return RenderField<uint8_t>(this, 0xb4); }
};

struct BSUtilityShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x118); }
    void FUN_1428ba800(UtilityMaterial* material);
};

struct Renderer;
extern Renderer DAT_1461e0900;
extern ShaderBufferLayout* DAT_146732e10;
extern ShaderBufferLayout* DAT_146732e28;
extern float DAT_146722200[4];
extern float DAT_146722240[4];
extern uint32_t DAT_146721cc4;

void FUN_141d1ebb0();
ShaderBufferSlot* FUN_141d099e0(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* FUN_141d09a70(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
void FUN_140aec4b0(Renderer* renderer, uint32_t slot, TextureBinding* binding);
void FUN_141d20e30(Renderer* renderer, uint32_t slot, uint32_t addressMode, uint32_t filterMode);

static inline TextureBinding* BindingOf(MaterialTexture* texture)
{
    return texture ? texture->GetBinding() : 0;
}

static inline void MapSlot(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedBuffer mapped;
        DAT_146a8cb18->Map(slot->buffer, 0, 4, 0, &mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

void BSUtilityShader::FUN_1428ba800(UtilityMaterial* material)
{
    ShaderBufferLayout* vertexLayout = DAT_146732e10;
    FUN_141d1ebb0();
    ShaderBufferSlot* vertex = FUN_141d099e0(DAT_146a8cb20, vertexLayout, 1);
    MapSlot(vertex);
    ShaderBufferLayout* pixelLayout = DAT_146732e28;
    FUN_141d1ebb0();
    ShaderBufferSlot* pixel = FUN_141d09a70(DAT_146a8cb20, pixelLayout, 1);
    MapSlot(pixel);

    uint32_t flags = GetFlags();
    if ((flags & 2) && (flags & 0x2040280)) {
        float* texCoords = vertex->GetParameter(DAT_146732e10->GetParameterIndex(0x11), DAT_146722200);
        texCoords[0] = material->texCoordOffset[DAT_146721cc4].x;
        texCoords[1] = material->texCoordOffset[DAT_146721cc4].y;
        texCoords[2] = material->texCoordScale[DAT_146721cc4].x;
        texCoords[3] = material->texCoordScale[DAT_146721cc4].y;
        if (GetFlags() & 0x2040080) {
            FUN_140aec4b0(&DAT_1461e0900, 0, BindingOf(material->GetTexture(0x48)));
            FUN_141d20e30(&DAT_1461e0900, 0, material->GetAddressMode(), 3);
        }
        if (GetFlags() & 0x200) {
            float* alpha = pixel->GetParameter(DAT_146732e28->GetParameterIndex(1), DAT_146722240);
            if (material->GetFeature() == 1) {
                FUN_140aec4b0(&DAT_1461e0900, 1, BindingOf(material->GetTexture(0x58)));
                FUN_141d20e30(&DAT_1461e0900, 1, material->GetFeatureAddressMode(), 3);
                *alpha = material->GetFeatureAlpha();
            } else {
                FUN_140aec4b0(&DAT_1461e0900, 1, BindingOf(material->GetTexture(0x48)));
                FUN_141d20e30(&DAT_1461e0900, 1, material->GetAddressMode(), 3);
                *alpha = material->GetAlpha();
            }
        }
    }

    FUN_141d1ebb0();
    if (vertex->buffer)
        DAT_146a8cb18->Unmap(vertex->buffer);
    if (pixel->buffer)
        DAT_146a8cb18->Unmap(pixel->buffer);
    FUN_141d1ebb0();
    TextureStage& stage = GetTextureStage();
    const uint32_t constantBufferSlot = 1;
    if (vertex->buffer != stage.GetVertexConstantBuffer(constantBufferSlot)) {
        DAT_146a8cb18->BindVertexConstantBuffer(constantBufferSlot, &vertex->buffer);
        stage.GetVertexConstantBuffer(constantBufferSlot) = vertex->buffer;
    }
    if (pixel->buffer != stage.GetPixelConstantBuffer(constantBufferSlot)) {
        DAT_146a8cb18->BindPixelConstantBuffer(constantBufferSlot, &pixel->buffer);
        stage.GetPixelConstantBuffer(constantBufferSlot) = pixel->buffer;
    }
}
}   // namespace f4m_1428ba800

// @f4 0x1428bab40
namespace f4m_1428bab40 {
class BSShaderMaterial;

class BSUtilityShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSUtilityShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_1428bab40
