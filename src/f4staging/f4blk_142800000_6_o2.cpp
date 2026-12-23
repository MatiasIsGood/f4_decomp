// src/f4staging/f4blk_142800000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142806410
namespace f4m_142806410 {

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

struct BSImagespaceShaderGammaCorrectResize {
    void FUN_142806410(uint32_t technique);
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

struct ImageResource;

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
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
extern Float4 DAT_146722240;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
void FUN_1428cdad0(ImageResource* image, uint32_t slot);

ShaderBufferSlot* FUN_141d09a70(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void FUN_141d1ebb0();

void BSImagespaceShaderGammaCorrectResize::FUN_142806410(uint32_t)
{
    const size_t imagesOffset = 0x160;
    ImageResource* source = RenderField<ShaderImages*>(this, imagesOffset)->sourceImage;
    if (source)
        FUN_1428cdad0(source, 0);

    ShaderBufferLayout* layout = DAT_146732e28;
    FUN_141d1ebb0();
    ShaderBufferSlot* slot = FUN_141d09a70(DAT_146a8cb20, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        DAT_146a8cb18->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    float* fallback = &DAT_146722240.x;
    float* scale = slot->GetParameter(DAT_146732e28->GetParameterIndex(0), fallback);
    scale[0] = DAT_143850cb8;
    scale[1] = DAT_143850cbc;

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
}   // namespace f4m_142806410

// @f4 0x142806570
namespace f4m_142806570 {
class BSImagespaceShaderHUDGlassClear;

void FUN_142806570(BSImagespaceShaderHUDGlassClear*)
{
}
}   // namespace f4m_142806570

// @f4 0x142806580
namespace f4m_142806580 {
struct MarkerColor {
  float r, g, b, a;
};
struct MarkerLayout {
  unsigned char shaderData[0x58];
  unsigned char offsets[0x18];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  MarkerColor &at(unsigned char offset) {
    return *reinterpret_cast<MarkerColor *>(data + offset);
  }
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct DirtyMask {
  unsigned bits;
  void set(unsigned slot) { bits |= 1u << slot; }
};
struct MarkerBindings {
  char header[0x14];
  unsigned textureDirty;
  DirtyMask stateDirty;
  char rasterState[0x3a0 - 0x1c];
  unsigned textureMode[16];

  void *textures[16];
  unsigned minMip[16];
  char otherBindings[0x630 - 0x4a0];
  void *vertex;
  void *otherVertexBuffers[2];
  void *pixel;
};
struct MarkerRenderer {
  char rendererData[0x1b70];
  MarkerBindings bindings;
};

extern MarkerRenderer *DAT_1461ddc68;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern __declspec(thread) MarkerRenderer *DAT_146a8cb20;
extern MarkerLayout *DAT_146732e10, *DAT_146732e28;
extern MarkerColor DAT_146722240, DAT_146722200;
extern void FUN_141d1ebb0();
extern ConstantGroup *FUN_141d099e0(MarkerRenderer *, MarkerLayout *, unsigned);
extern ConstantGroup *FUN_141d09a70(MarkerRenderer *, MarkerLayout *, unsigned);

static inline MarkerBindings &currentBindings() {
  return DAT_146a8cb20 ? DAT_146a8cb20->bindings : DAT_1461ddc68->bindings;
}

static inline void mapConstants(ConstantGroup &group) {
  if (group.buffer) {
    MappedResource mapped;
    DAT_146a8cb18->methods->Map(DAT_146a8cb18, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }
}
static inline void unmapConstants(ConstantGroup &group) {
  if (group.buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group.buffer, 0);
}

struct MarkerTexture {
  void *view;
  char resource[0x34];
  unsigned char currentMipLevel;
};
struct BSRenderPass;
struct BSImagespaceShaderHUDGlassMarkers {
  char shaderState[0x240];
  MarkerTexture *texture;
  float scale[2];
  MarkerColor color;
  void SetupGeometry(BSRenderPass *pass);
};

// src: RTTI BSImagespaceShaderHUDGlassMarkers, geometry setup virtual.
void BSImagespaceShaderHUDGlassMarkers::SetupGeometry(BSRenderPass *pass) {
  MarkerLayout *layout = DAT_146732e10;
  FUN_141d1ebb0();
  ConstantGroup &vertex = *FUN_141d099e0(DAT_146a8cb20, layout, 2);
  mapConstants(vertex);
  layout = DAT_146732e28;
  FUN_141d1ebb0();
  ConstantGroup &pixel = *FUN_141d09a70(DAT_146a8cb20, layout, 2);
  mapConstants(pixel);
  unsigned char slot = DAT_146732e10->offsets[16];
  MarkerColor &uv = slot != 255 ? vertex.at(slot) : DAT_146722200;
  uv.r = scale[0];
  uv.g = scale[1];
  slot = DAT_146732e28->offsets[0];
  MarkerColor &color = slot != 255 ? pixel.at(slot) : DAT_146722240;
  color.r = this->color.r;
  color.g = this->color.g;
  color.b = this->color.b;
  color.a = this->color.a;
  FUN_141d1ebb0();
  unmapConstants(vertex);
  unmapConstants(pixel);
  FUN_141d1ebb0();
  MarkerBindings &state = currentBindings();
  if (vertex.buffer != state.vertex) {
    DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &vertex.buffer);
    state.vertex = vertex.buffer;
  }
  if (pixel.buffer != state.pixel) {
    DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &pixel.buffer);
    state.pixel = pixel.buffer;
  }
  MarkerBindings &mode = currentBindings();
  if (mode.textureMode[0] != 1) {
    mode.stateDirty.set(0);
    mode.textureMode[0] = 1;
  }
  MarkerTexture *value = texture;
  const unsigned slotIndex = 0;
  void *resource = value ? value->view : 0;
  MarkerBindings &pipeline = currentBindings();
  if (pipeline.textures[slotIndex] != resource) {
    pipeline.textureDirty |= 1u << slotIndex;
    pipeline.textures[slotIndex] = resource;
    if (value && pipeline.minMip[slotIndex] != value->currentMipLevel) {
      pipeline.minMip[slotIndex] = value->currentMipLevel;
      pipeline.stateDirty.set(slotIndex);
    }
  }
}
}   // namespace f4m_142806580

// @f4 0x142806840
namespace f4m_142806840 {
class BSImagespaceShaderSSLRBlurH;

void FUN_142806840(BSImagespaceShaderSSLRBlurH*)
{
}
}   // namespace f4m_142806840

// @f4 0x142806850
namespace f4m_142806850 {
class BSImagespaceShaderSSLRBlurV;

void FUN_142806850(BSImagespaceShaderSSLRBlurV*)
{
}
}   // namespace f4m_142806850

// @f4 0x142806860
namespace f4m_142806860 {
class BSImagespaceShaderSSLRPrepass;

void FUN_142806860(BSImagespaceShaderSSLRPrepass*)
{
}
}   // namespace f4m_142806860

// @f4 0x142806870
namespace f4m_142806870 {
class BSImagespaceShaderSSLRRaytracing;

void FUN_142806870(BSImagespaceShaderSSLRRaytracing*)
{
}
}   // namespace f4m_142806870
