// src/f4staging/f4blk_142800000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142807740
namespace f4m_142807740 {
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

struct BSImagespaceShaderVLSSliceScatterInterp {
    void FUN_142807740(uint32_t technique);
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

void BSImagespaceShaderVLSSliceScatterInterp::FUN_142807740(uint32_t)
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
        size[0] = 512.0f;
        size[1] = 128.0f;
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
}   // namespace f4m_142807740
