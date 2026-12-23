#define NDEBUG
#include "f4_common.h"
#include "NiTransform.h"
#include "NiPointer_NiTexture.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <math.h>
#include <DirectXMath.h>

// src: PDB 1.10.155
struct NiColor
{
    NiColor() {}
    NiColor(float ar, float ag, float ab) : r(ar), g(ag), b(ab) {}
    NiColor operator*(float afScalar) const { return NiColor(r * afScalar, g * afScalar, b * afScalar); }
    float r;
    float g;
    float b;
};

// src: PDB 1.10.155
class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float ar, float ag, float ab, float aa) : r(ar), g(ag), b(ab), a(aa) {}

    NiColorA Linearize() const
    {
        float fR = powf(r, 2.2f);
        float fG = powf(g, 2.2f);
        float fB = powf(b, 2.2f);
        return NiColorA(fR, fG, fB, a);
    }

    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155
struct NiPoint2
{
    float x;
    float y;
};


namespace BSGraphics
{
    class Texture;
    class VertexBuffer;
    class IndexBuffer;
    class StructuredBuffer;
    class ByteBuffer;
    struct ID3D11SamplerState;
    struct ID3D11VertexShader;
    struct ID3D11PixelShader;

    // src: PDB 1.10.155
    enum TextureAddressMode : int
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3,
    };

    // src: PDB 1.10.155
    enum TextureFilterMode : int
    {
        TEXTURE_FILTER_MODE_NEAREST = 0,
        TEXTURE_FILTER_MODE_BILERP = 1,
        TEXTURE_FILTER_MODE_TRILERP = 2,
        TEXTURE_FILTER_MODE_ANISO = 3,
    };

    // src: PDB 1.10.155
    enum AlphaBlendMode : int
    {
        ALPHA_BLEND_MODE_DISABLED = 0,
    };

    // src: PDB 1.10.155
    enum AlphaBlendWriteMode : int
    {
        ALPHA_BLEND_WRITE_MODE_RGB = 1,
        ALPHA_BLEND_WRITE_MODE_RGBA = 2,
    };

    // src: PDB 1.10.155
    enum RasterStateCullMode : int
    {
        RASTER_STATE_CULL_MODE_NONE = 0,
        RASTER_STATE_CULL_MODE_BACK = 1,
        RASTER_STATE_CULL_MODE_FRONT = 2,
    };

    // src: PDB 1.10.155
    enum DepthStencilStencilMode : int
    {
        DEPTH_STENCIL_STENCIL_MODE_DEFAULT = 0,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE = 1,
    };

    // src: PDB 1.10.155
    struct CommandBufferTexture
    {
        unsigned int uislot;
        Texture** ppTexture;
        ID3D11SamplerState** pSs;
    };

    // src: PDB 1.10.155
    struct CommandBufferShaderResource
    {
        void* pBuffer;
        unsigned char Slot;
        unsigned char Stage;
        unsigned char BufferType;
    };

    // src: PDB 1.10.155
    class VertexShader
    {
    public:
        unsigned int uiID;
        unsigned char pad04[0x64];
        unsigned char ConstantTable[32];
    };

    // src: PDB 1.10.155
    class PixelShader
    {
    public:
        unsigned int uiID;
        unsigned char pad04[0x54];
        unsigned char ConstantTable[32];
    };

    // src: PDB 1.10.155
    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    // src: PDB 1.10.155
    struct ViewData
    {
        unsigned char pad00[0x50];
        DirectX::XMMATRIX kViewMat;
    };

    // src: PDB 1.10.155
    struct RendererShadowState
    {
        unsigned char pad00[0x6d0];
        ViewData CameraData;
    };

    // src: PDB 1.10.155
    struct Context
    {
        unsigned char pad00[0x1b70];
        RendererShadowState ShadowState;
    };

    // src: PDB 1.10.155
    class Renderer
    {
    public:
        void BuildTextureCommandBuffer(unsigned int auiSlot, Texture** appTexture, TextureAddressMode aeAddressMode, TextureFilterMode aeFilterMode, CommandBufferTexture* apOut);
        void BuildVSBufferSRCommandBuffer(unsigned int auiSlot, VertexBuffer* apBuffer, CommandBufferShaderResource* apOut);
        void BuildVSBufferSRCommandBuffer(unsigned int auiSlot, IndexBuffer* apBuffer, CommandBufferShaderResource* apOut);
        unsigned int GetConstantBufferOffset(VertexShader* apShader, unsigned int auiIdx) { return apShader->ConstantTable[auiIdx]; }
        unsigned int GetConstantBufferOffset(PixelShader* apShader, unsigned int auiIdx) { return apShader->ConstantTable[auiIdx]; }
        template <class T> bool IsShaderConstantUsed(T* apShader, unsigned int auiIdx) { return apShader->ConstantTable[auiIdx] != 0xFF; }
    };

    extern Renderer gRenderer;
}

extern "C"
{
    void FUN_141d144b0(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::StructuredBuffer* apBuffer, BSGraphics::CommandBufferShaderResource* apOut);
    void FUN_141d144d0(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::ByteBuffer* apBuffer, BSGraphics::CommandBufferShaderResource* apOut);
}

// src: PDB 1.10.155
class NiTexture
{
public:
    unsigned char pad00[0x38];
    BSGraphics::Texture* pRendererTexture;
};

struct DefaultEnvmapHolder
{
    unsigned char pad00[0x320];
    NiPointer<NiTexture> spDefaultEnvmap;
};

struct WindParams
{
    float f[4];
};

extern unsigned int DAT_146721cc4;
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern const NiColorA DAT_143848cb0;
extern WindParams DAT_146722d80;
extern DefaultEnvmapHolder* DAT_146721b70;
extern SettingT<INISettingCollection> fLODLandSpecPower;
extern SettingT<INISettingCollection> fLODLandSpecScale;

namespace BSDFPrePassShaderMacros
{
    unsigned int GetVertexShaderID(unsigned int auiPassEnum);
    unsigned int GetPixelShaderID(unsigned int auiPassEnum);
}

// src: PDB 1.10.155
class BSShaderUtil
{
public:
    static DirectX::XMMATRIX GetXMFromNi(const NiTransform& arTransform);
};

// src: PDB 1.10.155
class BSDFCompositeShaderEnvmapAccumulator
{
public:
    static unsigned int AssignUsedTexture(BSGraphics::Texture* apTexture);
};

// src: PDB 1.10.155
class NiAlphaProperty
{
public:
    unsigned char pad00[0x18];
    void* m_spControllers;
    unsigned char pad20[0x08];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

// src: PDB 1.10.155
class BSEffectShaderData
{
public:
    unsigned char pad00[0x20];
    NiPointer<NiTexture> spBlockOutTexture;
    unsigned char pad28[0x54];
    unsigned char ucAlphaTestRef;
};

// src: PDB 1.10.155
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() = 0;
    virtual void CopyMembers(const BSShaderMaterial*) = 0;
    virtual unsigned int ComputeCRC32(unsigned int, bool) const = 0;
    virtual BSShaderMaterial* GetDefault() const = 0;
    virtual unsigned int GetFeature() const = 0;

    unsigned int uiRefCount;
    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

// src: PDB 1.10.155
class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    NiColor kSpecularColor;
    NiPointer<NiTexture> spDiffuseTexture;
    NiPointer<NiTexture> spNormalTexture;
    NiPointer<NiTexture> spRimSoftLightingTexture;
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
    NiPointer<NiTexture> spLookupTexture;
    BSGraphics::TextureAddressMode eTextureClampMode;
    void* spTextureSet;
    float fMaterialAlpha;
    float fRefractionPower;
    float fSmoothness;
    float fSpecularColorScale;
    float fFresnelPower;
    float fWetnessControl_SpecScale;
    float fWetnessControl_SpecPowerScale;
    float fWetnessControl_SpecMin;
    float fWetnessControl_EnvMapScale;
    float fWetnessControl_FresnelPower;
    float fWetnessControl_Metalness;
    float fSubSurfaceLightRolloff;
    float fRimLightPower;
    float fBackLightPower;
    float fLookupScale;
    unsigned int LoadTextureSetLock;
};

// src: PDB 1.10.155
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    NiPointer<NiTexture> spEnvTexture;
    NiPointer<NiTexture> spEnvMaskTexture;
    float fEnvmapScale;
    bool bUseScreenSpaceReflections;
    bool bWetnessControl_UseScreenSpaceReflections;
};

// src: PDB 1.10.155
class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase
{
public:
    NiPointer<NiTexture> spWrinklesTexture;
};

// src: PDB 1.10.155
class BSLightingShaderMaterialSkinTint : public BSLightingShaderMaterialBase
{
public:
    NiColorA kTintColor;
};

// src: PDB 1.10.155
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase
{
public:
    NiPointer<NiTexture> spParentDiffuseTexture;
    NiPointer<NiTexture> spParentNormalTexture;
    NiPointer<NiTexture> spLandscapeNoiseTexture;
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;
};

// src: PDB 1.10.155
class BSShaderProperty
{
public:
    bool IsFlagSet(unsigned __int64 aulFlag) const { return (ulFlags & aulFlag) > 0; }

    unsigned char pad00[0x18];
    void* m_spControllers;
    unsigned char pad20[0x08];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    unsigned char pad38[0x18];
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned char pad60[0x10];
};

// src: PDB 1.10.155
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    NiColor GetEmitColor() const { return *pEmitColor; }

    unsigned char pad70[0x48];
    NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale;
    unsigned char padCC[0x16];
    unsigned short uiStencilRef;
};

class BSMergeInstancedTriShape;

// src: PDB 1.10.155
class BSGeometry
{
public:
    virtual void v0() = 0;  virtual void v1() = 0;  virtual void v2() = 0;  virtual void v3() = 0;
    virtual void v4() = 0;  virtual void v5() = 0;  virtual void v6() = 0;  virtual void v7() = 0;
    virtual void v8() = 0;  virtual void v9() = 0;  virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0;
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape() = 0;

    unsigned char pad08[0x68];
    NiTransform m_kWorld;
    unsigned char padB0[0x10];
    NiTransform m_kPreviousWorld;
    unsigned char pad100[0x30];
    void* spProperties[2];
    void* spSkinInstance;
    BSGraphics::TriShape* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
};

// src: PDB 1.10.155
class BSMergeInstancedTriShape : public BSGeometry
{
public:
    unsigned char pad160[0x10];
    BSGraphics::StructuredBuffer* pShapeDataBuffer;
    BSGraphics::ByteBuffer* pLookupTableBuffer;
    unsigned int pVertexShaderConstants[8];
};

// src: PDB 1.10.155
class BSRenderPass
{
public:
    NiAlphaProperty* GetAlphaProperty() const;

    char* pCommandBuffer;
    class BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    unsigned char pad20[0x28];
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
};

template <class TVal>
struct ShaderMapEntry
{
    TVal Value;
    ShaderMapEntry* pNext;
};

template <class TVal>
struct ShaderMap
{
    unsigned char pad00[0x0c];
    unsigned int uiSize;
    unsigned char pad10[0x08];
    ShaderMapEntry<TVal>* pTerminator;
    unsigned char pad20[0x08];
    ShaderMapEntry<TVal>* pTable;

    ShaderMapEntry<TVal>* FindEntry(unsigned int aKey) const
    {
        ShaderMapEntry<TVal>* pResult = 0;
        if (pTable)
        {
            ShaderMapEntry<TVal>* pEntry = &pTable[aKey & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Value->uiID == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int aKey, TVal& arOut) const
    {
        ShaderMapEntry<TVal>* pEntry = FindEntry(aKey);
        if (pEntry)
        {
            arOut = pEntry->Value;
            return true;
        }
        return false;
    }
};

// src: PDB 1.10.155
class BSShader
{
public:
    struct BuildCommandBufferParam
    {
        BSGeometry* pGeom;
        unsigned int uiVRegCount;
        unsigned int uiPRegCount;
        unsigned int uiTexCount;
        unsigned int SRCount;
        unsigned int MeshLodLevels;
        void* pVConstantData;
        void* pPConstantData;
        void* pTexData;
        void* pShaderResourceData;
        BSGraphics::VertexShader* pVShader;
        BSGraphics::AlphaBlendMode eBlendMode;
        BSGraphics::AlphaBlendWriteMode eWriteMode;
        BSGraphics::RasterStateCullMode eCullMode;
        unsigned int uiLandConstantOffset;
        unsigned int uiTreeAnimConstantOffset;
        unsigned int uiWindParamsConstantOffset;
        BSGraphics::DepthStencilStencilMode eStencilMode;
        unsigned int uiStencilRef;
    };

    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty* apAlphaProp, BSShaderProperty* apShaderProp);
    void* BuildCommandBuffer(BuildCommandBufferParam& arParam);

    unsigned char pad00[0x20];
    ShaderMap<BSGraphics::VertexShader*> VertexShaderMap;
    unsigned char pad50[0x60];
    ShaderMap<BSGraphics::PixelShader*> PixelShaderMap;
    unsigned char padE0[0x38];
};

// src: PDB 1.10.155
class BSDFPrePassShader : public BSShader
{
public:
    void* CreateCommandBuffer(BSRenderPass* apCurrentPass);

    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
};

static __forceinline DirectX::XMMATRIX NiTransformToXM(const NiTransform& arTransform)
{
    using namespace DirectX;
    XMMATRIX m;
    XMVECTOR trans = XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&arTransform.m_Translate.x));
    XMVECTOR scale = XMVectorSplatW(trans);
    m.r[3] = XMVectorOrInt(XMVectorAndInt(trans, g_XMMask3), g_XMIdentityR3);
    m.r[0] = XMVectorMultiply(XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(arTransform.m_Rotate.m_pEntry[0].m_pt)), scale);
    m.r[1] = XMVectorMultiply(XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(arTransform.m_Rotate.m_pEntry[1].m_pt)), scale);
    m.r[2] = XMVectorMultiply(XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(arTransform.m_Rotate.m_pEntry[2].m_pt)), scale);
    return m;
}

// src: PC_PDB_2019 0x1428665f0
void* BSDFPrePassShader::CreateCommandBuffer(BSRenderPass* apCurrentPass)
{
    BSGeometry* pGeom = apCurrentPass->pGeometry;
    BSLightingShaderProperty* pLightProp = static_cast<BSLightingShaderProperty*>(pGeom->spProperties[1]);
    BSLightingShaderMaterialBase* pMaterial = static_cast<BSLightingShaderMaterialBase*>(pLightProp->pMaterial);
    NiAlphaProperty* pAlphaProp = apCurrentPass->GetAlphaProperty();

    unsigned char ucType = pGeom->ucType;
    if ((ucType < 3 || ucType > 5) && ucType != 8)
        return 0;

    unsigned int uiPassEnum = apCurrentPass->uiPassEnum;
    bool bHasWetness = (uiPassEnum & 0x10000000) && (uiPassEnum & 0x8000000);

    if ((uiPassEnum & 0x580000) ||
        (uiPassEnum & 0x40000000) ||
        apCurrentPass->eAccumulationHint == 10 ||
        pLightProp->m_spControllers != 0 ||
        (pAlphaProp && pAlphaProp->m_spControllers != 0))
    {
        return 0;
    }

    if (uiPassEnum & 0x1000000)
        return 0;

    if (!pLightProp->IsFlagSet(0x400000) || pLightProp->IsFlagSet(0x2000000000000ULL) || (uiPassEnum & 0x20))
        return 0;

    char pconstants[8208];
    BSGraphics::CommandBufferTexture texbuf[16];
    BSGraphics::CommandBufferShaderResource srbuf[16];
    DirectX::XMMATRIX kobjmat;
    BSShader::BuildCommandBufferParam param;

    float* pvconstants = reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(pconstants) + 15) & ~static_cast<uintptr_t>(15));
    float* ppconstants = pvconstants + 1024;

    unsigned int uiTexCount = 0;
    unsigned int uiSRCount = 0;
    BSGraphics::CommandBufferTexture* pCurTex = texbuf;
    unsigned int uiVRegCount = 0;
    unsigned int uiPRegCount = 0;

    unsigned int uiVSID = BSDFPrePassShaderMacros::GetVertexShaderID(uiPassEnum);
    unsigned int uiPSID = BSDFPrePassShaderMacros::GetPixelShaderID(uiPassEnum);

    BSGraphics::VertexShader* pVShader = 0;
    BSGraphics::PixelShader* pPShader = 0;
    VertexShaderMap.GetAt(uiVSID, pVShader);
    PixelShaderMap.GetAt(uiPSID, pPShader);

    if (!pVShader || !pPShader)
        return 0;

    if (uiPassEnum & 2)
    {
        unsigned int uiTexSetIdx = DAT_146721cc4;
        if (pMaterial->kTexCoordOffset[uiTexSetIdx].x != 0.0f ||
            pMaterial->kTexCoordOffset[uiTexSetIdx].y != 0.0f ||
            pMaterial->kTexCoordScale[uiTexSetIdx].x != 1.0f ||
            pMaterial->kTexCoordScale[uiTexSetIdx].y != 1.0f)
        {
            return 0;
        }

        BSGraphics::gRenderer.BuildTextureCommandBuffer(
            0,
            pMaterial->spDiffuseTexture.m_pObject ? &pMaterial->spDiffuseTexture.m_pObject->pRendererTexture : 0,
            pMaterial->eTextureClampMode,
            BSGraphics::TEXTURE_FILTER_MODE_ANISO,
            &texbuf[0]);
        BSGraphics::gRenderer.BuildTextureCommandBuffer(
            1,
            pMaterial->spNormalTexture.m_pObject ? &pMaterial->spNormalTexture.m_pObject->pRendererTexture : 0,
            pMaterial->eTextureClampMode,
            BSGraphics::TEXTURE_FILTER_MODE_ANISO,
            &texbuf[1]);
        BSGraphics::gRenderer.BuildTextureCommandBuffer(
            2,
            pMaterial->spSmoothnessSpecMaskTexture.m_pObject ? &pMaterial->spSmoothnessSpecMaskTexture.m_pObject->pRendererTexture : 0,
            pMaterial->eTextureClampMode,
            BSGraphics::TEXTURE_FILTER_MODE_ANISO,
            &texbuf[2]);

        uiTexCount = 3;
        pCurTex = &texbuf[3];
    }

    if (uiPassEnum & 0x200)
    {
        BSLightingShaderMaterialLODLandscape* pLODMat = static_cast<BSLightingShaderMaterialLODLandscape*>(pMaterial);
        BSGraphics::gRenderer.BuildTextureCommandBuffer(
            13,
            pLODMat->spLandscapeNoiseTexture.m_pObject ? &pLODMat->spLandscapeNoiseTexture.m_pObject->pRendererTexture : 0,
            BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T,
            BSGraphics::TEXTURE_FILTER_MODE_BILERP,
            pCurTex);
        ++pCurTex;
        ++uiTexCount;
    }

    if (uiPassEnum & 0x80000000)
    {
        if (pMaterial->GetFeature() == 4 && (uiPassEnum & 0x40) && (uiPassEnum & 0xFFBFFFFF))
        {
            BSLightingShaderMaterialFace* pFaceMat = static_cast<BSLightingShaderMaterialFace*>(pMaterial);
            BSGraphics::gRenderer.BuildTextureCommandBuffer(
                8,
                pFaceMat->spWrinklesTexture.m_pObject ? &pFaceMat->spWrinklesTexture.m_pObject->pRendererTexture : 0,
                pMaterial->eTextureClampMode,
                BSGraphics::TEXTURE_FILTER_MODE_ANISO,
                pCurTex);
            ++pCurTex;
            ++uiTexCount;
        }
    }

    const NiTransform& rkWorld = pGeom->m_kWorld;
    BSEffectShaderData* pEffectData = pLightProp->pEffectData;

    if (!(uiPassEnum & 4))
    {
        unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pVShader, 1);
        float* pDst = &pvconstants[off];
        unsigned int regs = (off >> 2) + 4;
        if (regs > uiVRegCount)
            uiVRegCount = regs;
        kobjmat = NiTransformToXM(rkWorld);
        *reinterpret_cast<DirectX::XMMATRIX*>(pDst) = DirectX::XMMatrixTranspose(kobjmat);

        if (BSGraphics::gRenderer.IsShaderConstantUsed(pVShader, 2))
        {
            unsigned int prevOff = BSGraphics::gRenderer.GetConstantBufferOffset(pVShader, 2);
            float* pPrevDst = &pvconstants[prevOff];
            unsigned int prevRegs = (prevOff >> 2) + 4;
            if (prevRegs > uiVRegCount)
                uiVRegCount = prevRegs;
            *reinterpret_cast<DirectX::XMMATRIX*>(pPrevDst) = DirectX::XMMatrixTranspose(NiTransformToXM(pGeom->m_kPreviousWorld));
        }
    }

    if (uiPassEnum & 0x40000)
    {
        unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 4);
        NiColorA* pDst = reinterpret_cast<NiColorA*>(&ppconstants[off]);
        unsigned int regs = (off >> 2) + 1;
        if (regs > uiPRegCount)
            uiPRegCount = regs;
        BSShaderMaterial* pMat = pLightProp->pMaterial;
        if (pMat->GetFeature() == 5)
        {
            BSLightingShaderMaterialSkinTint* pTintMat = static_cast<BSLightingShaderMaterialSkinTint*>(pMat);
            NiColorA kLin = pTintMat->kTintColor.Linearize();
            pDst->r = kLin.r;
            pDst->g = kLin.g;
            pDst->b = kLin.b;
            pDst->a = kLin.a;
        }
        else
        {
            *pDst = DAT_143848cb0;
        }
    }
    else if (uiPassEnum & 0x4000000)
    {
        unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 4);
        float* pDst = &ppconstants[off];
        unsigned int regs = (off >> 2) + 1;
        if (regs > uiPRegCount)
            uiPRegCount = regs;
        BSLightingShaderMaterialBase* pMat = static_cast<BSLightingShaderMaterialBase*>(pLightProp->pMaterial);
        *pDst = pMat->fLookupScale;
        BSGraphics::gRenderer.BuildTextureCommandBuffer(
            5,
            pMat->spLookupTexture.m_pObject ? &pMat->spLookupTexture.m_pObject->pRendererTexture : 0,
            BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
            BSGraphics::TEXTURE_FILTER_MODE_ANISO,
            pCurTex);
        ++pCurTex;
        ++uiTexCount;
    }

    if ((uiPassEnum & 0x800000) && !(uiPassEnum & 0x400))
    {
        unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pVShader, 3);
        float* pDst = &pvconstants[off];
        unsigned int regs = (off >> 2) + 4;
        if (regs > uiVRegCount)
            uiVRegCount = regs;
        kobjmat = BSShaderUtil::GetXMFromNi(rkWorld);
        BSGraphics::Context* pCtx = DAT_146a8cb20;
        BSGraphics::RendererShadowState* pShadow = pCtx ? &pCtx->ShadowState : &DAT_1461ddc68->ShadowState;
        *reinterpret_cast<DirectX::XMMATRIX*>(pDst) =
            DirectX::XMMatrixMultiplyTranspose(kobjmat, pShadow->CameraData.kViewMat);
    }

    unsigned int uiTreeAnimConstantOffset = 0xFFFFFFFF;
    unsigned int uiWindParamsConstantOffset = 0xFFFFFFFF;
    if (uiPassEnum & 0x400)
    {
        if (!(uiPassEnum & 0x800000))
        {
            unsigned int off = pVShader->ConstantTable[7];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
            uiTreeAnimConstantOffset = off * 4;
        }
        {
            unsigned int off = pVShader->ConstantTable[16];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
            uiWindParamsConstantOffset = off * 4;
        }
        {
            unsigned int off = pVShader->ConstantTable[17];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
        }
    }

    size_t uiEmitOff = pPShader->ConstantTable[2];
    unsigned int uiEmitRegs = (static_cast<unsigned int>(uiEmitOff) >> 2) + 1;
    if (uiEmitRegs > uiPRegCount)
        uiPRegCount = uiEmitRegs;
    float* pEmitDst = &ppconstants[uiEmitOff];
    pEmitDst[0] = powf((pLightProp->GetEmitColor() * pLightProp->fEmitColorScale).r, 2.2f);
    pEmitDst[1] = powf((pLightProp->GetEmitColor() * pLightProp->fEmitColorScale).g, 2.2f);
    pEmitDst[2] = powf((pLightProp->GetEmitColor() * pLightProp->fEmitColorScale).b, 2.2f);

    bool bAlphaTest = (uiPassEnum & 0x100) != 0;
    bool bDissolve = (uiPassEnum & 0x1000000) != 0;
    if (bAlphaTest || bDissolve)
    {
        if (bDissolve)
        {
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 17);
            float* pDst = &ppconstants[off];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiPRegCount)
                uiPRegCount = regs;
            if (pEffectData)
            {
                *pDst = (static_cast<float>(pEffectData->ucAlphaTestRef) / 255.0f) + 0.0039215293f;
                BSGraphics::gRenderer.BuildTextureCommandBuffer(
                    12,
                    pEffectData->spBlockOutTexture.m_pObject ? &pEffectData->spBlockOutTexture.m_pObject->pRendererTexture : 0,
                    BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T,
                    BSGraphics::TEXTURE_FILTER_MODE_BILERP,
                    pCurTex);
                ++pCurTex;
                ++uiTexCount;
            }
        }
        if (bAlphaTest)
        {
            float fRef = (static_cast<float>(pAlphaProp->m_ucAlphaTestRef) / 255.0f) + 0.0039215293f;
            pEmitDst[3] = fRef;
            if (pAlphaProp->m_ucAlphaTestRef == 4)
            {
                pEmitDst[3] = fRef + (1.0f / 255.0f);
            }
        }
    }

    BSGraphics::AlphaBlendWriteMode eWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGBA;
    if (uiPassEnum & 0x8000)
    {
        if (pAlphaProp && (pAlphaProp->m_uFlags & 1) && (uiPassEnum & 0x20000))
            eWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGBA;
        else
            eWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;

        unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 3);
        float* pDst = &ppconstants[off];
        unsigned int regs = (off >> 2) + 1;
        if (regs > uiPRegCount)
            uiPRegCount = regs;
        pDst[0] = pLightProp->fAlpha;
        pDst[1] = (pAlphaProp && (pAlphaProp->m_uFlags & 1)) ? 1.0f : 0.0f;
    }

    if (uiPassEnum & 0x4000)
    {
        BSLightingShaderMaterialFace* pFaceMat = static_cast<BSLightingShaderMaterialFace*>(pLightProp->pMaterial);
        BSGraphics::gRenderer.BuildTextureCommandBuffer(
            3,
            pFaceMat->spWrinklesTexture.m_pObject ? &pFaceMat->spWrinklesTexture.m_pObject->pRendererTexture : 0,
            BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T,
            BSGraphics::TEXTURE_FILTER_MODE_ANISO,
            pCurTex);
        ++uiTexCount;
    }

    BSMergeInstancedTriShape* pMerged = pGeom->IsBSMergeInstancedTriShape();
    if (pMerged)
    {
        BSGraphics::TriShape* pTriShape = pMerged->pRendererData;
        uiSRCount = 4;
        BSGraphics::gRenderer.BuildVSBufferSRCommandBuffer(4, pTriShape->pVB, &srbuf[0]);
        BSGraphics::gRenderer.BuildVSBufferSRCommandBuffer(6, pTriShape->pIB, &srbuf[1]);
        FUN_141d144d0(&BSGraphics::gRenderer, 7, pMerged->pLookupTableBuffer, &srbuf[2]);
        FUN_141d144b0(&BSGraphics::gRenderer, 8, pMerged->pShapeDataBuffer, &srbuf[3]);

        const unsigned int* pVSConsts = pMerged->pVertexShaderConstants;
        if (BSGraphics::gRenderer.IsShaderConstantUsed(pVShader, 22))
        {
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pVShader, 22);
            unsigned int* dst = reinterpret_cast<unsigned int*>(&pvconstants[off]);
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
            for (unsigned int i = 0; i < 8; ++i)
            {
                if (i >= 4)
                    break;
                dst[i] = pVSConsts[i];
            }
        }
        if (BSGraphics::gRenderer.IsShaderConstantUsed(pVShader, 23))
        {
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pVShader, 23);
            unsigned int* dst = reinterpret_cast<unsigned int*>(&pvconstants[off]);
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
            for (unsigned int i = 4; i < 8; ++i)
            {
                if (i >= 8)
                    break;
                dst[i - 4] = pVSConsts[i];
            }
        }
    }

    if (uiPassEnum & 0x80)
    {
        BSShaderProperty* pProp = apCurrentPass->pShaderProperty;
        {
            unsigned int off = pVShader->ConstantTable[16];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
            uiWindParamsConstantOffset = off * 4;
        }
        {
            unsigned int off = pVShader->ConstantTable[17];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
        }
        {
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pVShader, 15);
            float* pDst = &pvconstants[off];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
            if (pProp->IsFlagSet(0x80000000000ULL))
            {
                pDst[0] = 1.0f;
                pDst[1] = 1.0f;
                pDst[2] = 1.0f;
                pDst[3] = 1.0f;
            }
            else
            {
                pDst[0] = 0.0f;
                pDst[1] = 0.0f;
                pDst[2] = 1.0f;
                pDst[3] = 1.0f;
            }
        }
        {
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pVShader, 18);
            float* pDst = &pvconstants[off];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiVRegCount)
                uiVRegCount = regs;
            pDst[0] = DAT_146722d80.f[0];
            pDst[1] = DAT_146722d80.f[1];
            pDst[2] = DAT_146722d80.f[2];
            pDst[3] = DAT_146722d80.f[3];
        }
    }

    unsigned int uiEnvRegs = uiEmitRegs;
    if (pPShader->ConstantTable[20] != 0xFF)
    {
        unsigned int off = pPShader->ConstantTable[20];
        float* pDst = &ppconstants[off];
        uiEnvRegs = (off >> 2) + 1;
        if (pDst)
        {
            bool bHasEnvmap = pLightProp->IsFlagSet(0x80);
            BSLightingShaderMaterialEnvmap* pEnvMat = bHasEnvmap ? static_cast<BSLightingShaderMaterialEnvmap*>(pLightProp->pMaterial) : 0;
            BSLightingShaderMaterialBase* pBaseMat = static_cast<BSLightingShaderMaterialBase*>(pLightProp->pMaterial);

            BSGraphics::Texture* pEnvTex = (pEnvMat && pEnvMat->spEnvTexture.m_pObject) ? pEnvMat->spEnvTexture.m_pObject->pRendererTexture : 0;
            BSGraphics::Texture* pUseTex = pEnvTex;
            if (!pUseTex)
            {
                NiTexture* pDefTex = DAT_146721b70->spDefaultEnvmap.m_pObject;
                if (pDefTex)
                    pUseTex = pDefTex->pRendererTexture;
            }
            if (pUseTex)
            {
                unsigned int idx = BSDFCompositeShaderEnvmapAccumulator::AssignUsedTexture(pUseTex);
                if (idx < 0xFF)
                    pDst[0] = static_cast<float>(idx) + 1.0f;
                else
                    pDst[0] = 0.0f;
            }
            else
            {
                pDst[0] = 0.0f;
            }
            pDst[1] = static_cast<float>(bHasEnvmap);
            pDst[2] = bHasEnvmap ? pEnvMat->fEnvmapScale : 0.0f;
            pDst[3] = pBaseMat->fWetnessControl_EnvMapScale;
        }
    }
    if (uiEnvRegs > uiPRegCount)
        uiPRegCount = uiEnvRegs;

    BSLightingShaderMaterialBase* pMat2 = static_cast<BSLightingShaderMaterialBase*>(pLightProp->pMaterial);
    if (pMat2)
    {
        if (BSGraphics::gRenderer.IsShaderConstantUsed(pPShader, 1))
        {
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 1);
            float* pDst = &ppconstants[off];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiPRegCount)
                uiPRegCount = regs;
            pDst[2] = pMat2->fBackLightPower;
            pDst[3] = pMat2->fSubSurfaceLightRolloff;
            if (uiPassEnum & 0x200)
            {
                pDst[0] = fLODLandSpecPower.Float();
                pDst[1] = fLODLandSpecScale.Float();
            }
            else
            {
                pDst[0] = pMat2->fSmoothness;
                pDst[1] = pLightProp->IsFlagSet(1) ? pMat2->fSpecularColorScale : 0.0f;
            }
        }

        if (BSGraphics::gRenderer.IsShaderConstantUsed(pPShader, 7))
        {
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 7);
            float* pDst = &ppconstants[off];
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiPRegCount)
                uiPRegCount = regs;
            if (bHasWetness || !(uiPassEnum & 0x10000000))
            {
                pDst[0] = pMat2->fWetnessControl_SpecPowerScale;
                pDst[1] = pMat2->fWetnessControl_SpecScale;
            }
            else
            {
                pDst[0] = -1.0f;
                pDst[1] = -1.0f;
            }
        }

        if (BSGraphics::gRenderer.IsShaderConstantUsed(pPShader, 8))
        {
            NiColorA kVal(
                pMat2->fWetnessControl_SpecScale,
                pMat2->fWetnessControl_SpecPowerScale,
                pMat2->fWetnessControl_SpecMin,
                pMat2->fWetnessControl_Metalness);
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 8);
            *reinterpret_cast<NiColorA*>(&ppconstants[off]) = kVal;
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiPRegCount)
                uiPRegCount = regs;
            if (pMat2->GetFeature() == 1)
            {
                unsigned int off2 = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 8);
                BSLightingShaderMaterialEnvmap* pEnvMat = static_cast<BSLightingShaderMaterialEnvmap*>(pMat2);
                float* pDst2 = &ppconstants[off2];
                pDst2[0] = pEnvMat->bUseScreenSpaceReflections ? 1.0f : 0.0f;
                pDst2[1] = pEnvMat->bWetnessControl_UseScreenSpaceReflections ? 1.0f : 0.0f;
            }
        }

        if (BSGraphics::gRenderer.IsShaderConstantUsed(pPShader, 9))
        {
            NiColorA kVal(
                pMat2->fWetnessControl_EnvMapScale,
                pMat2->fWetnessControl_FresnelPower,
                0.0f,
                0.0f);
            unsigned int off = BSGraphics::gRenderer.GetConstantBufferOffset(pPShader, 9);
            *reinterpret_cast<NiColorA*>(&ppconstants[off]) = kVal;
            unsigned int regs = (off >> 2) + 1;
            if (regs > uiPRegCount)
                uiPRegCount = regs;
        }
    }

    param.eBlendMode = GetAlphaBlendMode(
        static_cast<const NiAlphaProperty*>(pGeom->spProperties[0]),
        static_cast<BSShaderProperty*>(pGeom->spProperties[1]));
    BSGraphics::RasterStateCullMode eCullMode = pLightProp->IsFlagSet(0x1000000000ULL)
        ? BSGraphics::RASTER_STATE_CULL_MODE_NONE
        : BSGraphics::RASTER_STATE_CULL_MODE_BACK;
    param.pGeom = pGeom;
    param.eWriteMode = eWriteMode;
    param.pTexData = texbuf;
    param.pPConstantData = ppconstants;
    param.pShaderResourceData = srbuf;
    param.eCullMode = eCullMode;
    param.pVShader = pVShader;
    param.pVConstantData = pvconstants;
    param.uiTreeAnimConstantOffset = uiTreeAnimConstantOffset;
    param.uiLandConstantOffset = 0xFFFFFFFF;
    param.uiWindParamsConstantOffset = uiWindParamsConstantOffset;
    param.uiPRegCount = uiPRegCount;
    param.uiTexCount = uiTexCount;
    param.uiVRegCount = uiVRegCount;
    param.SRCount = uiSRCount;
    param.eStencilMode = BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE;

    unsigned int uiStencilRef = pLightProp->uiStencilRef;
    if (uiStencilRef == 0 && (pGeom->spSkinInstance != 0 || pGeom->ucType == 4))
    {
        if (!pLightProp->IsFlagSet(0x4000) && !pLightProp->IsFlagSet(0x400000000000ULL))
            uiStencilRef = 1;
    }
    param.uiStencilRef = uiStencilRef;
    param.MeshLodLevels = apCurrentPass->ucLODMode;
    if (uiPassEnum & 0x1000)
        param.uiStencilRef = uiStencilRef | 0x80;

    return BuildCommandBuffer(param);
}
