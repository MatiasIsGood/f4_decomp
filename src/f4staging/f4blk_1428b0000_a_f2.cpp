// src/f4staging/f4blk_1428b0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include <math.h>
#include <float.h>
#include <d3d11.h>
#include <DirectXMath.h>

// @f4 0x1428bab50
namespace f4m_1428bab50 {

// Classes the shared headers do not declare yet. Names and offsets are the PDB layouts of these classes, cut down to
// what this function uses.
class BSShader;
class BSInstanceGroupPass;
class BSLight;
class BSMergeInstancedTriShape;
class BSLeafAnimNode;

struct NiColorA
{
    float r, g, b, a;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

extern float DAT_146722200[]; // scratch vertex constants
extern float DAT_146722240[]; // scratch pixel constants

namespace BSGraphics
{
    class StructuredBuffer;
    class ByteBuffer;
    class VertexBuffer;
    class IndexBuffer;

    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE,
        CONSTANT_GROUP_LEVEL_MATERIAL,
        CONSTANT_GROUP_LEVEL_GEOMETRY
    };

    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    class VertexShader
    {
    public:
        unsigned int uiID;
        ID3D11VertexShader* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
        unsigned __int64 uiShaderDesc;
        unsigned char ConstantTable[32];
    };

    class PixelShader
    {
    public:
        unsigned int uiID;
        ID3D11PixelShader* pShader;
        ConstantGroup ConstantBuffers[3];
        unsigned char ConstantTable[32];
    };

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        char unknown08[0x34];
        unsigned char uiMinLOD;
    };

    class RendererShadowState
    {
    public:
        int uiDirty;                              // 0x0
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;                     // 0x14
        int uiPSTextureStateDirty;                // 0x18
        char unknown1C[0x8C];
        int eDepthStencilDepthMode;               // 0xA8
        int eDepthStencilStencilMode;             // 0xAC
        int eDepthStencilExMode;
        unsigned int uiStencilRef;                // 0xB4
        int eRasterStateFillMode;
        int eRasterStateCullMode;                 // 0xBC
        int eRasterStateDepthBiasMode;            // 0xC0
        int eRasterStateScissorMode;
        int eAlphaBlendMode;                      // 0xC8
        int eAlphaBlendAlphaToCoverage;
        int eAlphaBlendWriteMode;                 // 0xD0
        char unknownD4[0x28C];
        int ePSTextureAddressMode[16];            // 0x360
        int ePSTextureFilterMode[16];             // 0x3A0
        ID3D11ShaderResourceView* pPSTexture[16]; // 0x3E0
        unsigned int uiPSTextureMinLodMode[16];   // 0x460
        char unknown4A0[0x180];
        ID3D11Buffer* pVertexConstantBuffer[3];   // 0x620
        ID3D11Buffer* pPixelConstantBuffer[3];    // 0x638
    };

    class Context
    {
    public:
        char unknown0000[0x1B70];
        RendererShadowState ShadowState;
    };

    // Groups of render state the shadow copy marks as changed.
    enum ShadowStateDirty
    {
        DIRTY_DEPTH_STENCIL = 0x4,
        DIRTY_RASTER_STATE = 0x8,
        DIRTY_ALPHA_BLEND = 0x10
    };

    class Renderer
    {
    public:
        ConstantGroup* GetShaderConstantGroup(VertexShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup* GetShaderConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
        void VSSetBufferSR(unsigned int auiSlot, ByteBuffer* apBuffer);
        void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);

        static RendererShadowState& GetShadowState();
        void SetDepthStencilDepthMode(int aeMode);
        void SetRasterStateCullMode(int aeMode);
        void SetRasterStateDepthBiasMode(int aeMode);
        void SetAlphaBlendMode(int aeMode);
        void SetAlphaBlendWriteMode(int aeMode);
        void SetTexture(unsigned int auiStage, Texture* apTexture);
        void SetTextureMode(unsigned int auiStage, int aeAddrMode, int aeFilterMode);
    };

    extern Renderer gRenderer;
    void CheckCurrentThread();
}

void FUN_141d0d9c0(BSGraphics::Renderer* pRenderer, unsigned int uiSlot, BSGraphics::VertexBuffer* pBuffer); // BSGraphics::Renderer::VSSetBufferSR
void FUN_141d0da00(BSGraphics::Renderer* pRenderer, unsigned int uiSlot, BSGraphics::IndexBuffer* pBuffer); // BSGraphics::Renderer::VSSetBufferSR
void* FUN_14291b390(int iConstant);

extern BSGraphics::VertexShader* DAT_146732e10; // current vertex shader
extern BSGraphics::PixelShader* DAT_146732e28;  // current pixel shader
extern unsigned int DAT_146721ab8;
extern unsigned long long DAT_146721cec;
extern unsigned long long DAT_146721cf4;
extern float DAT_146721cd8;
extern float DAT_146721bfc;
extern float DAT_146721c00;
extern float DAT_146721ad4;
extern float DAT_146721bac;
extern float DAT_146721ad8;
extern class BSFadeNode* DAT_146721a28;
extern float DAT_14309856c;
extern float DAT_143098570;
extern float DAT_1438c5098;
extern float DAT_1438c509c;

// Per-thread renderer state.
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;

namespace BSGraphics
{
    __forceinline RendererShadowState& Renderer::GetShadowState()
    {
        Context* pContext = DAT_146a8cb20;
        if (!pContext)
            return DAT_1461ddc68->ShadowState;
        return pContext->ShadowState;
    }

    __forceinline void Renderer::SetDepthStencilDepthMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eDepthStencilDepthMode != aeMode)
        {
            State.uiDirty |= DIRTY_DEPTH_STENCIL;
            State.eDepthStencilDepthMode = aeMode;
        }
    }

    __forceinline void Renderer::SetRasterStateCullMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eRasterStateCullMode != aeMode)
        {
            State.uiDirty |= DIRTY_RASTER_STATE;
            State.eRasterStateCullMode = aeMode;
        }
    }

    __forceinline void Renderer::SetRasterStateDepthBiasMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eRasterStateDepthBiasMode != aeMode)
        {
            State.uiDirty |= DIRTY_RASTER_STATE;
            State.eRasterStateDepthBiasMode = aeMode;
        }
    }

    __forceinline void Renderer::SetAlphaBlendMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eAlphaBlendMode != aeMode)
        {
            State.uiDirty |= DIRTY_ALPHA_BLEND;
            State.eAlphaBlendMode = aeMode;
        }
    }

    __forceinline void Renderer::SetAlphaBlendWriteMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eAlphaBlendWriteMode != aeMode)
        {
            State.uiDirty |= DIRTY_ALPHA_BLEND;
            State.eAlphaBlendWriteMode = aeMode;
        }
    }

    __forceinline void Renderer::SetTexture(unsigned int auiStage, Texture* apTexture)
    {
        ID3D11ShaderResourceView* pResource = apTexture ? apTexture->pSRView : 0;
        RendererShadowState& State = GetShadowState();
        if (State.pPSTexture[auiStage] != pResource)
        {
            State.uiPSTextureDirty |= 1 << auiStage;
            State.pPSTexture[auiStage] = pResource;
            if (apTexture)
            {
                unsigned int uiMinLOD = apTexture->uiMinLOD;
                if (State.uiPSTextureMinLodMode[auiStage] != uiMinLOD)
                {
                    State.uiPSTextureMinLodMode[auiStage] = uiMinLOD;
                    State.uiPSTextureStateDirty |= 1 << auiStage;
                }
            }
        }
    }

    __forceinline void Renderer::SetTextureMode(unsigned int auiStage, int aeAddrMode, int aeFilterMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.ePSTextureAddressMode[auiStage] != aeAddrMode)
        {
            State.uiPSTextureStateDirty |= 1 << auiStage;
            State.ePSTextureAddressMode[auiStage] = aeAddrMode;
        }
        if (State.ePSTextureFilterMode[auiStage] != aeFilterMode)
        {
            State.uiPSTextureStateDirty |= 1 << auiStage;
            State.ePSTextureFilterMode[auiStage] = aeFilterMode;
        }
    }
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1A0();
    virtual void unknownVirtual1A8();
    virtual void unknownVirtual1B0();
    virtual void unknownVirtual1B8();
    virtual void unknownVirtual1C0();
    virtual void unknownVirtual1C8();
    virtual void unknownVirtual1D0();
    virtual void unknownVirtual1D8();
    virtual void unknownVirtual1E0();
    virtual void unknownVirtual1E8();
    virtual void unknownVirtual1F0();
    virtual BSMergeInstancedTriShape* IsMergeInstancedTriShape();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual const BSLeafAnimNode* IsLeafAnimNode() const;
    virtual BSLeafAnimNode* IsLeafAnimNode();

    char unknown008[0x68];
    NiTransform m_kWorld;         // 0x70
    NiBound m_kWorldBound;        // 0xB0
    char unknown0C0[0x60];
};

class BSFadeNode : public NiAVObject
{
public:
    char unknown120[0xA0];
};

class BSLeafAnimNode : public BSFadeNode
{
public:
    float GetAdjustedAmplitude() const;

    float fSqrDistanceToCamera;   // 0x1C0
    float fLeafAmplitudeRefr;
    float fLeafFrequency;         // 0x1C8
    float fRunningTime;
    float fPreviousTimer;         // 0x1D0
};

class BSGeometry : public NiAVObject
{
public:
    char unknown120[0x28];
    void* pRendererData;          // 0x148
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;         // 0x158
};

class BSMergeInstancedTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
    char unknown168[8];
    BSGraphics::StructuredBuffer* pShapeDataBuffer; // 0x170
    BSGraphics::ByteBuffer* pLookupTableBuffer;     // 0x178
    unsigned int pVertexShaderConstants[8];         // 0x180
};

class NiTexture
{
public:
    char unknown00[0x38];
    BSGraphics::Texture* pRendererTexture; // 0x38
};

class NiAlphaProperty
{
public:
    char unknown00[0x28];
    unsigned short m_uFlags;               // 0x28
    unsigned char m_ucAlphaTestRef;        // 0x2A
};

class BSEffectShaderData
{
public:
    char unknown00[0x20];
    NiTexture* spBlockOutTexture;          // 0x20
    char unknown28[0x54];
    unsigned char ucAlphaTestRef;          // 0x7C
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1A0();
    virtual void unknownVirtual1A8();
    virtual unsigned int GetMaterialType();

    char unknown08[0x28];
    unsigned __int64 ulFlags;              // 0x30
    char unknown38[0x10];
    BSFadeNode* pFadeNode;                 // 0x48
    BSEffectShaderData* pEffectData;       // 0x50
    char unknown58[0x18];
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    char unknown70[0x64];
    float fEnvmapLODFade;                  // 0xD4
    char unknownD8[0x10];
};

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    char unknownE8[0xC];
    float fWavePeriod;                     // 0xF4
};

class BSRenderPass
{
public:
    NiAlphaProperty* GetAlphaProperty() const;

    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};

class BSShaderAccumulator
{
public:
    char unknown000[0xB4];
    NiColorA kSilhouetteColor;             // 0xB4
    char unknown0C4[0x4AC];
    __m128 kEyePosition;                   // 0x570
};

class BSUtilities
{
public:
    static void GetInverseWorldMatrix(const NiTransform& kTransform, bool bInvert, DirectX::XMMATRIX& kResult);
};

BSShaderAccumulator* FUN_1427d6ff0(); // the current accumulator

class BSUtilityShader
{
public:
    virtual ~BSUtilityShader();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);

    // Where a constant of the current shader lives in its constant group. Constants the shader does not use
    // go to a scratch array.
    __forceinline float* GetVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiConstant)
    {
        unsigned char ucIndex = DAT_146732e10->ConstantTable[auiConstant];
        if (ucIndex != 0xFF)
            return &apGroup->pData[ucIndex];
        return DAT_146722200;
    }

    __forceinline float* GetPixelConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiConstant)
    {
        unsigned char ucIndex = DAT_146732e28->ConstantTable[auiConstant];
        if (ucIndex != 0xFF)
            return &apGroup->pData[ucIndex];
        return DAT_146722240;
    }

    char unknown008[0x110];
    unsigned int uiCurrentTechniqueID;     // 0x118
    unsigned int uiCurrentDecl;
};

// Copies one float4 of the eight-float geometry block (starting at uiFirst) into a constant.
static __forceinline void CopyGeometryConstant(float* pDest, const unsigned int* pSrc, unsigned int uiFirst)
{
    for (unsigned int i = uiFirst; i < 8; ++i)
    {
        if (i >= uiFirst + 4)
            break;
        reinterpret_cast<unsigned int*>(pDest)[i - uiFirst] = pSrc[i];
    }
}

// The world transform as a 4x4 matrix with the scale folded into the rotation.
static __forceinline DirectX::XMMATRIX ObjectMatrix(const NiTransform& kWorld)
{
    DirectX::XMVECTOR vTranslate = _mm_load_ps(&kWorld.m_Translate.x);
    DirectX::XMVECTOR vScale = DirectX::XMVectorSplatW(vTranslate);
    DirectX::XMMATRIX kMatrix(
        _mm_mul_ps(_mm_load_ps(kWorld.m_Rotate.m_pEntry[0].m_pt), vScale),
        _mm_mul_ps(_mm_load_ps(kWorld.m_Rotate.m_pEntry[1].m_pt), vScale),
        _mm_mul_ps(_mm_load_ps(kWorld.m_Rotate.m_pEntry[2].m_pt), vScale),
        DirectX::XMVectorOrInt(DirectX::XMVectorAndInt(vTranslate, DirectX::g_XMMask3), DirectX::g_XMIdentityR3));
    return kMatrix;
}

// Approximate 1/sqrt(x): bit-level first guess and one Newton step.
static __forceinline float FastInvSqrt(float x)
{
    float fHalf = 0.5f * x;
    int i = *reinterpret_cast<int*>(&x);
    i = 0x5F3759DF - (i >> 1);
    x = *reinterpret_cast<float*>(&i);
    return x * (1.5f - fHalf * x * x);
}

static __forceinline float FastSqrt(float fValue)
{
    return fValue * FastInvSqrt(fValue);
}

// src: PC_PDB_2019 0x1428bab50
void BSUtilityShader::SetupGeometry(BSRenderPass* apCurrentPass)
{
    BSShaderProperty* pProperty = apCurrentPass->pShaderProperty;

    if (pProperty)
    {
        if ((pProperty->ulFlags & 0x1000000000ull) > 0)
            BSGraphics::gRenderer.SetRasterStateCullMode(0);
    }

    if (apCurrentPass->pGeometry->ucType == 0xF)
        return;

    NiColorA silhouetteColor;
    BSGraphics::ConstantGroup* pVertexGroup = BSGraphics::gRenderer.GetShaderConstantGroup(DAT_146732e10, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    BSGraphics::ConstantGroup* pPixelGroup = BSGraphics::gRenderer.GetShaderConstantGroup(DAT_146732e28, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    BSGeometry* pGeometry = apCurrentPass->pGeometry;

    BSMergeInstancedTriShape* pMerged = pGeometry->IsMergeInstancedTriShape();
    if (pMerged)
    {
        BSGraphics::TriShape* pBuffers = static_cast<BSGraphics::TriShape*>(pMerged->pRendererData);
        FUN_141d0d9c0(&BSGraphics::gRenderer, 5, pBuffers->pVB);
        FUN_141d0da00(&BSGraphics::gRenderer, 6, pBuffers->pIB);
        BSGraphics::gRenderer.VSSetBufferSR(7, pMerged->pLookupTableBuffer);
        BSGraphics::gRenderer.VSSetStructuredBufferSR(8, pMerged->pShapeDataBuffer);

        if (DAT_146732e10->ConstantTable[8] != 0xFF)
        {
            FUN_14291b390(8);
            float* pDest = GetVertexConstant(pVertexGroup, 8);
            const unsigned int* pSrc = pMerged->pVertexShaderConstants;
            CopyGeometryConstant(pDest, pSrc, 0);
        }

        if (DAT_146732e10->ConstantTable[9] != 0xFF)
        {
            FUN_14291b390(9);
            float* pDest = GetVertexConstant(pVertexGroup, 9);
            const unsigned int* pSrc = pMerged->pVertexShaderConstants;
            CopyGeometryConstant(pDest, pSrc, 4);
        }
    }

    const NiTransform* pWorld = &pGeometry->m_kWorld;
    BSEffectShaderData* pEffectData = 0;
    if (DAT_146732e10->ConstantTable[0] != 0xFF)
    {
        FUN_14291b390(0);
        float* pDest = GetVertexConstant(pVertexGroup, 0);
        *reinterpret_cast<DirectX::XMMATRIX*>(pDest) = DirectX::XMMatrixTranspose(ObjectMatrix(*pWorld));
    }
    unsigned int uiTechnique = uiCurrentTechniqueID;
    if ((uiTechnique & 0x1C000) == 0)
    {
        if (DAT_146721ab8 == 0x23)
            BSGraphics::gRenderer.SetAlphaBlendWriteMode(0);

        if (uiCurrentTechniqueID & 0x400000)
        {
            BSGraphics::gRenderer.SetDepthStencilDepthMode(1);
            BSGraphics::gRenderer.SetRasterStateDepthBiasMode(1);
            BSGraphics::gRenderer.SetAlphaBlendMode(1);
            unsigned long long* pDest = reinterpret_cast<unsigned long long*>(GetPixelConstant(pPixelGroup, 2));
            pDest[0] = DAT_146721cec;
            pDest[1] = DAT_146721cf4;
        }

        if (uiCurrentTechniqueID & 0x100000)
        {
            pEffectData = pProperty->pEffectData;
            if (pEffectData)
            {
                NiTexture* pTexture = pEffectData->spBlockOutTexture;
                if (pTexture)
                {
                    BSGraphics::gRenderer.SetTexture(0, pTexture->pRendererTexture);
                    BSGraphics::gRenderer.SetTextureMode(0, 3, 3);
                    BSGraphics::gRenderer.SetRasterStateDepthBiasMode(1);
                    BSGraphics::gRenderer.SetDepthStencilDepthMode(1);
                    BSGraphics::gRenderer.SetAlphaBlendWriteMode(0);
                }
            }
        }

        uiTechnique = uiCurrentTechniqueID;
        if ((uiTechnique & 0x200) && (uiTechnique & 0x1000))
        {
            BSGraphics::RendererShadowState& State = BSGraphics::gRenderer.GetShadowState();
            if (State.eDepthStencilStencilMode != 1 || State.uiStencilRef != 0xFF)
            {
                State.uiDirty |= BSGraphics::DIRTY_DEPTH_STENCIL;
                State.eDepthStencilStencilMode = 1;
                State.uiStencilRef = 0xFF;
            }
            BSGraphics::gRenderer.SetAlphaBlendWriteMode(0);
            BSGraphics::gRenderer.SetDepthStencilDepthMode(0);
            *GetVertexConstant(pVertexGroup, 7) = DAT_146721cd8;
        }
        else
        {
            if (uiTechnique & 0x200)
            {
                float* pDest = GetVertexConstant(pVertexGroup, 2);
                if (uiTechnique & 0x400)
                {
                    DirectX::XMMATRIX d3dInvWorld;
                    BSUtilities::GetInverseWorldMatrix(*pWorld, false, d3dInvWorld);
                    __m128 vEye = FUN_1427d6ff0()->kEyePosition;
                    __m128 vResult = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vEye, vEye, 0xAA), d3dInvWorld.r[2]), d3dInvWorld.r[3]);
                    vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(vEye, vEye, 0x55), d3dInvWorld.r[1]));
                    vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(vEye, vEye, 0x00), d3dInvWorld.r[0]));
                    vResult = _mm_div_ps(vResult, _mm_shuffle_ps(vResult, vResult, 0xFF));
                    _mm_store_ss(&pDest[0], vResult);
                    __m128 vY = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(1, 1, 1, 1));
                    _mm_store_ss(&pDest[1], vY);
                    __m128 vZ = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(2, 2, 2, 2));
                    _mm_store_ss(&pDest[2], vZ);
                }
                if (pProperty->GetMaterialType() == 8)
                    pDest[3] = static_cast<BSLightingShaderProperty*>(pProperty)->fEnvmapLODFade;
                else
                    pDest[3] = 1.0f;

                // Depth mode 3 when the property's top flag bit is set, 1 otherwise.
                if ((pProperty->ulFlags & 0x8000000000000000ull) > 0)
                {
                    BSGraphics::RendererShadowState& State = BSGraphics::gRenderer.GetShadowState();
                    if (State.eDepthStencilDepthMode != 3)
                    {
                        State.eDepthStencilDepthMode = 3;
                        State.uiDirty |= BSGraphics::DIRTY_DEPTH_STENCIL;
                    }
                }
                else
                {
                    BSGraphics::RendererShadowState& State = BSGraphics::gRenderer.GetShadowState();
                    if (State.eDepthStencilDepthMode != 1)
                    {
                        State.eDepthStencilDepthMode = 1;
                        State.uiDirty |= BSGraphics::DIRTY_DEPTH_STENCIL;
                    }
                }
            }

            uiTechnique = uiCurrentTechniqueID;
            if (uiTechnique & 0x20000)
            {
                float fParam = static_cast<float>(apCurrentPass->ucExtraParam);
                float fLow = (128.0f - fParam) * (1.0f / 128.0f);
                if (fLow > 1.0f)
                    fLow = 1.0f;
                else if (fLow < 0.0f)
                    fLow = 0.0f;
                float fMid = (128.0f - fabsf(fParam - 128.0f)) * (1.0f / 128.0f);
                if (fMid > 1.0f)
                    fMid = 1.0f;
                else if (fMid < 0.0f)
                    fMid = 0.0f;
                float fHigh = (fParam - 128.0f) * (1.0f / 127.0f);
                if (fHigh > 1.0f)
                    fHigh = 1.0f;
                else if (fHigh < 0.0f)
                    fHigh = 0.0f;
                float* pDest = GetPixelConstant(pPixelGroup, 2);
                pDest[0] = fHigh;
                pDest[1] = fLow;
                pDest[2] = fMid;
                pDest[3] = 1.0f;
            }
            else if (uiTechnique & 0x80000)
            {
                float* pDest = GetPixelConstant(pPixelGroup, 2);
                silhouetteColor = FUN_1427d6ff0()->kSilhouetteColor;
                pDest[0] = silhouetteColor.r;
                pDest[1] = silhouetteColor.g;
                pDest[2] = silhouetteColor.b;
                pDest[3] = 1.0f;
            }
            else if (uiTechnique & 0x1000000)
            {
                if (DAT_146721ab8 != 0x23)
                    BSGraphics::gRenderer.SetAlphaBlendWriteMode(2);
                if (uiCurrentTechniqueID & 0x20000000)
                {
                    float* pDest = GetPixelConstant(pPixelGroup, 2);
                    pDest[0] = 1.0f;
                    pDest[1] = 1.0f;
                    pDest[2] = 1.0f;
                    pDest[3] = 1.0f;
                }
            }
        }
    }

    if ((uiCurrentTechniqueID & 0x4000000) && DAT_146732e10->ConstantTable[6] != 0xFF)
    {
        float* pDest = &pVertexGroup->pData[DAT_146732e10->ConstantTable[6]];
        BSFadeNode* pFadeNode = pProperty->pFadeNode;
        const BSLeafAnimNode* pLeaf = pFadeNode ? static_cast<const BSFadeNode*>(pFadeNode)->IsLeafAnimNode() : 0;
        float fDistance = pLeaf ? FastSqrt(pLeaf->fSqrDistanceToCamera) : 0.0f;
        float fNear = DAT_146721bfc;
        float fFar = DAT_146721c00;
        float fAmplitude = pLeaf ? pLeaf->GetAdjustedAmplitude() : 1.0f;
        float fScaled = fAmplitude + (fDistance - fNear) / (fFar - fNear) * (0.0f - fAmplitude);
        if (fScaled < 0.0f)
            fScaled = 0.0f;
        if (fAmplitude >= fScaled)
            fAmplitude = fScaled;
        pDest[0] = (pFadeNode && pFadeNode->m_kWorldBound.m_fRadius > 0.0f) ? pFadeNode->m_kWorldBound.m_fRadius * 2.0f : FLT_MAX;
        pDest[1] = 0.0f;
        pDest[2] = pLeaf ? fAmplitude : 0.0f;
        pDest[3] = pLeaf ? pLeaf->fLeafFrequency : 1.0f;
    }

    if ((uiCurrentTechniqueID & 0x40000000) || (uiCurrentTechniqueID & 0x4000000))
    {
        if (DAT_146732e10->ConstantTable[11] != 0xFF)
        {
            BSFadeNode* pFadeNode = pProperty->pFadeNode;
            BSLeafAnimNode* pLeaf = (pFadeNode != DAT_146721a28 && pFadeNode) ? pFadeNode->IsLeafAnimNode() : 0;
            BSGrassShaderProperty* pPassProperty = static_cast<BSGrassShaderProperty*>(apCurrentPass->pShaderProperty);
            float* pDest = GetVertexConstant(pVertexGroup, 11);
            pDest[0] = DAT_146721ad4;
            pDest[1] = pPassProperty->fWavePeriod;
            pDest[2] = pLeaf ? pLeaf->fPreviousTimer : 0.0f;
            pDest[3] = DAT_14309856c * DAT_146721bac * DAT_143098570;
            float* pWind = GetVertexConstant(pVertexGroup, 12);
            pWind[0] = DAT_146721ad8 * 300.0f;
            pWind[1] = DAT_1438c5098 * 300.0f;
            pWind[2] = DAT_1438c509c;
        }
    }

    float fAlphaScale = 1.0f / 255.0f;
    float fAlphaBias = 0.0039215293f;
    if (DAT_146732e28->ConstantTable[0] != 0xFF)
    {
        NiAlphaProperty* pAlpha = apCurrentPass->GetAlphaProperty();
        if ((pAlpha && (pAlpha->m_uFlags & 1)) || (uiCurrentTechniqueID & 0x80))
        {
            float* pDest = GetPixelConstant(pPixelGroup, 0);
            if (pEffectData)
                pDest[0] = static_cast<float>(pEffectData->ucAlphaTestRef) * fAlphaScale;
            else if (pAlpha->m_uFlags & 1)
                pDest[0] = 254.0f / 255.0f;
            else
            {
                pDest[0] = static_cast<float>(pAlpha->m_ucAlphaTestRef) * fAlphaScale + fAlphaBias;
                if (pAlpha->m_ucAlphaTestRef == 4)
                    pDest[0] += fAlphaScale;
            }
        }
        else
        {
            *GetPixelConstant(pPixelGroup, 0) = 0.0f;
        }
    }

    if (uiCurrentTechniqueID & 0x10000000)
    {
        BSEffectShaderData* pBlockOutData = pProperty->pEffectData;
        if (pBlockOutData)
        {
            NiTexture* pTexture = pBlockOutData->spBlockOutTexture;
            BSGraphics::gRenderer.SetTexture(4, pTexture ? pTexture->pRendererTexture : 0);
            BSGraphics::gRenderer.SetTextureMode(4, 3, 3);
            float* pDest = GetPixelConstant(pPixelGroup, 0);
            pDest[3] = static_cast<float>(pBlockOutData->ucAlphaTestRef) * fAlphaScale + fAlphaBias;
        }
    }

    BSGraphics::CheckCurrentThread();
    if (pVertexGroup->pBuffer)
        DAT_146a8cb18->Unmap(pVertexGroup->pBuffer, 0);
    if (pPixelGroup->pBuffer)
        DAT_146a8cb18->Unmap(pPixelGroup->pBuffer, 0);
    BSGraphics::CheckCurrentThread();
    BSGraphics::RendererShadowState& State = BSGraphics::gRenderer.GetShadowState();
    if (pVertexGroup->pBuffer != State.pVertexConstantBuffer[2])
    {
        DAT_146a8cb18->VSSetConstantBuffers(2, 1, &pVertexGroup->pBuffer);
        State.pVertexConstantBuffer[2] = pVertexGroup->pBuffer;
    }
    if (pPixelGroup->pBuffer != State.pPixelConstantBuffer[2])
    {
        DAT_146a8cb18->PSSetConstantBuffers(2, 1, &pPixelGroup->pBuffer);
        State.pPixelConstantBuffer[2] = pPixelGroup->pBuffer;
    }
}
}   // namespace f4m_1428bab50
