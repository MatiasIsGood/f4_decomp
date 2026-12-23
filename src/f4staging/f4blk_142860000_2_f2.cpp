// src/f4staging/f4blk_142860000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142862870
namespace f4m_142862870 {
// BSDFPrePassShader::SetupMaterial: binds a lighting material for the deferred pre-pass. It fetches the material
// constant groups of the current domain, hull and pixel shaders, then, by the bits of the current technique: writes
// the texture transform to the vertex shader (once while it stays the identity), binds the diffuse, normal and
// smoothness textures (and the lookup texture), the landscape layers with their blend, noise and detail textures,
// the distant-terrain noise and detail textures, the face texture, and the height texture and scale of the
// tessellated parallax material for the domain shader. At the end the three constant groups are flushed and applied.
//
// src: PC_PDB_2019 0x142862870 (function name)
// src: PDB 1.10.155 (class, member, parameter, enumerator and helper names, layouts, virtual slots; the bodies of
//      the renderer's inline helpers are written from the game's own out-of-line copies of them)
// src: Microsoft Direct3D 11 API (public: ID3D11Resource, ID3D11Buffer, ID3D11ShaderResourceView,
//      ID3D11DeviceContext::Unmap and the four SetConstantBuffers methods)


// Private stand-ins until include/ has the types.

struct ID3D11ShaderResourceView;

struct ID3D11Resource
{
};

struct ID3D11Buffer : public ID3D11Resource
{
};

// the device context: only Unmap and the constant-buffer setters of four shader stages are used here; the other
// slots are named by their vtable offset
struct ID3D11DeviceContext
{
    virtual long QueryInterface(const struct _GUID& riid, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void VSSetConstantBuffers(unsigned int startSlot, unsigned int bufferCount, ID3D11Buffer* const* buffers);
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void Unmap(ID3D11Resource* resource, unsigned int subresource);
    virtual void PSSetConstantBuffers(unsigned int startSlot, unsigned int bufferCount, ID3D11Buffer* const* buffers);
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void HSSetConstantBuffers(unsigned int startSlot, unsigned int bufferCount, ID3D11Buffer* const* buffers);
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void DSSetConstantBuffers(unsigned int startSlot, unsigned int bufferCount, ID3D11Buffer* const* buffers);
};

class NiPoint2
{
public:
    float x;
    float y;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSGraphics
{
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3
    };

    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0,
        TEXTURE_FILTER_MODE_BILERP = 1,
        TEXTURE_FILTER_MODE_TRILERP = 2,
        TEXTURE_FILTER_MODE_ANISO = 3,
        TEXTURE_FILTER_MODE_COMP_BILERP = 4
    };

    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3
    };

    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;  // 00
        float* pData;           // 08
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;  // 00
        uint8_t unknown008[0x34];
        unsigned char uiMinLOD;             // 3C
    };

    class VertexShader
    {
    public:
        uint8_t unknown000[0x68];
        unsigned char ConstantTable[32];  // 68
    };

    class DomainShader
    {
    public:
        uint8_t unknown000[0x68];
        unsigned char ConstantTable[32];  // 68
    };

    class HullShader;
    class PixelShader;

    struct RendererShadowState
    {
        void SetDSTextureDirty(int aiIndex) { uiDSTextureDirty |= 1 << aiIndex; }
        void SetDSTextureStateDirty(int aiIndex) { uiDSTextureStateDirty |= 1 << aiIndex; }
        void SetTextureDirty(int aiIndex) { uiPSTextureDirty |= 1 << aiIndex; }
        void SetTextureStateDirty(int aiIndex) { uiPSTextureStateDirty |= 1 << aiIndex; }

        uint8_t unknown000[0xC];
        int uiDSTextureDirty;                          // 00C
        int uiDSTextureStateDirty;                     // 010
        int uiPSTextureDirty;                          // 014
        int uiPSTextureStateDirty;                     // 018
        uint8_t unknown01C[0x204];
        TextureAddressMode eDSTextureAddressMode[16];  // 220
        TextureFilterMode eDSTextureFilterMode[16];    // 260
        ID3D11ShaderResourceView* pDSTexture[16];      // 2A0
        unsigned int uiDSTextureMinLodMode[16];        // 320
        TextureAddressMode ePSTextureAddressMode[16];  // 360
        TextureFilterMode ePSTextureFilterMode[16];    // 3A0
        ID3D11ShaderResourceView* pPSTexture[16];      // 3E0
        unsigned int uiPSTextureMinLodMode[16];        // 460
        uint8_t unknown4A0[0x180];
        ID3D11Buffer* pVertexConstantBuffer[3];        // 620
        ID3D11Buffer* pPixelConstantBuffer[3];         // 638
    };

    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };

    void CheckCurrentThread();
}

extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;  // BSGraphics::pContext (src: PDB 1.10.155)
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* DAT_1461ddc68;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
// the static array `tmp` inside Renderer::GetShaderConstantPointer for vertex shaders (src: PDB 1.10.155)
extern float DAT_146722200[];

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* pcontext = DAT_146a8cb20;
        return pcontext ? pcontext->ShadowState : DAT_1461ddc68->ShadowState;
    }

    class Renderer
    {
    public:
        ConstantGroup* GetShaderConstantGroup(VertexShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup* GetShaderConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup* GetShaderConstantGroup(DomainShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup* GetShaderConstantGroup(HullShader* apShader, ConstantGroupLevel aeLevel);

        // Where a constant of the shader lives in the group's data; a constant the shader does not use lands in a
        // scratch array. The last parameter has no name and is not used, so the calls below pass 1 for it: the
        // value the game passes cannot be read from its code.
        float* GetShaderConstantPointer(VertexShader* apShader, ConstantGroup* apConstantGroup,
                                        unsigned int auiConstantIndex, unsigned int)
        {
            unsigned char offset = apShader->ConstantTable[auiConstantIndex];
            if (offset != 0xFF)
                return apConstantGroup->pData + offset;
            return DAT_146722200;
        }

        float* GetShaderConstantPointer(DomainShader* apShader, ConstantGroup* apConstantGroup,
                                        unsigned int auiConstantIndex, unsigned int)
        {
            return apConstantGroup->pData + apShader->ConstantTable[auiConstantIndex];
        }

        void FlushConstantGroup(ConstantGroup* apConstantGroup)
        {
            CheckCurrentThread();
            if (apConstantGroup->pBuffer)
                DAT_146a8cb18->Unmap(apConstantGroup->pBuffer, 0);
        }

        void ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            RendererShadowState& state = GetRendererShadowState();
            if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != state.pVertexConstantBuffer[aeLevel]) {
                DAT_146a8cb18->VSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
                if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
                    state.pVertexConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
            }
        }

        void ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            RendererShadowState& state = GetRendererShadowState();
            if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != state.pPixelConstantBuffer[aeLevel]) {
                DAT_146a8cb18->PSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
                if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
                    state.pPixelConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
            }
        }

        void ApplyConstantGroupDS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            DAT_146a8cb18->DSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        }

        void ApplyConstantGroupHS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            DAT_146a8cb18->HSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        }

        void SetTexture(unsigned int auiStage, Texture* apTexture)
        {
            ID3D11ShaderResourceView* pview = apTexture ? apTexture->pSRView : 0;
            RendererShadowState& state = GetRendererShadowState();
            if (state.pPSTexture[auiStage] != pview) {
                state.pPSTexture[auiStage] = pview;
                state.SetTextureDirty(auiStage);
                if (apTexture && state.uiPSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
                    state.uiPSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
                    state.SetTextureStateDirty(auiStage);
                }
            }
        }

        void SetTextureAddressMode(unsigned int auiStage, TextureAddressMode aeAddrMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureAddressMode[auiStage] != aeAddrMode) {
                state.ePSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTextureFilterMode(unsigned int auiStage, TextureFilterMode aeFilterMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureFilterMode[auiStage] != aeFilterMode) {
                state.ePSTextureFilterMode[auiStage] = aeFilterMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureAddressMode[auiStage] != aeAddrMode) {
                state.ePSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetTextureStateDirty(auiStage);
            }
            if (state.ePSTextureFilterMode[auiStage] != aeFilterMode) {
                state.ePSTextureFilterMode[auiStage] = aeFilterMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTexture(unsigned int auiStage, Texture* apTexture, TextureAddressMode aeMode)
        {
            SetTexture(auiStage, apTexture);
            SetTextureAddressMode(auiStage, aeMode);
        }

        void SetDSTexture(unsigned int auiStage, Texture* apTexture)
        {
            ID3D11ShaderResourceView* pview = apTexture ? apTexture->pSRView : 0;
            RendererShadowState& state = GetRendererShadowState();
            if (state.pDSTexture[auiStage] != pview) {
                state.pDSTexture[auiStage] = pview;
                state.SetDSTextureDirty(auiStage);
                if (apTexture && state.uiDSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
                    state.uiDSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
                    state.SetDSTextureStateDirty(auiStage);
                }
            }
        }

        void SetDSTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.eDSTextureAddressMode[auiStage] != aeAddrMode) {
                state.eDSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetDSTextureStateDirty(auiStage);
            }
            if (state.eDSTextureFilterMode[auiStage] != aeFilterMode) {
                state.eDSTextureFilterMode[auiStage] = aeFilterMode;
                state.SetDSTextureStateDirty(auiStage);
            }
        }
    };
}

extern BSGraphics::Renderer DAT_1461e0900;  // BSGraphics::gRenderer (src: PDB 1.10.155)

class NiTexture
{
public:
    BSGraphics::Texture* QRendererTexture() const { return pRendererTexture; }

    uint8_t unknown000[0x38];
    BSGraphics::Texture* pRendererTexture;  // 38
};

class BSShaderManager
{
public:
    struct State
    {
        uint8_t unknown000[0x154];
        unsigned int uiTextureTransformCurrentBuffer;  // 154
    };

    static unsigned int QTextureTransformBufferIndex();
};

extern BSShaderManager::State DAT_146721b70;  // BSShaderManager::St (src: PDB 1.10.155)

inline unsigned int BSShaderManager::QTextureTransformBufferIndex()
{
    return DAT_146721b70.uiTextureTransformCurrentBuffer;
}

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial*);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual BSShaderMaterial* GetDefault() const;
    virtual unsigned int GetFeature() const;

    const NiPoint2& QTexCoordOffset() const { return kTexCoordOffset[BSShaderManager::QTextureTransformBufferIndex()]; }
    const NiPoint2& QTexCoordScale() const { return kTexCoordScale[BSShaderManager::QTextureTransformBufferIndex()]; }

    uint8_t unknown008[4];
    NiPoint2 kTexCoordOffset[2];  // 0C
    NiPoint2 kTexCoordScale[2];   // 1C
    uint8_t unknown02C[0xC];
};

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    NiTexture* QDiffuseTexture() const { return spDiffuseTexture; }
    NiTexture* QNormalTexture() const { return spNormalTexture; }
    NiTexture* QSmoothnessSpecMaskTexture() const { return spSmoothnessSpecMaskTexture; }
    NiTexture* QLookupTexture() const { return spLookupTexture; }

    uint8_t unknown038[0x10];
    NiPointer<NiTexture> spDiffuseTexture;             // 48
    NiPointer<NiTexture> spNormalTexture;              // 50
    uint8_t unknown058[8];
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;  // 60
    NiPointer<NiTexture> spLookupTexture;              // 68
    BSGraphics::TextureAddressMode eTextureClampMode;  // 70
    uint8_t unknown074[0x4C];
};

class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QWrinkleTexture() const { return spWrinklesTexture; }

    NiPointer<NiTexture> spWrinklesTexture;  // C0
};

class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QHeightTexture() const { return spHeightTexture; }

    NiPointer<NiTexture> spHeightTexture;  // C0
    uint8_t unknown0C8[4];
    float fParallaxOccScale;               // CC
};

class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QLandscapeNoiseTexture() const { return spLandscapeNoiseTexture; }
    NiTexture* QLandscapeDetailNormalTexture() const { return spLandscapeDetailNormalTexture; }

    uint8_t unknown0C0[0x10];
    NiPointer<NiTexture> spLandscapeNoiseTexture;         // D0
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;  // D8
};

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QLandscapeDiffuseTexture(unsigned int auiIndex) const { return spLandscapeDiffuseTexture[auiIndex]; }
    NiTexture* QLandscapeNormalTexture(unsigned int auiIndex) const { return spLandscapeNormalTexture[auiIndex]; }
    NiTexture* QLandscapeSmoothSpecTexture(unsigned int auiIndex) const { return spLandscapeSmoothSpecTexture[auiIndex]; }
    NiTexture* QLandscapeLODBlendTexture() const { return spLandscapeLODBlendTexture; }
    NiTexture* QLandscapeNoiseTexture() const { return spLandscapeNoiseTexture; }
    NiTexture* QLandscapeDetailNormalTexture() const { return spLandscapeDetailNormalTexture; }

    uint8_t unknown0C0[0x4C];
    unsigned int uiNumLandscapeTextures;                   // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];     // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];      // 128
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];  // 140
    NiPointer<NiTexture> spLandscapeLODBlendTexture;       // 158
    NiPointer<NiTexture> spLandscapeNoiseTexture;          // 160
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;   // 168
};

extern BSGraphics::VertexShader* DAT_146732e10;  // BSShader::pCurrentVertexShader (src: PDB 1.10.155)
extern BSGraphics::HullShader* DAT_146732e18;    // BSShader::pCurrentHullShader (src: PDB 1.10.155)
extern BSGraphics::DomainShader* DAT_146732e20;  // BSShader::pCurrentDomainShader (src: PDB 1.10.155)
extern BSGraphics::PixelShader* DAT_146732e28;   // BSShader::pCurrentPixelShader (src: PDB 1.10.155)
extern bool DAT_1438c955c;                       // bTextureTransformOff, a global of this file (src: PDB 1.10.155)

class BSShader
{
public:
    virtual ~BSShader();
    virtual void DeleteThis();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial* apMaterial);

    static BSGraphics::Texture* QBSGraphicsTexture(NiTexture* apTexture)
    {
        return apTexture ? apTexture->QRendererTexture() : 0;
    }

    uint8_t unknown008[0x110];
};

class BSDFPrePassShader : public BSShader
{
public:
    virtual void SetupMaterial(const BSShaderMaterial* apMaterial);

    unsigned int uiCurrentTechniqueID;  // 118
};

void BSDFPrePassShader::SetupMaterial(const BSShaderMaterial* apMaterial)
{
    BSGraphics::ConstantGroup* pdomainGroup = 0;
    if (DAT_146732e20)
        pdomainGroup = DAT_1461e0900.GetShaderConstantGroup(DAT_146732e20, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    BSGraphics::ConstantGroup* phullGroup = 0;
    if (DAT_146732e18)
        phullGroup = DAT_1461e0900.GetShaderConstantGroup(DAT_146732e18, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    BSGraphics::ConstantGroup* ppixelGroup = 0;
    if (DAT_146732e28)
        ppixelGroup = DAT_1461e0900.GetShaderConstantGroup(DAT_146732e28, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);

    unsigned int technique = uiCurrentTechniqueID;
    bool blended = (technique & 0x10000000) && (technique & 0x8000000);

    if (technique & 2) {
        const BSLightingShaderMaterialBase* plighting = static_cast<const BSLightingShaderMaterialBase*>(apMaterial);
        if (apMaterial->QTexCoordOffset().x == 0.0f && apMaterial->QTexCoordOffset().y == 0.0f &&
            apMaterial->QTexCoordScale().x == 1.0f && apMaterial->QTexCoordScale().y == 1.0f) {
            // the identity transform is written once and then remembered
            if (!DAT_1438c955c) {
                BSGraphics::ConstantGroup* pvertexGroup =
                    DAT_1461e0900.GetShaderConstantGroup(DAT_146732e10, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
                float* ptransform = DAT_1461e0900.GetShaderConstantPointer(DAT_146732e10, pvertexGroup, 5, 1);
                ptransform[0] = 0.0f;
                ptransform[1] = 0.0f;
                ptransform[2] = 1.0f;
                ptransform[3] = 1.0f;
                DAT_1461e0900.FlushConstantGroup(pvertexGroup);
                DAT_1461e0900.ApplyConstantGroupVS(pvertexGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
                DAT_1438c955c = true;
            }
        } else {
            BSGraphics::ConstantGroup* pvertexGroup =
                DAT_1461e0900.GetShaderConstantGroup(DAT_146732e10, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
            float* ptransform = DAT_1461e0900.GetShaderConstantPointer(DAT_146732e10, pvertexGroup, 5, 1);
            ptransform[0] = apMaterial->QTexCoordOffset().x;
            ptransform[1] = apMaterial->QTexCoordOffset().y;
            ptransform[2] = apMaterial->QTexCoordScale().x;
            ptransform[3] = apMaterial->QTexCoordScale().y;
            DAT_1461e0900.FlushConstantGroup(pvertexGroup);
            DAT_1461e0900.ApplyConstantGroupVS(pvertexGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
            DAT_1438c955c = false;
        }
        DAT_1461e0900.SetTexture(0, QBSGraphicsTexture(plighting->QDiffuseTexture()));
        DAT_1461e0900.SetTextureMode(0, plighting->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
        DAT_1461e0900.SetTexture(1, QBSGraphicsTexture(plighting->QNormalTexture()));
        DAT_1461e0900.SetTextureMode(1, plighting->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
        DAT_1461e0900.SetTexture(2, QBSGraphicsTexture(plighting->QSmoothnessSpecMaskTexture()));
        DAT_1461e0900.SetTextureMode(2, plighting->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
        if (technique & 0x4000000) {
            DAT_1461e0900.SetTexture(5, QBSGraphicsTexture(plighting->QLookupTexture()),
                                     BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
            DAT_1461e0900.SetTextureMode(5, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
                                         BSGraphics::TEXTURE_FILTER_MODE_BILERP);
        }
    }

    if (technique & 0x20) {
        const BSLightingShaderMaterialLandscape* pland = static_cast<const BSLightingShaderMaterialLandscape*>(apMaterial);
        if (blended || !(technique & 0x8000000)) {
            DAT_1461e0900.SetTexture(0, QBSGraphicsTexture(pland->QDiffuseTexture()));
            DAT_1461e0900.SetTexture(4, QBSGraphicsTexture(pland->QNormalTexture()));
            DAT_1461e0900.SetTexture(8, QBSGraphicsTexture(pland->QSmoothnessSpecMaskTexture()));
            for (unsigned int layer = 0; layer < pland->uiNumLandscapeTextures; ++layer) {
                DAT_1461e0900.SetTexture(layer + 1, QBSGraphicsTexture(pland->QLandscapeDiffuseTexture(layer)),
                                         BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
                DAT_1461e0900.SetTexture(layer + 5, QBSGraphicsTexture(pland->QLandscapeNormalTexture(layer)),
                                         BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
                DAT_1461e0900.SetTexture(layer + 9, QBSGraphicsTexture(pland->QLandscapeSmoothSpecTexture(layer)),
                                         BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
            }
            DAT_1461e0900.SetTexture(13, QBSGraphicsTexture(pland->QLandscapeLODBlendTexture()),
                                     BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        }
        NiTexture* pnoise = pland->QLandscapeNoiseTexture();
        NiTexture* pdetail = pland->QLandscapeDetailNormalTexture();
        DAT_1461e0900.SetTexture(13, QBSGraphicsTexture(pnoise), BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        DAT_1461e0900.SetTexture(15, QBSGraphicsTexture(pdetail), BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        DAT_1461e0900.SetTextureFilterMode(15, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    }

    if (technique & 0x200) {
        const BSLightingShaderMaterialLODLandscape* pdistant =
            static_cast<const BSLightingShaderMaterialLODLandscape*>(apMaterial);
        NiTexture* pnoise = pdistant->QLandscapeNoiseTexture();
        NiTexture* pdetail = pdistant->QLandscapeDetailNormalTexture();
        DAT_1461e0900.SetTexture(13, QBSGraphicsTexture(pnoise), BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        DAT_1461e0900.SetTexture(15, QBSGraphicsTexture(pdetail), BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        DAT_1461e0900.SetTextureFilterMode(15, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    }

    if ((technique & 0x80000000) && apMaterial->GetFeature() == 4 && (technique & 0x40)) {
        const BSLightingShaderMaterialFace* pface = static_cast<const BSLightingShaderMaterialFace*>(apMaterial);
        DAT_1461e0900.SetTexture(8, QBSGraphicsTexture(pface->QWrinkleTexture()),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        DAT_1461e0900.SetTextureMode(8, pface->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    }

    if (technique & 0x100000) {
        const BSLightingShaderMaterialParallaxOcc* pparallax =
            static_cast<const BSLightingShaderMaterialParallaxOcc*>(apMaterial);
        DAT_1461e0900.SetDSTexture(7, QBSGraphicsTexture(pparallax->QHeightTexture()));
        DAT_1461e0900.SetDSTextureMode(7, pparallax->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
        *DAT_1461e0900.GetShaderConstantPointer(DAT_146732e20, pdomainGroup, 8, 1) = pparallax->fParallaxOccScale;
    }

    if (pdomainGroup) {
        DAT_1461e0900.FlushConstantGroup(pdomainGroup);
        DAT_1461e0900.ApplyConstantGroupDS(pdomainGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    }
    if (phullGroup) {
        DAT_1461e0900.FlushConstantGroup(phullGroup);
        DAT_1461e0900.ApplyConstantGroupHS(phullGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    }
    if (ppixelGroup) {
        DAT_1461e0900.FlushConstantGroup(ppixelGroup);
        DAT_1461e0900.ApplyConstantGroupPS(ppixelGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    }
}
}   // namespace f4m_142862870
