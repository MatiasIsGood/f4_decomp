// src/f4staging/f4blk_142880000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <DirectXMath.h>
#include <math.h>

// @f4 0x142887ca0
namespace f4m_142887ca0 {
struct RenderPassState {
    unsigned int dirty;
    unsigned char renderBindings[0xa4];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned int rasterState;
    unsigned int cullMode;
    unsigned int depthBias;
    unsigned int rasterOptions;
    unsigned int blendMode;
    unsigned int blendOptions;
    unsigned int writeMode;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* DAT_146a8cb20;
extern RenderPassContext* DAT_1461ddc68;

inline RenderPassState& CurrentPassState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct BSEffectShader {
    unsigned char propertyData[0x118];
    unsigned int flags;
};

struct PassMaterial {
    unsigned char materialData[0x30];
    unsigned __int64 flags;
};

struct RenderPassInfo {
    unsigned char passData[0x10];
    PassMaterial* material;
    unsigned char geometryData[0x34];
    unsigned char type;
};

void FUN_142887ca0(const BSEffectShader* shader, const RenderPassInfo* pass)
{
    const PassMaterial* material = pass->material;
    if (((material->flags & (1ULL << 32)) <= 0) && pass->type != 3) {
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if (((material->flags & (1ULL << 31)) <= 0)) {
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if ((material->flags & (1ULL << 48)) > 0) {
        RenderPassState& raster = CurrentPassState();
        if (raster.rasterState != 0) {
            raster.dirty |= 8;
            raster.rasterState = 0;
        }
    }
    if (shader->flags & (1u << 9)) {
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if ((pass->material->flags & (1ULL << 45)) > 0) {
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
    }
    if (shader->flags & (1u << 30)) {
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
    }
    if (shader->flags & (3u << 24)) {
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
        RenderPassState& raster = CurrentPassState();
        if (raster.cullMode != 1) {
            raster.dirty |= 8;
            raster.cullMode = 1;
        }
    }
}
}   // namespace f4m_142887ca0

// @f4 0x142887f70
namespace f4m_142887f70 {
extern float DAT_146722240;

// Private stand-ins until include/ has the types; layouts from the game's
// own accesses in this function and the PDB records.

struct PixelConstantIndices
{
    uint8_t pad00[0x58];
    uint8_t constantOffsets[4];
};

struct VertexConstantIndices
{
    uint8_t pad00[0x68];
    uint8_t constantOffsets[12];
};

extern PixelConstantIndices* DAT_146732e28;
extern VertexConstantIndices* DAT_146732e10;

struct RendererTexture
{
    void* pResource;
    uint8_t pad08[0x34];
    uint8_t ucMinLod;
};

struct FormHolder
{
    uint8_t pad00[0x38];
    RendererTexture* pRendererTexture;
};

struct RenderState
{
    uint32_t uiStateUpdateFlags;
    uint8_t pad04[0x10];
    uint32_t uiPSTextureDirtyBits;
    uint32_t uiPSSamplerDirtyBits;
    uint8_t pad1C[0x8C];
    uint32_t setting0A8;
    uint8_t padAC[0x10];
    uint32_t setting0BC;
    uint32_t setting0C0;
    uint32_t unknown0C4;
    uint32_t eAlphaBlendMode;
    uint8_t padCC[0x294];
    uint32_t ePSTextureAddressMode[16];
    uint32_t ePSTextureFilterMode[16];
    void* pPSTexture[16];
    uint32_t uiPSTextureMinLodMode[16];
    uint8_t pad4A0[0x218];
    uint32_t value6B8;
};

struct RenderContext
{
    uint8_t pad00[0x1B70];
    RenderState state;
};

extern RenderContext* DAT_1461ddc68;
extern __declspec(thread) RenderContext* DAT_146a8cb20;

static RenderState* QRenderState()
{
    RenderContext* context = DAT_146a8cb20;
    if (!context)
        return &DAT_1461ddc68->state;
    return &context->state;
}

// Stand-in for the renderer's pixel shader texture setter.
static void SetPSTexture(unsigned int auiSlot, RendererTexture* apTexture)
{
    void* resource = apTexture ? apTexture->pResource : 0;
    RenderState* state = QRenderState();
    if (state->pPSTexture[auiSlot] != resource) {
        state->uiPSTextureDirtyBits |= 1 << auiSlot;
        state->pPSTexture[auiSlot] = resource;
        if (apTexture) {
            uint32_t minLod = apTexture->ucMinLod;
            if (state->uiPSTextureMinLodMode[auiSlot] != minLod) {
                state->uiPSTextureMinLodMode[auiSlot] = minLod;
                state->uiPSSamplerDirtyBits |= 1 << auiSlot;
            }
        }
    }
}

// Stand-in for the renderer's texture address mode setter.
static void SetPSTextureAddressMode(unsigned int auiSlot, uint32_t aeMode)
{
    RenderState* state = QRenderState();
    if (state->ePSTextureAddressMode[auiSlot] != aeMode) {
        state->uiPSSamplerDirtyBits |= 1 << auiSlot;
        state->ePSTextureAddressMode[auiSlot] = aeMode;
    }
}

// Stand-in for the renderer's texture filter mode setter.
static void SetPSTextureFilterMode(unsigned int auiSlot, uint32_t aeMode)
{
    RenderState* state = QRenderState();
    if (state->ePSTextureFilterMode[auiSlot] != aeMode) {
        state->uiPSSamplerDirtyBits |= 1 << auiSlot;
        state->ePSTextureFilterMode[auiSlot] = aeMode;
    }
}

// Stand-in for the renderer's alpha blend mode setter.
static void SetAlphaBlendMode(uint32_t aeMode)
{
    RenderState* state = QRenderState();
    if (state->eAlphaBlendMode != aeMode) {
        state->eAlphaBlendMode = aeMode;
        state->uiStateUpdateFlags |= 0x10;
    }
}

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA operator*(float afScalar) const
    {
        NiColorA result = *this;
        result.r *= afScalar;
        result.g *= afScalar;
        result.b *= afScalar;
        result.a *= afScalar;
        return result;
    }
};

// Converts an sRGB/gamma color to linear space, preserving alpha.
static NiColorA LinearizeColor(const NiColorA& arColor)
{
    NiColorA result;
    result.r = powf(arColor.r, 2.2f);
    result.g = powf(arColor.g, 2.2f);
    result.b = powf(arColor.b, 2.2f);
    result.a = arColor.a;
    return result;
}

struct BSEffectShaderData
{
    void* pNodeFilterFunction;
    uint64_t unk08;
    FormHolder* spBaseTexture;
    FormHolder* spPaletteTexture;
    FormHolder* spBlockOutTexture;
    uint32_t eTextureClampMode;
    NiColorA FillColor;
    NiColorA RimColor;
    float fBaseFillScale;
    float fBaseFillAlpha;
    float fBaseRimAlpha;
    float fUOffset;
    float fVOffset;
    float fUScale;
    float fVScale;
    float fEdgeExponent;
    float fBoundDiameter;
    uint32_t eSrcBlendMode;
    uint32_t eDestBlendMode;
    uint32_t eZTestFunc;
    uint8_t ucAlphaTestRef;
};

struct BSFadeNode
{
    uint8_t pad00[0xB8];
    float value0B8;
    float value0BC;
};

class BSShaderProperty
{
public:
    uint8_t pad00[0x28];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    void* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    uint64_t ClearRenderPassesLock;
};

class NiAlphaProperty
{
public:
    uint8_t pad00[0x28];
    uint16_t m_uFlags;
    uint8_t m_ucAlphaTestRef;
    uint8_t pad2B[5];
};

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
        uint8_t pad11[7];
    };
}

// Constant group accessor: an unused constant maps to a scratch buffer.
template <class T>
T& PixelConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiIndex)
{
    uint8_t offset = DAT_146732e28->constantOffsets[auiIndex];
    if (offset != 0xff)
        return *reinterpret_cast<T*>(apGroup->pData + offset);
    return *reinterpret_cast<T*>(&DAT_146722240);
}

class BSShaderAccumulator
{
public:
    uint8_t pad00[0x570];
    __m128 unknown570;
};

// Returns the current BSShaderAccumulator.
BSShaderAccumulator* FUN_1427d6ff0();

class BSEffectShader
{
public:
    void SetupGeometryMembrane(BSShaderProperty* apProp, DirectX::XMMATRIX& aWorld, DirectX::XMMATRIX& aInvworld, NiAlphaProperty* apAlpha, BSGraphics::ConstantGroup* apVertexGroup, BSGraphics::ConstantGroup* apPixelGroup);

    uint8_t pad00[0x118];
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
};

// src: PC_PDB_2019 0x142887f70
void BSEffectShader::SetupGeometryMembrane(BSShaderProperty* apProp, DirectX::XMMATRIX& aWorld, DirectX::XMMATRIX& aInvworld, NiAlphaProperty* apAlpha, BSGraphics::ConstantGroup* apVertexGroup, BSGraphics::ConstantGroup* apPixelGroup)
{
    BSEffectShaderData* data = apProp->pEffectData;

    NiColorA* __restrict color = &PixelConstant<NiColorA>(apPixelGroup, 0);
    float* __restrict extra = &PixelConstant<float>(apPixelGroup, 3);
    extra[0] = data->fEdgeExponent;

    if (uiCurrentTechniqueID & 0x2000) {
        *color = LinearizeColor(data->FillColor);
        extra[2] = data->fBaseFillScale;
    } else {
        float scale = data->fBaseFillScale;
        *color = LinearizeColor(data->FillColor) * scale;
    }

    NiColorA* __restrict rimColor = &PixelConstant<NiColorA>(apPixelGroup, 2);
    *rimColor = LinearizeColor(data->RimColor);

    uint8_t worldOffset = DAT_146732e10->constantOffsets[1];
    if (worldOffset != 0xff) {
        DirectX::XMMATRIX& world = *reinterpret_cast<DirectX::XMMATRIX*>(apVertexGroup->pData + worldOffset);
        world = DirectX::XMMatrixTranspose(aWorld);
    }

    uint8_t texCoordOffset = DAT_146732e10->constantOffsets[8];
    if (texCoordOffset != 0xff) {
        float* __restrict texCoord = apVertexGroup->pData + texCoordOffset;
        texCoord[0] = data->fUOffset;
        texCoord[1] = data->fVOffset;
        texCoord[2] = data->fUScale;
        texCoord[3] = data->fVScale;
    }

    uint8_t eyeOffset = DAT_146732e10->constantOffsets[4];
    if (eyeOffset != 0xff) {
        DirectX::XMVECTOR& eye = *reinterpret_cast<DirectX::XMVECTOR*>(apVertexGroup->pData + eyeOffset);
        eye = DirectX::XMVector3TransformCoord(FUN_1427d6ff0()->unknown570, aInvworld);
    }

    uint8_t fadeOffset = DAT_146732e10->constantOffsets[10];
    if (fadeOffset != 0xff) {
        float* vertex = apVertexGroup->pData + fadeOffset;
        BSFadeNode* fade = apProp->pFadeNode;
        float fadeEnd = fade->value0BC;
        vertex[0] = fade->value0B8 - fadeEnd;
        vertex[1] = fadeEnd * 2.0f;
        RenderState* state = QRenderState();
        *reinterpret_cast<uint32_t*>(&vertex[2]) = state->value6B8;
    }

    SetPSTexture(0, data->spBaseTexture ? data->spBaseTexture->pRendererTexture : 0);
    SetPSTextureAddressMode(0, 3);

    if ((uiCurrentTechniqueID & 0x2000) || (uiCurrentTechniqueID & 0x4000)) {
        SetPSTexture(4, data->spPaletteTexture ? data->spPaletteTexture->pRendererTexture : 0);
        SetPSTextureAddressMode(4, 0);
        SetPSTextureFilterMode(4, 1);
    }

    if (DAT_146732e28->constantOffsets[1] != 0xff) {
        float* alpha = apPixelGroup->pData + DAT_146732e28->constantOffsets[1];
        if (uiCurrentTechniqueID & 0x20000) {
            if (apAlpha) {
                float value = static_cast<float>(apAlpha->m_ucAlphaTestRef) * (1.0f / 255.0f) + 0.00392152928f;
                if (apAlpha->m_ucAlphaTestRef == 4)
                    value += (1.0f / 255.0f);
                alpha[0] = value;
            }
        } else {
            alpha[0] = 1.0f;
        }
        if (data->spBlockOutTexture) {
            alpha[1] = static_cast<float>(data->ucAlphaTestRef) * (1.0f / 255.0f) + 0.00392152928f;
            SetPSTexture(0, data->spBlockOutTexture ? data->spBlockOutTexture->pRendererTexture : 0);
            SetPSTextureAddressMode(0, 3);
        } else {
            alpha[1] = 1.0f;
        }
    }

    if (data->spBlockOutTexture) {
        SetPSTexture(0, data->spBlockOutTexture->pRendererTexture);
        SetPSTextureAddressMode(0, 3);
    }

    if (data->eSrcBlendMode == 6 && data->eDestBlendMode == 7)
        SetAlphaBlendMode(1);
    else if (data->eSrcBlendMode == 6 && data->eDestBlendMode == 0)
        SetAlphaBlendMode(2);
    else if (data->eSrcBlendMode == 4 && data->eDestBlendMode == 1)
        SetAlphaBlendMode(3);
    else if (data->eSrcBlendMode == 0 && data->eDestBlendMode == 7)
        SetAlphaBlendMode(4);

    {
        RenderState* state = QRenderState();
        if (state->setting0C0 != 1) {
            state->uiStateUpdateFlags |= 8;
            state->setting0C0 = 1;
        }
    }
    {
        RenderState* state = QRenderState();
        if (state->setting0BC != 1) {
            state->uiStateUpdateFlags |= 8;
            state->setting0BC = 1;
        }
    }
    {
        RenderState* state = QRenderState();
        if (state->setting0A8 != 1) {
            state->uiStateUpdateFlags |= 4;
            state->setting0A8 = 1;
        }
    }
}
}   // namespace f4m_142887f70
