// src/f4staging/f4blk_142850000_1_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include <new>
#include <string.h>
#include <DirectXMath.h>

// @f4 0x142851bd0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142851bd0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The engine's scrap-heap array: BSTArray<T, BSScrapArrayAllocator>.  src: PC_PDB_2019 (name, layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    explicit BSTArray(uint32_t auiInitialReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiInitialReserve, sizeof(T));
    }
    ~BSTArray()
    {
        Clear();
    }
    void Clear()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(static_cast<IAllocatorFunctor&>(BSTArrayAllocatorFunctor<Allocator>(this)), Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            new (static_cast<T*>(Allocator::QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiInitialReserve)
        : BSTArray<T, BSScrapArrayAllocator>(auiInitialReserve) {}
};

// src: PC_PDB_2019 (layouts)
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiCamera
{
public:
    char pad_000[0x184];
    const NiRect<float>& GetViewPort() const { return m_kPort; }
    NiRect<float> m_kPort;   // 0x184
};

namespace BSGraphics
{
    class VertexShader;
    class HullShader;
    class DomainShader;
    class PixelShader;
    class StructuredBuffer;
    class TriShape;
    class VertexBuffer;

    enum SetRenderTargetMode
    {
        SRTM_NO_CLEAR = 3
    };

    class Renderer
    {
    public:
        static Renderer& QInstance();
        void SetShaders(VertexShader* apVertexShader, HullShader* apHullShader, DomainShader* apDomainShader, PixelShader* apPixelShader);
        void CSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
        void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer);
        void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
        void PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
        void SetComputeConstants(unsigned char* apData, unsigned int auiSize);
        void ClearComputeShader();
        void DrawInstancedTriShape(TriShape* apTriShape, unsigned int auiStartIndex, unsigned int auiNumTriangles, unsigned int auiInstanceCount, unsigned __int64 auiVertexDesc, VertexBuffer* apInstanceBuffer);
    };

    class State
    {
    public:
        static State& QInstance();
        void SetCameraViewPort(const NiRect<float>& arViewPort, float afMinDepth, float afMaxDepth);
    };

    class RenderTargetManager
    {
    public:
        static RenderTargetManager& QInstance();
        void AcquireRenderTarget(int aiTarget);
        void ReleaseRenderTarget(int aiTarget);
        void SetCurrentRenderTarget(int aiSlot, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiSlice, bool abReadOnly);
        void SetCurrentViewportDefault();
        void SetTextureRenderTarget(unsigned int auiStage, int aiTarget, bool abForceAniso);
    };

    struct ViewData
    {
        NiRect<float> kViewPort;          // 0x00
        NiPoint2 kViewDepthRange;         // 0x10
        char pad_018[0x8];
        __m128 kViewUp;                   // 0x20
        __m128 kViewRight;                // 0x30
        __m128 kViewDir;                  // 0x40
        DirectX::XMMATRIX kViewMat;       // 0x50
    };

    struct RendererShadowState
    {
        unsigned int uiDirty;                       // 0x000
        char pad_004[0x10];
        unsigned int uiPSTextureDirty;              // 0x014
        unsigned int uiPSTextureStateDirty;         // 0x018
        char pad_01c[0x8c];
        int eDepthStencilDepthMode;                 // 0x0a8
        int eDepthStencilStencilMode;               // 0x0ac
        int eDepthStencilExMode;                    // 0x0b0
        unsigned int uiStencilRef;                  // 0x0b4
        int eRasterStateFillMode;                   // 0x0b8
        int eRasterStateCullMode;                   // 0x0bc
        int eRasterStateDepthBiasMode;              // 0x0c0
        int eRasterStateScissorMode;                // 0x0c4
        int eAlphaBlendMode;                        // 0x0c8
        int eAlphaBlendAlphaToCoverage;             // 0x0cc
        int eAlphaBlendWriteMode;                   // 0x0d0
        char pad_0d4[0x28c];
        int ePSTextureAddressMode[16];              // 0x360
        int ePSTextureFilterMode[16];               // 0x3a0
        void* pPSTexture[16];                       // 0x3e0
        char pad_460[0x250];
        NiPoint3A PosAdjust;                        // 0x6b0
        NiPoint3A PreviousPosAdjust;                // 0x6c0
        ViewData CameraData;                        // 0x6d0

        static RendererShadowState& QInstance();

        void SetPSTextureAddressMode(unsigned int auiStage, int aeMode)
        {
            if (ePSTextureAddressMode[auiStage] != aeMode)
            {
                ePSTextureAddressMode[auiStage] = aeMode;
                uiPSTextureStateDirty |= 1 << auiStage;
            }
        }
        void SetPSTextureFilterMode(unsigned int auiStage, int aeMode)
        {
            if (ePSTextureFilterMode[auiStage] != aeMode)
            {
                uiPSTextureStateDirty |= 1 << auiStage;
                ePSTextureFilterMode[auiStage] = aeMode;
            }
        }
        void SetPSTexture(unsigned int auiStage, void* apTexture)
        {
            if (pPSTexture[auiStage] != apTexture)
            {
                uiPSTextureDirty |= 1 << auiStage;
                pPSTexture[auiStage] = apTexture;
            }
        }
        void SetDepthStencilDepthMode(int aeMode)
        {
            if (eDepthStencilDepthMode != aeMode)
            {
                uiDirty |= 4;
                eDepthStencilDepthMode = aeMode;
            }
        }
        void SetDepthStencilStencilMode(int aeMode, unsigned int auiStencilRef)
        {
            if (eDepthStencilStencilMode != aeMode || uiStencilRef != auiStencilRef)
            {
                uiDirty |= 4;
                eDepthStencilStencilMode = aeMode;
                uiStencilRef = auiStencilRef;
            }
        }
        void SetRasterStateCullMode(int aeMode)
        {
            if (eRasterStateCullMode != aeMode)
            {
                uiDirty |= 8;
                eRasterStateCullMode = aeMode;
            }
        }
        void SetAlphaBlendMode(int aeMode)
        {
            if (eAlphaBlendMode != aeMode)
            {
                uiDirty |= 0x10;
                eAlphaBlendMode = aeMode;
            }
        }
        void SetAlphaBlendWriteMode(int aeMode)
        {
            if (eAlphaBlendWriteMode != aeMode)
            {
                uiDirty |= 0x10;
                eAlphaBlendWriteMode = aeMode;
            }
        }
    };

    struct Context
    {
        char pad_0000[0x1b70];
        RendererShadowState ShadowState;   // 0x1b70
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;   // BSGraphics::pCurrentContext  src: PDB 1.10.155
extern BSGraphics::Context* DAT_1461ddc68;                      // BSGraphics::pDefaultContext  src: CommonLibF4

// The shadow state of this thread's render context.  src: reasoned
inline BSGraphics::RendererShadowState& BSGraphics::RendererShadowState::QInstance()
{
    Context* pContext = DAT_146a8cb20;
    return pContext ? pContext->ShadowState : DAT_1461ddc68->ShadowState;
}

namespace BSResource
{
    // A resource entry; the state sits in bits 28-30 of its control word.  src: reasoned
    struct EntryBase
    {
        char pad_00[0xc];
        volatile unsigned int uiCtrl;   // 0x0c (atomic state word, updated via interlocked ops)

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }
    };

    struct RHandle
    {
        EntryBase* pEntry;
        bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
    };
}

namespace BSDeferredDecal
{
    class BSDFDecal : public NiRefObject
    {
    public:
        BSResource::RHandle hTextureHandles[10];   // 0x10
        char pad_060[0x64];
        unsigned short uiStencilRef;               // 0xc4
        unsigned char ucSubTex;                    // 0xc6
        unsigned char maxParralaxOcclusionSteps;   // 0xc7
        bool bMultiplicative;                      // 0xc8
        bool bUseGBufferNormals;                   // 0xc9
        bool bIsFirstInstance;                     // 0xca

        bool UseNormalTexture() const { return hTextureHandles[4].IsLoaded() || !bUseGBufferNormals; }
    };
}

class BSGeometry : public NiRefObject
{
public:
    unsigned __int64 GetVertexDesc() const;

    char pad_010[0x138];
    BSGraphics::TriShape* GetRendererData() const { return static_cast<BSGraphics::TriShape*>(pRendererData); }
    void* pRendererData;           // 0x148
    unsigned __int64 uiVertexDesc; // 0x150
    unsigned char ucType;          // 0x158
    bool Registered;               // 0x159
};

class BSTriShape : public BSGeometry
{
public:
    unsigned int GetTriangleCount() const { return TriangleCount; }
    unsigned int TriangleCount;    // 0x160
    unsigned short VertexCount;    // 0x164
};

class BSShaderUtil
{
public:
    static BSGeometry* GenerateBox(float afX, float afY, float afZ, NiColorA akColor, bool abWireframe);
};

class BSShader
{
public:
    char pad_000[0x118];
};

class BSDFCompositeShader : public BSShader
{
public:
    void SetupDecalGeometry(BSDeferredDecal::BSDFDecal* __restrict apDecal, unsigned int auiInstanceStart, bool abUseNormalTexture);

    unsigned int uiCurrentTechniqueID;   // 0x118
    unsigned int uiCurrentDecl;          // 0x11c
};

class BSShaderManager
{
public:
    static BSShader* GetShader(int aeShaderType);
};

class ImageSpaceManager
{
public:
    static void Copy(int aiSource, int aiDest);
};

class BSDecalStructuredBufferManager
{
public:
    struct DecalBuffersDesc
    {
        unsigned int InputBufferElementSize;
        unsigned int OutputBufferElementSize;
        unsigned int ElementCount;
        const void* pInputData;
    };

    void AcquireBuffers(const DecalBuffersDesc& arDesc, BSGraphics::StructuredBuffer** appInput, BSGraphics::StructuredBuffer** appOutput);
    void ReleaseBuffers();
};

// The decal compute shader.  src: reasoned
class BSComputeShader
{
public:
    virtual ~BSComputeShader();
    virtual void Unknown01();
    virtual void Run(unsigned int auiTechnique, unsigned int auiGroupsX, unsigned int auiGroupsY, unsigned int auiGroupsZ);
};

namespace DrawWorld
{
    struct ComputeShaderDecalsInput
    {
        void Set(const BSDeferredDecal::BSDFDecal* __restrict apDecal, bool abUseDecalNormals);

        char data[0xa0];
    };

    // The compute shader's constant buffer.  src: reasoned
    struct ComputeShaderDecalsConstants
    {
        float fViewMat[16];
        float fPosAdjust[4];
        unsigned int uiDecalCount;
    };

    void RenderDeferredDecals(BSScrapArray<BSDeferredDecal::BSDFDecal*>& arVisibleDecals, unsigned int auiInstanceGroupCount, bool aFromCreationKit);
}

extern NiPointer<BSTriShape> DAT_1467232f0;                    // DrawWorld::spUnitBox  src: PDB 1.10.155
extern const NiColorA DAT_143848ca0;                           // NiColorA::WHITE  src: PDB 1.10.155
extern BSGraphics::RenderTargetManager DAT_14384fd30;          // BSGraphics::gRenderTargetManager  src: PDB 1.10.155
extern BSGraphics::Renderer DAT_1461e0900;                     // BSGraphics::gRenderer  src: PDB 1.10.155
extern BSGraphics::State DAT_146541ef0;                        // BSGraphics::gState  src: reasoned
inline BSGraphics::RenderTargetManager& BSGraphics::RenderTargetManager::QInstance() { return DAT_14384fd30; }
inline BSGraphics::Renderer& BSGraphics::Renderer::QInstance() { return DAT_1461e0900; }
inline BSGraphics::State& BSGraphics::State::QInstance() { return DAT_146541ef0; }
extern BSDecalStructuredBufferManager DAT_146723380;           // DrawWorld::decalBufferManager  src: PDB 1.10.155
extern BSComputeShader* DAT_146723a28;                         // BSDFDecals_Compute::pDFDecalCS  src: PDB 1.10.155
extern NiCamera* DAT_146723238;                                // the world camera  src: reasoned
extern float DAT_1467231bc;                                    // decal pass minimum depth  src: reasoned
extern float DAT_1438c937c;                                    // decal pass maximum depth  src: reasoned

// src: PC_PDB_2019 0x142851bd0
void DrawWorld::RenderDeferredDecals(BSScrapArray<BSDeferredDecal::BSDFDecal*>& arVisibleDecals, unsigned int auiInstanceGroupCount, bool aFromCreationKit)
{
    unsigned int uiDecalCount = arVisibleDecals.QSize();
    if (uiDecalCount == 0)
        return;

    if (!DAT_1467232f0)
    {
        DAT_1467232f0 = static_cast<BSTriShape*>(BSShaderUtil::GenerateBox(1.0f, 1.0f, 1.0f, DAT_143848ca0, false));
    }

    BSGraphics::RenderTargetManager::QInstance().AcquireRenderTarget(28);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    ImageSpaceManager::Copy(27, 28);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(1, 27, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentViewportDefault();
    BSGraphics::Renderer::QInstance().SetShaders(nullptr, nullptr, nullptr, nullptr);

    MemoryManager::AutoScrapBuffer csInputBuffer(sizeof(ComputeShaderDecalsInput) * uiDecalCount, 16);
    ComputeShaderDecalsInput* pInput = static_cast<ComputeShaderDecalsInput*>(csInputBuffer.pPtr);
    for (unsigned int i = 0; i < uiDecalCount; ++i)
        pInput[i].Set(arVisibleDecals[i], !aFromCreationKit);

    BSDecalStructuredBufferManager::DecalBuffersDesc desc;
    desc.InputBufferElementSize = sizeof(ComputeShaderDecalsInput);
    desc.OutputBufferElementSize = 224;
    desc.ElementCount = uiDecalCount;
    desc.pInputData = csInputBuffer.pPtr;
    BSGraphics::StructuredBuffer* pDecalCSInput = nullptr;
    BSGraphics::StructuredBuffer* pDecalCSOutput = nullptr;
    DAT_146723380.AcquireBuffers(desc, &pDecalCSInput, &pDecalCSOutput);
    BSGraphics::Renderer::QInstance().CSSetStructuredBufferSR(0, pDecalCSInput);
    BSGraphics::Renderer::QInstance().CSSetStructuredBufferUAV(0, pDecalCSOutput);

    ComputeShaderDecalsConstants constantBuffer;
    DirectX::XMMATRIX rviewMat = BSGraphics::RendererShadowState::QInstance().CameraData.kViewMat;
    memcpy_s(constantBuffer.fViewMat, sizeof(constantBuffer.fViewMat), &rviewMat, sizeof(rviewMat));
    memcpy_s(constantBuffer.fPosAdjust, sizeof(constantBuffer) - offsetof(ComputeShaderDecalsConstants, fPosAdjust),
             &BSGraphics::RendererShadowState::QInstance().PosAdjust, sizeof(NiPoint3A));
    constantBuffer.uiDecalCount = uiDecalCount;
    BSGraphics::Renderer::QInstance().SetComputeConstants(reinterpret_cast<unsigned char*>(&constantBuffer), sizeof(constantBuffer));
    DAT_146723a28->Run(0, (uiDecalCount + 63) >> 6, 1, 1);
    BSGraphics::Renderer::QInstance().CSSetStructuredBufferUAV(0, nullptr);
    BSGraphics::Renderer::QInstance().CSSetStructuredBufferSR(0, nullptr);
    BSGraphics::Renderer::QInstance().ClearComputeShader();

    BSScrapArray<unsigned int> rInstancesPerGroup(auiInstanceGroupCount);
    unsigned int uiInstanceCount = 0;
    for (unsigned int i = 0; i < uiDecalCount; ++i)
    {
        ++uiInstanceCount;
        if (i + 1 >= uiDecalCount)
        {
            rInstancesPerGroup.Add(uiInstanceCount);
        }
        else if (arVisibleDecals[i + 1]->bIsFirstInstance)
        {
            rInstancesPerGroup.Add(uiInstanceCount);
            uiInstanceCount = 0;
        }
        arVisibleDecals[i]->bIsFirstInstance = false;
    }

    NiPoint2 previousDepthRange = BSGraphics::RendererShadowState::QInstance().CameraData.kViewDepthRange;
    BSGraphics::State::QInstance().SetCameraViewPort(DAT_146723238->GetViewPort(), DAT_1467231bc, DAT_1438c937c);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(0, 26, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(1, 27, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(2, 29, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(3, 30, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentViewportDefault();

    BSTriShape* pUnitBox = DAT_1467232f0;
    BSDFCompositeShader* pShader = static_cast<BSDFCompositeShader*>(BSShaderManager::GetShader(6));
    BSGraphics::Renderer::QInstance().VSSetStructuredBufferSR(8, pDecalCSOutput);
    BSGraphics::Renderer::QInstance().PSSetStructuredBufferSR(8, pDecalCSOutput);
    BSGraphics::RenderTargetManager::QInstance().SetTextureRenderTarget(1, 28, false);

    BSGraphics::RendererShadowState& rState = BSGraphics::RendererShadowState::QInstance();
    rState.SetPSTextureAddressMode(1, 0);
    rState.SetPSTextureFilterMode(1, 0);
    BSGraphics::RendererShadowState::QInstance().SetDepthStencilDepthMode(1);
    unsigned int uiFirstDecal = 0;
    pShader->uiCurrentTechniqueID = 0;

    for (unsigned int uiGroup = 0; uiGroup < auiInstanceGroupCount; ++uiGroup)
    {
        BSDeferredDecal::BSDFDecal* pDecal = arVisibleDecals[uiFirstDecal];
        bool bUseNormalTexture = pDecal->UseNormalTexture();
        BSGraphics::Context* pContext = DAT_146a8cb20;
        unsigned int uiStencilRef = pDecal->uiStencilRef;
        BSGraphics::RendererShadowState* pDecalState = pContext ? &pContext->ShadowState : &DAT_1461ddc68->ShadowState;
        pDecalState->SetDepthStencilStencilMode(21, uiStencilRef);
        pShader->SetupDecalGeometry(pDecal, uiFirstDecal, bUseNormalTexture);
        unsigned int uiInstances = rInstancesPerGroup[uiGroup];
        BSGraphics::Renderer::QInstance().DrawInstancedTriShape(pUnitBox->GetRendererData(), 0, pUnitBox->GetTriangleCount(), uiInstances, pUnitBox->GetVertexDesc(), nullptr);
        uiFirstDecal += uiInstances;
    }

    BSGraphics::Renderer::QInstance().VSSetStructuredBufferSR(8, nullptr);
    BSGraphics::Renderer::QInstance().PSSetStructuredBufferSR(8, nullptr);
    BSGraphics::RendererShadowState::QInstance().SetPSTexture(1, nullptr);
    DAT_146723380.ReleaseBuffers();
    BSGraphics::RenderTargetManager::QInstance().ReleaseRenderTarget(28);
    BSGraphics::RendererShadowState::QInstance().SetPSTexture(7, nullptr);
    BSGraphics::RendererShadowState::QInstance().SetRasterStateCullMode(1);
    BSGraphics::RendererShadowState::QInstance().SetAlphaBlendWriteMode(1);
    BSGraphics::RendererShadowState::QInstance().SetAlphaBlendMode(0);
    BSGraphics::RendererShadowState::QInstance().SetDepthStencilDepthMode(3);
    BSGraphics::RendererShadowState::QInstance().SetDepthStencilStencilMode(0, 255);
    BSGraphics::State::QInstance().SetCameraViewPort(DAT_146723238->GetViewPort(), previousDepthRange.x, previousDepthRange.y);
}
}   // namespace f4m_142851bd0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
