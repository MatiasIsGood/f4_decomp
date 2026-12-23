// src/f4staging/f4blk_142880000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142885060
namespace f4m_142885060 {
// BSEffectShaderMaterial::DoIsCopy  // src: PDB 1.10.155
// Layout of the fields this comparison touches; the game type is defined in the
// shared headers' source tree, only the needed fields are reproduced here.
struct BSEffectShaderMaterial {
    char base[0x38];
    float kFalloffDataR;
    float kFalloffDataG;
    float kFalloffDataB;
    float kFalloffDataA;
    float kBaseColorR;
    float kBaseColorG;
    float kBaseColorB;
    float kBaseColorA;
    char textures[0x28];
    float fSoftFalloffDepth;
    float fBaseColorScale;
    const char* strTextureFilename;
    const char* strGrayscaleTextureFilename;
    const char* strEnvmapFilename;
    const char* strEnvmapMaskFilename;
    const char* strNormalFilename;
    float fEnvmapScale;
    unsigned char ucTextureClampMode;
    unsigned char ucLightingInfluence;
    unsigned char ucEnvmapMinLOD;
};

bool FUN_142885060(const BSEffectShaderMaterial* a, const BSEffectShaderMaterial* b)
{
    return fabsf(a->kFalloffDataR - b->kFalloffDataR) < 0.001f
        && fabsf(a->kFalloffDataG - b->kFalloffDataG) < 0.001f
        && fabsf(a->kFalloffDataB - b->kFalloffDataB) < 0.001f
        && fabsf(a->kFalloffDataA - b->kFalloffDataA) < 0.001f
        && fabsf(a->fSoftFalloffDepth - b->fSoftFalloffDepth) <= 0.001f
        && fabsf(a->kBaseColorR - b->kBaseColorR) < 0.001f
        && fabsf(a->kBaseColorG - b->kBaseColorG) < 0.001f
        && fabsf(a->kBaseColorB - b->kBaseColorB) < 0.001f
        && fabsf(a->kBaseColorA - b->kBaseColorA) < 0.001f
        && fabsf(a->fBaseColorScale - b->fBaseColorScale) <= 0.001f
        && a->ucTextureClampMode == b->ucTextureClampMode
        && a->ucLightingInfluence == b->ucLightingInfluence
        && a->ucEnvmapMinLOD == b->ucEnvmapMinLOD
        && fabsf(a->fEnvmapScale - b->fEnvmapScale) <= 0.001f
        && a->strTextureFilename == b->strTextureFilename
        && a->strGrayscaleTextureFilename == b->strGrayscaleTextureFilename
        && a->strEnvmapFilename == b->strEnvmapFilename
        && a->strNormalFilename == b->strNormalFilename
        && a->strEnvmapMaskFilename == b->strEnvmapMaskFilename;
}
}   // namespace f4m_142885060

// @f4 0x1428855a0
#pragma push_macro("WITH_STATE")
namespace f4m_1428855a0 {
// Sets up one effect-shader pass from a technique value: picks the shaders, fills the
// pass constants (screen scale, a few optional vectors and arrays), sets blend and sampler
// state for the technique and uploads the constant buffers.

struct EffectPass {
    uint8_t unk00[0x118];
    uint32_t technique;
};

struct PixelLayout {
    uint8_t unk00[0x69];
    uint8_t screenSlot;
    uint8_t unk6A[4];
    uint8_t flagSlot;
    uint8_t vectorSlot;
    uint8_t arraySlot;
    uint8_t arrayExtraSlot;
};

struct VertexLayout {
    uint8_t unk00[0x74];
    uint8_t scaleSlot;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct ScreenInfo {
    uint8_t unk000[0x170];
    float x;
    float y;
};

struct Device;
struct DeviceOps {
    void* methods0[7];
    void (*vertexBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
    void* methods1[7];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x10];
    uint32_t texturesDirty;
    uint32_t samplersDirty;
    uint8_t unk1C[0xe];
    uint8_t flagA;
    uint8_t unk2B[0x7d];
    uint32_t depthMode;
    uint8_t unkAC[0x18];
    uint32_t modeC4;
    uint8_t unkC8[8];
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    void* textures[16];
    uint8_t unk460[0x1c0];
    void* vertexBuffers[3];
    void* pixelBuffers[3];

    void SetFlagA(uint8_t value)
    {
        if (value != flagA) {
            dirty |= 0x20;
            flagA = value;
        }
    }
    void SetModeC4(uint32_t mode)
    {
        if (modeC4 != mode) {
            dirty |= 8;
            modeC4 = mode;
        }
    }
    void SetRasterModeB(uint32_t mode)
    {
        if (rasterMode != mode) {
            rasterMode = mode;
            dirty |= 0x10;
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
    void ClearTexture(uint32_t slot)
    {
        if (textures[slot] != 0) {
            texturesDirty |= 1u << slot;
            textures[slot] = 0;
        }
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

extern __declspec(thread) Renderer* DAT_146a8cb20;
extern __declspec(thread) Device* DAT_146a8cb18;
extern Renderer* DAT_1461ddc68;
extern VertexLayout* DAT_146732e10;
extern PixelLayout* DAT_146732e28;
extern ScreenInfo* DAT_146721ae0;
extern __declspec(align(16)) Vec4 DAT_146721d30;
extern float DAT_146721d40[];
extern float DAT_146721e40[];
extern float DAT_146722240[4];
extern char DAT_146721bc8;
extern char DAT_146721bc9;
extern float DAT_146721bcc;
extern float DAT_146721be0;
extern float DAT_146721cd0;
extern float DAT_146721cd4;
extern uint32_t DAT_14384fd50;
extern uint32_t DAT_14384fd54;
extern char DAT_1461e0900;
extern char DAT_14384fd30;

uint32_t FUN_1428df990(uint32_t technique);
uint32_t FUN_1428df9a0(uint32_t technique);
bool FUN_142891db0(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
ConstantGroup* FUN_142803d20(void* owner, VertexLayout* layout, uint32_t index);
ConstantGroup* FUN_142803c80(void* owner, PixelLayout* layout, uint32_t index);
void FUN_141d357d0(void* owner, float x, float y, float z, float w);
void FUN_141d32090(void* target, uint32_t a, uint32_t b, uint32_t c);
void FUN_141d1ebb0();

#define WITH_STATE(call) { RenderState* st; if (DAT_146a8cb20) st = &DAT_146a8cb20->state; else st = &DAT_1461ddc68->state; st->call; }

bool FUN_1428855a0(EffectPass* pass, uint32_t technique)
{
    uint32_t vertexShader = FUN_1428df990(technique);
    uint32_t pixelShader = FUN_1428df9a0(technique);
    uint32_t wantsVector = technique & 0x8000000;
    if (wantsVector > 0 && DAT_146721d30.x == 0.0f)
        return false;
    bool ready = FUN_142891db0(pass, vertexShader, 0, 0, pixelShader);
    if (ready) {
        pass->technique = technique;
        ConstantGroup* vertexGroup = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 0);
        ConstantGroup* pixelGroup = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 0);
        uint8_t flag = !((pass->technique >> 29) & 1);
        WITH_STATE(SetFlagA(flag))
        if (DAT_146732e10->scaleSlot != 0xff) {
            float w = (float)DAT_14384fd50;
            float h = (float)DAT_14384fd54;
            float* c = vertexGroup->data + DAT_146732e10->scaleSlot;
            c[0] = 1.0f;
            c[1] = w / h;
        }
        if (wantsVector) {
            float* vec = DAT_146732e28->vectorSlot != 0xff ? pixelGroup->data + DAT_146732e28->vectorSlot : DAT_146722240;
            *(Vec4*)vec = DAT_146721d30;
            uint32_t count = (uint32_t)DAT_146721d30.x;
            uint32_t bytes = count << 4;
            float* arr = DAT_146732e28->arraySlot != 0xff ? pixelGroup->data + DAT_146732e28->arraySlot : DAT_146722240;
            memcpy_s(arr, bytes, DAT_146721d40, bytes);
            if (count == 1) {
                FUN_141d357d0(&DAT_1461e0900, fabsf(arr[0]), arr[1], arr[2], arr[3]);
                WITH_STATE(SetModeC4(1))
            }
            if (DAT_146732e28->arrayExtraSlot != 0xff)
                memcpy_s(pixelGroup->data + DAT_146732e28->arrayExtraSlot, bytes, DAT_146721e40, bytes);
        }
        if (technique & 0x100000) {
            float* t = DAT_146732e28->flagSlot != 0xff ? pixelGroup->data + DAT_146732e28->flagSlot : DAT_146722240;
            t[0] = DAT_146721bc8 ? 1.0f : 0.0f;
            t[1] = DAT_146721bc9 ? 1.0f : 0.0f;
            t[2] = DAT_146721bcc;
            t[3] = DAT_146721be0;
        }
        if (technique & 0x1000) {
            float* __restrict t = DAT_146722240;
            if (DAT_146732e28->screenSlot != 0xff)
                t = pixelGroup->data + DAT_146732e28->screenSlot;
            float y = DAT_146721ae0->y;
            float x = DAT_146721ae0->x;
            float d = y - x;
            t[1] = x;
            DAT_146721cd0 = x;
            t[2] = d;
            DAT_146721cd4 = y;
            FUN_141d32090(&DAT_14384fd30, 3, 1, 0);
            RenderState* st;
            if (DAT_146a8cb20)
                st = &DAT_146a8cb20->state;
            else
                st = &DAT_1461ddc68->state;
            st->SetAddressMode(3, 0);
            st->SetFilterMode(3, 0);
        }
        uint32_t current = pass->technique;
        if (current & 4)
            WITH_STATE(SetFilterMode(0, 3))
        else if (!(current & 0x1000))
            WITH_STATE(ClearTexture(0))
        if (technique & 0x10000000)
            WITH_STATE(SetRasterModeB(1))
        else if (technique & 0x40000000)
            WITH_STATE(SetRasterModeB(2))
        FUN_141d1ebb0();
        if (vertexGroup->buffer)
            DAT_146a8cb18->ops->unmap(DAT_146a8cb18, vertexGroup->buffer, 0);
        if (pixelGroup->buffer)
            DAT_146a8cb18->ops->unmap(DAT_146a8cb18, pixelGroup->buffer, 0);
        FUN_141d1ebb0();
        RenderState* state = DAT_146a8cb20 ? &DAT_146a8cb20->state : &DAT_1461ddc68->state;
        if (pixelGroup->buffer != state->pixelBuffers[0]) {
            DAT_146a8cb18->ops->pixelBuffer(DAT_146a8cb18, 0, 1, pixelGroup);
            state->pixelBuffers[0] = pixelGroup->buffer;
        }
        FUN_141d1ebb0();
        state = DAT_146a8cb20 ? &DAT_146a8cb20->state : &DAT_1461ddc68->state;
        if (vertexGroup->buffer != state->vertexBuffers[0]) {
            DAT_146a8cb18->ops->vertexBuffer(DAT_146a8cb18, 0, 1, vertexGroup);
            state->vertexBuffers[0] = vertexGroup->buffer;
        }
    }
    return ready;
}
}   // namespace f4m_1428855a0
#pragma pop_macro("WITH_STATE")

// @f4 0x142885b20
namespace f4m_142885b20 {
// BSEffectShader, virtual function slot 4: sets the textures, sampler states and shader
// constants of one effect material before it is drawn.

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

    uint32_t& FilterMode(uint32_t slot)
    {
        const size_t filterModesOffset = 0x3a0;
        return RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(uint32_t));
    }

    uint32_t& DirtySamplers()
    {
        const size_t dirtySamplersOffset = 0x18;
        return RenderField<uint32_t>(this, dirtySamplersOffset);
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

    void SetParameter(uint8_t index, float* fallback, const float& value)
    {
        *GetParameter(index, fallback) = value;
    }
};

struct GraphicsDevice {
    const void* methods;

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

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

// The effect material (BSEffectShaderMaterial).
struct EffectMaterial {
    void* vtable;                     // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c
    uint32_t hash;                    // 2c
    uint32_t hashExtra;               // 30
    uint32_t unknown34;               // 34
    Float4 falloff;                   // 38
    Float4 baseColor;                 // 48
    MaterialTexture* textures[5];     // 58: base, grayscale, greyscale palette, environment, environment mask
    float softDepth;                  // 80
    float baseColorScale;             // 84
    MaterialTexture* lightingTextures[5]; // 88
    float environmentScale;           // b0
    uint8_t baseAddressMode;          // b4
    uint8_t alphaReference;           // b5
    uint8_t greyscaleAddressMode;     // b6

    Float2* GetTexCoordOffsets() { return texCoordOffset; }
    Float2* GetTexCoordScales() { return texCoordScale; }
    Float4& GetFalloff() { return falloff; }
    Float4& GetBaseColor() { return baseColor; }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    const float& GetSoftDepth() { return softDepth; }
    const float& GetBaseColorScale() { return baseColorScale; }
    const float& GetEnvironmentScale() { return environmentScale; }
    uint8_t GetBaseAddressMode() { return baseAddressMode; }
    uint8_t GetAlphaReference() { return alphaReference; }
    uint8_t GetGreyscaleAddressMode() { return greyscaleAddressMode; }
};
struct BSEffectShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x118); }
    void FUN_142885b20(EffectMaterial* material);
};

struct Renderer;
extern Renderer DAT_1461e0900;
struct ShaderState;
extern ShaderState DAT_14384fd30;
extern ShaderBufferLayout* DAT_146732e10;
extern ShaderBufferLayout* DAT_146732e28;
extern Float4 DAT_146722200;
extern Float4 DAT_146722240;
extern uint32_t DAT_146721cc4;
extern float DAT_146721cd0;
extern float DAT_146721cd4;
extern int32_t DAT_146721bd4;
extern float DAT_142c5fdb4;
extern float DAT_142c5b73c;

void FUN_140aec4b0(Renderer* renderer, uint32_t slot, TextureBinding* binding);
void FUN_142888e20(Renderer* renderer, uint32_t slot, TextureBinding* binding, uint8_t addressMode);
ShaderBufferSlot* FUN_142803d20(Renderer* renderer, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* FUN_142803c80(Renderer* renderer, ShaderBufferLayout* layout, int32_t bank);
void FUN_141d31ff0(ShaderState* state, uint32_t slot, uint32_t target);
void FUN_141d31e50(ShaderState* state, uint32_t slot, int32_t target, int32_t face);
void FUN_141d1ebb0();

static inline TextureBinding* BindingOf(MaterialTexture* texture)
{
    return texture ? texture->GetBinding() : 0;
}

void BSEffectShader::FUN_142885b20(EffectMaterial* material)
{
    uint32_t flags = GetFlags();
    if (flags & 0x200) {
        if (!(flags & 0x800000)) {
            FUN_140aec4b0(&DAT_1461e0900, 1, BindingOf(material->GetTexture(0x50)));
            TextureStage& stage = GetTextureStage();
            stage.SetAddressMode(1, 3);
            stage.SetFilterMode(1, 3);
        }
        if (GetFlags() & 0x20000) {
            FUN_140aec4b0(&DAT_1461e0900, 2, BindingOf(material->GetTexture(0x48)));
            TextureStage& stage = GetTextureStage();
            stage.SetAddressMode(2, 3);
            if (stage.FilterMode(2) != 3) {
                stage.FilterMode(2) = 3;
                stage.DirtySamplers() |= 1u << 2;
            }
        }
        return;
    }

    ShaderBufferSlot* vertex = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 1);
    float* vertexFallback = &DAT_146722200.x;
    if (GetFlags() & 4) {
        if (MaterialTexture* base = material->GetTexture(0x58)) {
            TextureBinding* binding = base->GetBinding();
            uint32_t mode = material->GetBaseAddressMode();
            GetTextureStage().BindTexture(0, binding, binding ? binding->view : 0);
            GetTextureStage().SetAddressMode(0, mode);
        }
        float* texCoords = vertex->GetParameter(DAT_146732e10->GetParameterIndex(0x17), vertexFallback);
        texCoords[0] = material->GetTexCoordOffsets()[DAT_146721cc4].x;
        texCoords[1] = material->GetTexCoordOffsets()[DAT_146721cc4].y;
        texCoords[2] = material->GetTexCoordScales()[DAT_146721cc4].x;
        texCoords[3] = material->GetTexCoordScales()[DAT_146721cc4].y;
    }
    flags = GetFlags();
    if ((flags & 0x2000) || (flags & 0x4000)) {
        MaterialTexture* greyscale = material->GetTexture(0x60);
        TextureBinding* binding;
        TextureView* view;
        if (greyscale) {
            binding = greyscale->GetBinding();
            view = binding ? binding->view : 0;
        } else {
            binding = 0;
            view = 0;
        }
        GetTextureStage().BindTexture(4, binding, view);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(4, 0);
        stage.SetFilterMode(4, 1);
    }

    ShaderBufferSlot* pixel = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 1);
    float* pixelFallback = &DAT_146722240.x;
    ShaderBufferLayout* pixelLayout = DAT_146732e28;
    Float4* color = reinterpret_cast<Float4*>(pixel->GetParameter(pixelLayout->GetParameterIndex(0x12), pixelFallback));
    if (GetFlags() & 0x2000) {
        *color = material->GetBaseColor();
        pixel->SetParameter(pixelLayout->GetParameterIndex(0x13), pixelFallback, material->GetBaseColorScale());
        pixelLayout = DAT_146732e28;
    } else {
        color->x = material->baseColor.x * material->baseColorScale;
        color->y = material->baseColor.y * material->baseColorScale;
        color->z = material->baseColor.z * material->baseColorScale;
        color->w = material->baseColor.w;
    }
    Float4 linear;
    linear.x = powf(color->x, DAT_142c5fdb4);
    linear.y = powf(color->y, DAT_142c5fdb4);
    linear.z = powf(color->z, DAT_142c5fdb4);
    linear.w = color->w;
    *color = linear;
    uint8_t alphaIndex = pixelLayout->GetParameterIndex(0x14);
    if (alphaIndex != UINT8_MAX) {
        float* alphaParams = pixel->constants + alphaIndex;
        alphaParams[0] = fabsf((float)material->GetAlphaReference() * DAT_142c5b73c);
        if (GetFlags() & 0x1000) {
            ShaderBufferLayout* vertexLayout = DAT_146732e10;
            alphaParams[1] = DAT_146721cd0 * DAT_146721cd4 / material->GetSoftDepth();
            vertex->SetParameter(vertexLayout->GetParameterIndex(0x16), vertexFallback, material->GetSoftDepth());
        }
    }
    if (GetFlags() & 0x200010) {
        float* falloff = vertex->GetParameter(DAT_146732e10->GetParameterIndex(0x15), vertexFallback);
        const Float4& source = material->GetFalloff();
        falloff[0] = source.x;
        falloff[1] = source.y;
        falloff[2] = source.z;
        falloff[3] = source.w;
    }
    if (GetFlags() & 0x80000) {
        FUN_142888e20(&DAT_1461e0900, 5, BindingOf(material->GetTexture(0x68)), material->GetGreyscaleAddressMode());
        TextureStage& greyscale = GetTextureStage();
        greyscale.SetAddressMode(5, 0);
        greyscale.SetFilterMode(5, 1);
        FUN_140aec4b0(&DAT_1461e0900, 7, BindingOf(material->GetTexture(0x70)));
        TextureStage& environment = GetTextureStage();
        environment.SetAddressMode(7, 3);
        environment.SetFilterMode(7, 1);
        FUN_140aec4b0(&DAT_1461e0900, 1, BindingOf(material->GetTexture(0x78)));
        TextureStage& mask = GetTextureStage();
        mask.SetAddressMode(1, 3);
        mask.SetFilterMode(1, 1);
        pixel->SetParameter(DAT_146732e28->GetParameterIndex(0x15), pixelFallback, material->GetEnvironmentScale());
    }
    if (GetFlags() & 0x1000000) {
        FUN_141d31ff0(&DAT_14384fd30, 8, 8);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(8, 3);
        stage.SetFilterMode(8, 1);
        *pixel->GetParameter(DAT_146732e28->GetParameterIndex(0x1a), pixelFallback) = 512.0f;
    }
    if (GetFlags() & 0x400000) {
        FUN_140aec4b0(&DAT_1461e0900, 7, BindingOf(material->GetTexture(0x70)));
        TextureStage& environment = GetTextureStage();
        environment.SetAddressMode(7, 3);
        environment.SetFilterMode(7, 3);
        FUN_140aec4b0(&DAT_1461e0900, 1, BindingOf(material->GetTexture(0x78)));
        TextureStage& mask = GetTextureStage();
        mask.SetAddressMode(1, 3);
        mask.SetFilterMode(1, 3);
        pixel->SetParameter(DAT_146732e28->GetParameterIndex(0x15), pixelFallback, material->GetEnvironmentScale());
    }
    if (GetFlags() & 0x100000) {
        FUN_141d31e50(&DAT_14384fd30, 6, DAT_146721bd4, 0);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(6, 0);
        stage.SetFilterMode(6, 3);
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
}   // namespace f4m_142885b20
