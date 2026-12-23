// src/f4staging/f4blk_142870000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142877080
namespace f4m_142877080 {
class BSShaderMaterial;

class BSDFCompositeShader {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFCompositeShader::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142877080

// @f4 0x142877090
namespace f4m_142877090 {
class BSShaderMaterial;

class BSDFCompositeShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFCompositeShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142877090

// @f4 0x142877750
namespace f4m_142877750 {
// Selects the technique of an image-space pass, fills its shader constants and binds its
// textures and render states.  src: reasoned name

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

// The renderer's view of a texture.
struct RendererTexture {
    void* resource;
    uint8_t textureData[0x34];
    uint8_t samplerFlags;
};

struct NiTexture : NiRefObject {
    uint8_t textureHeader[0x24];
    RendererTexture* rendererTexture;
};

struct StringEntry {
    StringEntry* next;
    uint32_t references;
    uint32_t flags;
};

struct TextureName {
    StringEntry* entry;
};

struct PassMaterial {
    uint8_t materialHeader[0x10];
    TextureName baseTexture;
    TextureName maskTexture;
    uint8_t unknown20[8];
    TextureName overlayTexture;
    TextureName noiseTexture;
    uint8_t unknown38[0x10];
    TextureName blendTexture;
    uint8_t unknown50[0x10];
    void* overlayController;
    uint8_t unknown68[0x54];
    float strength;
    uint8_t unknownC0[7];
    uint8_t sampleCount;
    bool additive;
    uint8_t unknownC9[2];
    bool skipDepthTest;
    bool fullScreen;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Shader {
    uint8_t shaderHeader[0x58];
    uint8_t constantIndex[0x10];
};

struct DeviceContext {
    virtual long QueryInterface(void*, void**);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void GetDevice(void**);
    virtual long GetPrivateData(void*, uint32_t*, void*);
    virtual long SetPrivateData(void*, uint32_t, const void*);
    virtual long SetPrivateDataInterface(void*, void*);
    virtual void VSSetConstantBuffers(uint32_t start, uint32_t count, void* const* buffers);
    virtual void PSSetShaderResources(uint32_t start, uint32_t count, void* const* views);
    virtual void PSSetShader(void*, void* const*, uint32_t);
    virtual void PSSetSamplers(uint32_t start, uint32_t count, void* const* samplers);
    virtual void VSSetShader(void*, void* const*, uint32_t);
    virtual void DrawIndexed(uint32_t, uint32_t, int32_t);
    virtual void Draw(uint32_t, uint32_t);
    virtual long Map(void*, uint32_t, uint32_t, uint32_t, void*);
    virtual void Unmap(void* resource, uint32_t subresource);
    virtual void PSSetConstantBuffers(uint32_t start, uint32_t count, void* const* buffers);
};

struct RendererState {
    uint32_t dirtyStates;
    uint32_t unknown04[4];
    uint32_t dirtyTextures;
    uint32_t dirtySamplers;
    uint8_t unknown1C[0x8c];
    uint32_t depthStencilMode;
    uint8_t unknownAC[0x10];
    uint32_t stencilMode;
    uint8_t unknownC0[8];
    uint32_t blendMode;
    uint32_t unknownCC;
    uint32_t alphaBlendWrite;
    uint8_t unknownD4[0x28c];
    uint32_t addressModes[16];
    uint32_t filterModes[16];
    void* textures[16];
    uint32_t textureSamplerFlags[16];
    uint8_t unknown4A0[0x180];
    void* vertexConstantBuffers[3];
    void* pixelConstantBuffers[3];

    void SetDepthStencilMode(uint32_t mode) {
        if (depthStencilMode != mode) {
            dirtyStates |= 4;
            depthStencilMode = mode;
        }
    }
    void SetStencilMode(uint32_t mode) {
        if (stencilMode != mode) {
            stencilMode = mode;
            dirtyStates |= 8;
        }
    }
    void SetBlendMode(uint32_t mode) {
        if (blendMode != mode) {
            blendMode = mode;
            dirtyStates |= 0x10;
        }
    }
    void SetAlphaBlendWrite(uint32_t enabled) {
        if (alphaBlendWrite != enabled) {
            dirtyStates |= 0x10;
            alphaBlendWrite = enabled;
        }
    }
    void SetTexture(uint32_t slot, void* resource, RendererTexture* texture) {
        if (textures[slot] != resource) {
            dirtyTextures |= 1 << slot;
            textures[slot] = resource;
            if (texture) {
                uint32_t flags = texture->samplerFlags;
                if (textureSamplerFlags[slot] != flags) {
                    textureSamplerFlags[slot] = flags;
                    dirtySamplers |= 1 << slot;
                }
            }
        }
    }
    void SetSamplerModes(uint32_t slot, uint32_t addressMode, uint32_t filterMode) {
        if (addressModes[slot] != addressMode) {
            dirtySamplers |= 1 << slot;
            addressModes[slot] = addressMode;
        }
        if (filterModes[slot] != filterMode) {
            dirtySamplers |= 1 << slot;
            filterModes[slot] = filterMode;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode) {
        if (addressModes[slot] != mode) {
            dirtySamplers |= 1 << slot;
            addressModes[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode) {
        if (filterModes[slot] != mode) {
            dirtySamplers |= 1 << slot;
            filterModes[slot] = mode;
        }
    }
};

struct RenderContext {
    uint8_t contextState[0x1b70];
    RendererState state;
};
extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern __declspec(thread) DeviceContext* DAT_146a8cb18;
extern RenderContext* DAT_1461ddc68;

inline RendererState& GetState() {
    RenderContext* context = DAT_146a8cb20;
    if (context)
        return context->state;
    return DAT_1461ddc68->state;
}

inline void* GetResource(RendererTexture* texture) {
    return texture ? texture->resource : 0;
}

struct ImageSpaceSettings {
    uint8_t settingsHeader[0x2f8];
    float effectStrength;
    uint8_t unknown2FC[0x24];
    NiTexture* defaultNoiseTexture;
};
extern ImageSpaceSettings* DAT_146721b70;
extern float DAT_146721bac;

extern Shader* DAT_146732e10;
extern Shader* DAT_146732e28;
extern uint8_t DAT_1461e0900;
extern uint8_t DAT_14384fd30;
extern float DAT_143850cb8;
extern float DAT_143850cbc;

uint32_t FUN_1428deb50(uint32_t technique);
uint32_t FUN_1428deb60(uint32_t technique);
ConstantGroup* FUN_142803d20(void* renderer, Shader* shader, uint32_t mode);
ConstantGroup* FUN_142803c80(void* renderer, Shader* shader, uint32_t mode);
uint32_t FUN_141d31570(void* target);
uint32_t FUN_141d315e0(void* target);
void FUN_141d31ff0(void* target, uint32_t index, uint32_t count);
void FUN_141d1ebb0();
uint32_t FUN_14289c9f0(RendererTexture* texture);
void FUN_140125320(TextureName* name, const char* value);

template <class T>
inline T Min(T a, T b) {
    return a >= b ? b : a;
}

template <class T>
inline T Max(T a, T b) {
    return a > b ? a : b;
}

inline RendererTexture* GetRendererTexture(NiTexture* texture) {
    return texture ? texture->rendererTexture : 0;
}

// A reference-counted texture pointer.
struct TexturePointer {
    NiTexture* object;

    RendererTexture* GetRendererTexture() const { return object ? object->rendererTexture : 0; }
    void Assign(NiTexture* source) {
        if (object != source) {
            NiTexture* previous = object;
            if (source)
                _InterlockedIncrement(&source->refCount);
            object = source;
            if (previous && !_InterlockedDecrement(&previous->refCount))
                previous->DeleteThis();
        }
    }
    void Assign(const TexturePointer& other) {
        NiTexture* previous = object;
        NiTexture* source = other.object;
        if (source)
            _InterlockedIncrement(&source->refCount);
        object = source;
        if (previous && !_InterlockedDecrement(&previous->refCount))
            previous->DeleteThis();
    }
    void Release() {
        NiTexture* released = object;
        if (released && !_InterlockedDecrement(&released->refCount))
            released->DeleteThis();
    }
};

void FUN_141c979c0(TexturePointer* texture, const TextureName* name);
extern TexturePointer DAT_146541fa8; // the fallback blend texture

struct ImageSpacePass {
    uint8_t passHeader[0x118];
    uint32_t technique;

    bool FUN_142891db0(uint32_t vertexShader, void* vertexDescriptor, void* pixelDescriptor, uint32_t pixelShader);
    void FUN_142877750(PassMaterial* material, int32_t frame, bool flag);
};

void ImageSpacePass::FUN_142877750(PassMaterial* material, int32_t frame, bool flag) {
    bool masked = false;
    uint32_t newTechnique = 0x1010;
    StringEntry* overlay = material->overlayTexture.entry;
    if (overlay) {
        uint32_t kind = overlay->flags & 0x70000000;
        if (kind == 0x30000000 || kind == 0x40000000) {
            masked = true;
            newTechnique = material->fullScreen ? 0xc1010 : 0x41010;
        }
    }
    if (!(0.0f >= DAT_146721b70->effectStrength))
        newTechnique |= 0x20000;
    if (flag)
        newTechnique |= 0x2000;
    if (newTechnique != technique) {
        technique = newTechnique;
        uint32_t vertexShader = FUN_1428deb50(newTechnique);
        if (!FUN_142891db0(vertexShader, 0, 0, FUN_1428deb60(technique)))
            return;
    }
    ConstantGroup* vertexGroup = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 2);
    ConstantGroup* pixelGroup = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 2);
    uint8_t index = DAT_146732e28->constantIndex[0];
    if (index != 0xff) {
        size_t slot = index;
        float* constants = pixelGroup->data;
        float width = (float)FUN_141d31570(&DAT_14384fd30);
        float height = (float)FUN_141d315e0(&DAT_14384fd30);
        constants[slot] = 1.0f / width;
        constants[slot + 1] = 1.0f / height;
        constants[slot + 2] = width;
        constants[slot + 3] = height;
    }
    index = DAT_146732e10->constantIndex[0x11];
    if (index != 0xff)
        ((int32_t*)vertexGroup->data)[index] = frame;
    index = DAT_146732e28->constantIndex[5];
    if (index != 0xff) {
        size_t slot = index;
        float* constants = pixelGroup->data;
        constants[slot] = 1.0f / DAT_143850cb8;
        constants[slot + 1] = 1.0f / DAT_143850cbc;
        constants[slot + 2] = DAT_143850cb8;
        constants[slot + 3] = DAT_143850cbc;
    }
    FUN_141d31ff0(&DAT_14384fd30, 7, 1);
    GetState().SetSamplerModes(7, 0, 0);
    GetState().SetAlphaBlendWrite(1);
    if (material->additive)
        GetState().SetBlendMode(3);
    else
        GetState().SetBlendMode(1);
    if (!material->skipDepthTest && !material->overlayController) {
        GetState().SetDepthStencilMode(1);
        GetState().SetStencilMode(1);
    } else {
        GetState().SetDepthStencilMode(5);
        GetState().SetStencilMode(2);
    }
    FUN_141d1ebb0();
    if (vertexGroup->buffer)
        DAT_146a8cb18->Unmap(vertexGroup->buffer, 0);
    if (pixelGroup->buffer)
        DAT_146a8cb18->Unmap(pixelGroup->buffer, 0);
    FUN_141d1ebb0();
    RendererState& state = GetState();
    if (vertexGroup->buffer != state.vertexConstantBuffers[2]) {
        DAT_146a8cb18->VSSetConstantBuffers(2, 1, &vertexGroup->buffer);
        state.vertexConstantBuffers[2] = vertexGroup->buffer;
    }
    if (pixelGroup->buffer != state.pixelConstantBuffers[2]) {
        DAT_146a8cb18->PSSetConstantBuffers(2, 1, &pixelGroup->buffer);
        state.pixelConstantBuffers[2] = pixelGroup->buffer;
    }
    TexturePointer texture;
    texture.object = 0;
    FUN_141c979c0(&texture, &material->baseTexture);
    {
        RendererTexture* bound = texture.GetRendererTexture();
        GetState().SetTexture(9, GetResource(bound), bound);
    }
    GetState().SetAddressMode(9, 0);
    GetState().SetFilterMode(9, 3);
    if (masked) {
        FUN_141c979c0(&texture, &material->overlayTexture);
        {
        RendererTexture* bound = texture.GetRendererTexture();
        GetState().SetTexture(2, GetResource(bound), bound);
    }
        GetState().SetAddressMode(2, 3);
        GetState().SetFilterMode(2, 1);
    }
    FUN_141c979c0(&texture, &material->blendTexture);
    if (!texture.object && DAT_146541fa8.object)
        texture.Assign(DAT_146541fa8);
    {
        RendererTexture* bound = texture.GetRendererTexture();
        GetState().SetTexture(12, GetResource(bound), bound);
    }
    GetState().SetAddressMode(12, 0);
    GetState().SetFilterMode(12, 3);
    index = DAT_146732e28->constantIndex[1];
    if (index != 0xff) {
        size_t slot = index;
        float* constants = pixelGroup->data;
        constants[slot] = 1.0f;
        FUN_141c979c0(&texture, &material->noiseTexture);
        if (!texture.object)
            texture.Assign(DAT_146721b70->defaultNoiseTexture);
        if (texture.object) {
            uint32_t levels = FUN_14289c9f0(texture.object->rendererTexture);
            if (levels < 0xff) {
                constants[slot + 1] = levels + 1.0f;
            } else {
                FUN_140125320(&material->noiseTexture, 0);
                constants[slot + 1] = 0.0f;
            }
        } else {
            constants[slot + 1] = 0.0f;
        }
    }
    index = DAT_146732e28->constantIndex[6];
    if (index != 0xff) {
        float strength = material->strength;
        uint8_t samples = material->sampleCount;
        size_t slot = index;
        float* constants = pixelGroup->data;
        constants[slot] = strength * 0.1f;
        constants[slot + 1] = Min(Max((float)samples, 16.0f), 72.0f);
    }
    FUN_141c979c0(&texture, &material->maskTexture);
    {
        RendererTexture* bound = GetRendererTexture(texture.object);
        GetState().SetTexture(11, GetResource(bound), bound);
    }
    GetState().SetAddressMode(11, 0);
    GetState().SetFilterMode(11, 3);
    if (technique & 0x20000) {
        index = DAT_146732e28->constantIndex[8];
        if (index != 0xff) {
            size_t slot = index;
            float* constants = pixelGroup->data;
            constants[slot] = -1.0f;
            constants[slot + 1] = -1.0f;
            constants[slot + 2] = 0.0f;
            constants[slot + 3] = DAT_146721bac;
        }
    }
    texture.Release();
}
}   // namespace f4m_142877750
