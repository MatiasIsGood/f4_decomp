// src/f4staging/f4blk_142860000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142863910
namespace f4m_142863910 {
class BSShaderMaterial;

class BSDFPrePassShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFPrePassShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142863910

// @f4 0x142863920
namespace f4m_142863920 {
struct TextureResource {
    void *view;
    unsigned char resourceData[0x34];
    unsigned char minimumLod;
};

struct SourceTexture {
    unsigned char textureData[0x38];
    TextureResource *resource;
};

struct MaterialTextures {
    unsigned char materialData[0x48];
    SourceTexture *slot9;
    SourceTexture *slot10;
    SourceTexture *otherTexture;
    SourceTexture *slot11;
    unsigned char textureData[0x58];
    SourceTexture *slot7;
};

struct TextureStageState {
    unsigned addressMode[16];
    unsigned filterMode[16];
    void *views[16];
    unsigned minimumLod[16];

    void setResource(unsigned slot, const TextureResource *resource, void *view, unsigned &viewsDirty,
                     unsigned &samplersDirty) {
        if (views[slot] != view) {
            viewsDirty |= 1u << slot;
            views[slot] = view;
            if (resource && minimumLod[slot] != resource->minimumLod) {
                minimumLod[slot] = resource->minimumLod;
                samplersDirty |= 1u << slot;
            }
        }
    }

    void setSampler(unsigned slot, unsigned address, unsigned filter, unsigned &dirty) {
        if (addressMode[slot] != address) {
            dirty |= 1u << slot;
            addressMode[slot] = address;
        }
        if (filterMode[slot] != filter) {
            dirty |= 1u << slot;
            filterMode[slot] = filter;
        }
    }
};

struct TexturePipelineState {
    unsigned renderFlags[3];
    unsigned pixelViewsDirty, pixelSamplersDirty;
    unsigned vertexViewsDirty, vertexSamplersDirty;
    unsigned char pipelineData[0x220 - 0x1c];
    TextureStageState pixel;
    TextureStageState vertex;
};

struct ShaderContext {
    unsigned char contextData[0x1b70];
    TexturePipelineState state;
};

extern __declspec(thread) ShaderContext *DAT_146a8cb20;
extern ShaderContext *DAT_1461ddc68;

inline TexturePipelineState &CurrentTextureState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct BSDFPrePassShader {
    unsigned char shaderData[0x118];
    unsigned flags;
    void SetupMaterial(const MaterialTextures *material);
};

// src: RTTI BSDFPrePassShader, material texture bindings in virtual slot 6
void BSDFPrePassShader::SetupMaterial(const MaterialTextures *material) {
    if ((flags & (1u << 21)) || (flags & (1u << 22))) {
        {
            const TextureResource *resource = material->slot9 ? material->slot9->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(9, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(9, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot10 ? material->slot10->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(10, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(10, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot11 ? material->slot11->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(11, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(11, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot7 ? material->slot7->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.pixel.setResource(7, resource, view, bindings.pixelViewsDirty, bindings.pixelSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.pixel.setSampler(7, 3, 1, samplers.pixelSamplersDirty);
        }
    }
}
}   // namespace f4m_142863920
