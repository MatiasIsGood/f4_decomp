// src/f4staging/f4blk_142890000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14289d410
namespace f4m_14289d410 {
// BSLightingShader, virtual function slot 4: maps the shader constant buffers, sets the
// textures and constants each lighting technique needs for one material, then binds the buffers.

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

// A texture of a material: the renderer's binding sits at +0x38.
struct MaterialTexture {
    TextureBinding* GetBinding()
    {
        const size_t bindingOffset = 0x38;
        return RenderField<TextureBinding*>(this, bindingOffset);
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

// The lighting material (BSLightingShaderMaterialBase and its technique subclasses).
struct LightingMaterial {
    const void* methods;              // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c

    LightingMaterial* GetLinkedMaterial()
    {
        typedef LightingMaterial* (*Method)(LightingMaterial*);
        return static_cast<const Method*>(methods)[9](this);
    }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    float& GetFloat(size_t offset) { return RenderField<float>(this, offset); }
};

struct BSLightingShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x11c); }
    void FUN_14289d410(LightingMaterial* material);
};

struct Renderer;
extern Renderer DAT_1461e0900;
extern ShaderBufferLayout* DAT_146732e10;
extern ShaderBufferLayout* DAT_146732e28;
extern float DAT_146722200[4];
extern float DAT_146722240[4];
extern uint32_t DAT_146721cc4;
extern MaterialTexture* DAT_146541ff8;
extern float DAT_142c48d60;
extern float DAT_142c5fdb4;
extern bool DAT_1438c50a5;
extern uint8_t* DAT_146721b70;

void FUN_141d1ebb0();
ShaderBufferSlot* FUN_141d099e0(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* FUN_141d09a70(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
void FUN_141d20e30(Renderer* renderer, uint32_t slot, uint32_t addressMode, uint32_t filterMode);
void FUN_1428a0500(uint32_t slot, MaterialTexture* texture, LightingMaterial* material, bool srgb);
void FUN_1428a0430(ShaderBufferSlot* slot, uint32_t parameter, const float* values);
void FUN_1428a0650(LightingMaterial* material);
void FUN_14289fa10(ShaderBufferSlot* slot, LightingMaterial* material);

static inline void MapSlot(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedBuffer mapped;
        DAT_146a8cb18->Map(slot->buffer, 0, 4, 0, &mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

static inline MaterialTexture* TextureOrDefault(MaterialTexture* texture)
{
    if (texture)
        return texture;
    return DAT_146541ff8;
}

static inline void BindTextureOrDefault(uint32_t slot, MaterialTexture* const& texture, LightingMaterial* material)
{
    if (texture)
        FUN_1428a0500(slot, texture, material, false);
    else
        FUN_1428a0500(slot, DAT_146541ff8, material, false);
}

static inline void SetPixelFloat2(ShaderBufferSlot* pixel, uint32_t parameter, float x, float y)
{
    float* values = pixel->GetParameter(DAT_146732e28->GetParameterIndex(parameter), DAT_146722240);
    values[0] = x;
    values[1] = y;
}

static inline void SetPixelFloat4(ShaderBufferSlot* pixel, uint32_t parameter, float x, float y, float z, float w)
{
    float* values = pixel->GetParameter(DAT_146732e28->GetParameterIndex(parameter), DAT_146722240);
    values[0] = x;
    values[1] = y;
    values[2] = z;
    values[3] = w;
}

void BSLightingShader::FUN_14289d410(LightingMaterial* material)
{
    ShaderBufferLayout* vertexLayout = DAT_146732e10;
    FUN_141d1ebb0();
    ShaderBufferSlot* vertex = FUN_141d099e0(DAT_146a8cb20, vertexLayout, 1);
    MapSlot(vertex);
    ShaderBufferLayout* pixelLayout = DAT_146732e28;
    FUN_141d1ebb0();
    ShaderBufferSlot* pixel = FUN_141d09a70(DAT_146a8cb20, pixelLayout, 1);
    MapSlot(pixel);

    bool bindBaseTextures = true;
    switch ((GetFlags() >> 8) & 0x3f) {
    case 2:
        FUN_1428a0500(6, material->GetTexture(0xc0), material, false);
        break;
    case 16:
        FUN_1428a0500(4, material->GetTexture(0xc0), material, true);
        BindTextureOrDefault(5, material->GetTexture(0xc8), material);
        FUN_1428a0430(vertex, 10, &material->GetFloat(0xd0));
        FUN_1428a0430(vertex, 11, &material->GetFloat(0xdc));
        SetPixelFloat2(pixel, 0x13, material->GetFloat(0xe8), material->GetTexture(0xc8) ? DAT_142c48d60 : 0.0f);
        break;
    case 1:
        if (LightingMaterial* linked = material->GetLinkedMaterial()) {
            FUN_1428a0500(4, linked->GetTexture(0xc0), material, true);
            BindTextureOrDefault(5, linked->GetTexture(0xc8), material);
            SetPixelFloat2(pixel, 0x13, linked->GetFloat(0xd0), linked->GetTexture(0xc8) ? DAT_142c48d60 : 0.0f);
        }
        break;
    case 3:
        FUN_1428a0500(3, material->GetTexture(0xc0), material, false);
        break;
    case 7:
        FUN_1428a0500(3, material->GetTexture(0xc0), material, false);
        SetPixelFloat2(pixel, 0x14, material->GetFloat(0xcc), material->GetFloat(0xc8));
        break;
    case 5: {
        float r = powf(material->GetFloat(0xc0), DAT_142c5fdb4);
        float g = powf(material->GetFloat(0xc4), DAT_142c5fdb4);
        float b = powf(material->GetFloat(0xc8), DAT_142c5fdb4);
        SetPixelFloat4(pixel, 0x15, r, g, b, material->GetFloat(0xcc));
        break;
    }
    case 6: {
        float r = powf(material->GetFloat(0xc0), DAT_142c5fdb4);
        float g = powf(material->GetFloat(0xc4), DAT_142c5fdb4);
        float b = powf(material->GetFloat(0xc8), DAT_142c5fdb4);
        float* values = pixel->GetParameter(DAT_146732e28->GetParameterIndex(0x15), DAT_146722240);
        values[0] = r;
        values[1] = g;
        values[2] = b;
        break;
    }
    case 8:
    case 19:
        SetPixelFloat4(pixel, 0x18, material->GetFloat(0x180), material->GetFloat(0x184),
                       DAT_1438c50a5 ? DAT_142c48d60 : 0.0f, material->GetFloat(0x188));
        FUN_1428a0650(material);
        if (MaterialTexture* texture = material->GetTexture(0x160))
            FUN_1428a0500(15, texture, material, false);
        bindBaseTextures = false;
        break;
    case 9:
    case 18:
        SetPixelFloat4(pixel, 0x18, material->GetFloat(0xe0), material->GetFloat(0xe4),
                       DAT_1438c50a5 ? DAT_142c48d60 : 0.0f, material->GetFloat(0xe8));
        if ((GetFlags() & 0x3f00) == 0x1200) {
            if (MaterialTexture* texture = material->GetTexture(0xd0))
                FUN_1428a0500(15, texture, material, false);
            FUN_141d20e30(&DAT_1461e0900, 15, 3, 1);
        }
        break;
    }

    if (GetFlags() & 0x40) {
        *pixel->GetParameter(DAT_146732e28->GetParameterIndex(0x15), DAT_146722240) = material->GetFloat(0xb8);
        MaterialTexture* texture = material->GetTexture(0x68);
        TextureBinding* binding;
        TextureView* view;
        if (texture) {
            binding = texture->GetBinding();
            view = binding ? binding->view : 0;
        } else {
            binding = 0;
            view = 0;
        }
        GetTextureStage().BindTexture(15, binding, view);
        GetTextureStage().SetAddressMode(15, 0);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(15, 0);
        stage.SetFilterMode(15, 1);
    }

    if (DAT_146732e28->GetParameterIndex(0x16) != UINT8_MAX) {
        uint8_t* lighting = DAT_146721b70;
        const float ambient = RenderField<float>(lighting, 0x2f8);
        float* first = pixel->GetParameter(DAT_146732e28->GetParameterIndex(0x16), DAT_146722240);
        first[0] = ambient;
        first[1] = 0.0f;
        first[2] = 0.0f;
        first[3] = 0.0f;
        const float ambientScale = RenderField<float>(lighting, 0x2fc);
        float* second = pixel->GetParameter(DAT_146732e28->GetParameterIndex(0x17), DAT_146722240);
        second[0] = ambientScale;
        second[1] = 0.0f;
        second[2] = 0.0f;
        second[3] = 0.0f;
    }

    float* texCoords = vertex->GetParameter(DAT_146732e10->GetParameterIndex(0x15), DAT_146722200);
    texCoords[0] = material->texCoordOffset[DAT_146721cc4].x;
    texCoords[1] = material->texCoordOffset[DAT_146721cc4].y;
    texCoords[2] = material->texCoordScale[DAT_146721cc4].x;
    texCoords[3] = material->texCoordScale[DAT_146721cc4].y;
    FUN_14289fa10(pixel, material);

    float* specular = pixel->GetParameter(DAT_146732e28->GetParameterIndex(0x1b), DAT_146722240);
    specular[0] = material->GetFloat(0xac);
    specular[1] = material->GetFloat(0xb4);
    if (bindBaseTextures) {
        FUN_1428a0500(0, material->GetTexture(0x48), material, false);
        FUN_1428a0500(1, material->GetTexture(0x50), material, false);
        FUN_1428a0500(2, material->GetTexture(0x60), material, false);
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
}   // namespace f4m_14289d410

// @f4 0x14289dd00
namespace f4m_14289dd00 {
class BSShaderMaterial;

class BSLightingShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSLightingShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_14289dd00
