// src/f4staging/f4blk_1428d0000_9_f2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <stddef.h>

// @f4 0x1428d9280
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1428d9280 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Saves the thread's memory context, sets a new one and puts the old one back at scope exit.
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) throw() : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

// src: RTTI
class NiCamera : public NiRefObject {
public:
    NiCamera() throw();  // Q14: Construction has no exception cleanup.
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, true); }
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

class NiVisibleArray;
// src: RTTI
class BSPortalGraphEntry {
public:
    BSPortalGraphEntry() throw();  // Q14: Construction has no exception cleanup.
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: RTTI
class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray* apVisibleSet) throw();  // Q14: Construction has no exception cleanup.
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    const NiCamera* m_pkCamera;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;
    uint16_t : 16;
    bool bIgnorePreprocess;
    uint8_t : 8;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    BSPortalGraphEntry* pPortalGraphEntry;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

namespace BSGraphics {
    // src: PC_PDB_2019 (only the member called here)
    class RenderTargetManager {
    public:
        unsigned int QShadowMapArrayDepthStencil() throw();
    };
}
extern BSGraphics::RenderTargetManager DAT_14384fd30;

class NiLight;
class NiTexture;
class BSGeometry;
class BSFadeNode;
class BSPortal;
class BSPortalGraph;
class BSMultiBoundNode;
class BSLensFlareRenderData;
class BSShaderAccumulator;
class NiAVObject;
class NiNode;

// src: PC_PDB_2019 NiRect<T> (left, right, top, bottom)
template <class T> struct NiRect {
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PC_PDB_2019 NiPlane (16 bytes)
struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019 NiFrustumPlanes (112 bytes)
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};

// src: PC_PDB_2019 BSLight (400 bytes)
class BSLight : public NiRefObject {
public:
    enum eShape { };

    virtual ~BSLight();
    void SetFrustumFOV(float afXFOV, float afYFOV, NiCamera* apCamera, float afNearClip, float afFarClip) throw();

    float fLODDimmer;                                  // +16
    float fLuminance;                                  // +20
    unsigned int usFrustumCull;                        // +24
    __declspec(align(16)) float kGoboProjection[4][4]; // +32 (DirectX::XMFLOAT4X4A)
    NiMatrix3 kShapeRotation;                          // +96
    NiPoint3A bPointPosition;                          // +144
    union {                                            // +160
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];                           // falloff power, cosine of the spot angle
    };
    NiPointer<NiLight> spLight;                        // +184
    void* lFadeNodeList[4];                            // +192 FadeNodeListT<NiPointer<BSFadeNode> > (32 bytes)
    BSSpinLock FadeNodeListLock;                       // +224
    void* kGeomListFence;                              // +232
    BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator> kMultiboundRooms;   // +240
    BSTArray<BSPortal*, BSTArrayHeapAllocator> kPortals;                   // +264
    BSTArray<NiNode*, BSTArrayHeapAllocator> kProcessedNodes;              // +288
    BSPortalGraph* pPortalGraph;                       // +312
    BSCullingProcess* pCullingProcess;                 // +320
    NiPointer<BSGeometry> spGeometry;                  // +328
    NiPointer<NiCamera> spCamera;                      // +336
    NiPointer<NiTexture> spGoboTexture;                // +344
    unsigned int uiAddFadeNodeLock;                    // +352
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool bPointLight;                                  // +368
    bool bAmbientLight;
    bool bDynamicLight;
    bool bPortalStrict;
    bool bShowDebugTexture;
    bool bAffectLand;
    bool bAffectWater;
    bool bLODFade;
    bool bSpecular;
    bool bAttenuationOnly;
    bool bIgnoreRoughness;
    bool bIgnoreRim;
    bool bOccluded;
    bool bStencilVolume;
    bool bTemporary;
    eShape kShape;                                     // +384
    BSLensFlareRenderData* pLensFlare;                 // +392
};

// src: PC_PDB_2019 BSShadowLight (512 bytes)
class BSShadowLight : public BSLight {
public:
    // src: PC_PDB_2019 BSShadowLight::ShadowMapData (240 bytes)
    struct ShadowMapData {
        __declspec(align(16)) float kProjection[4][4]; // +0 (DirectX::XMFLOAT4X4A)
        NiPointer<NiCamera> spCamera;                  // +64
        NiPointer<BSShaderAccumulator> spAccumulator;  // +72
        int iShadowMap;                                // +80
        int iShadowMapIndex;                           // +84
        NiFrustumPlanes kClipPlanes;                   // +88
        float fUnitsPerTexel;                          // +200
        int iUnitsPerTexel;                            // +204
        NiRect<unsigned int> kShadowMapRect;           // +208
        BSCullingProcess* pCullingProcess;             // +224
        bool bVisible;                                 // +232
        bool bClearRenderTarget;
        bool bResolveRenderTarget;
    };

    BSShadowLight() throw();
    virtual ~BSShadowLight();
    virtual void SetShadowMapCount(unsigned int auiCount) throw();

    unsigned int uiShadowMapCount;                     // +400
    BSTArray<ShadowMapData, BSTArrayHeapAllocator> lShadowMapData;          // +408
    unsigned int uiMaskIndex;                          // +432
    unsigned int uiAccumulationIndex;                  // +436
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kSceneAccumA;    // +440
    float fShadowBias;                                 // +464
    bool bVolumetricLight;                             // +468
    float fVolumetricLightIntensity;                   // +472
    bool bIsGodrayEmitter;                             // +476
    float fGodrayIntensity;                            // +480
    float fGodrayNearClipDistance;                     // +484
    unsigned int uiGodrayGridResolution;               // +488
    NiRect<unsigned int> kProjectedBoundingBox;        // +492
};

// src: PC_PDB_2019 BSShadowFrustumLight (528 bytes)
class BSShadowFrustumLight : public BSShadowLight {
public:
    BSShadowFrustumLight(float afXFOV, float afYFOV, float afFalloffPower, float afNearClip, float afFarClip) throw();
    virtual ~BSShadowFrustumLight();

    float fNearClip;                                   // +512
    float fFarClip;                                    // +516
    BSFadeNode* pFocusObject;                          // +520
};

static_assert(offsetof(BSLight, fSpotParam) == 160, "fSpotParam");
static_assert(offsetof(BSLight, pCullingProcess) == 320, "pCullingProcess");
static_assert(sizeof(BSLight) == 400, "BSLight");
static_assert(offsetof(BSShadowLight, lShadowMapData) == 408, "lShadowMapData");
static_assert(sizeof(BSShadowLight) == 512, "BSShadowLight");
static_assert(sizeof(BSShadowLight::ShadowMapData) == 240, "ShadowMapData");
static_assert(offsetof(BSShadowLight::ShadowMapData, iShadowMap) == 80, "iShadowMap");
static_assert(offsetof(BSShadowLight::ShadowMapData, pCullingProcess) == 224, "pCullingProcess");
static_assert(offsetof(BSShadowFrustumLight, pFocusObject) == 520, "pFocusObject");
static_assert(sizeof(BSShadowFrustumLight) == 528, "BSShadowFrustumLight");

// src: PC_PDB_2019 0x1428d9280
BSShadowFrustumLight::BSShadowFrustumLight(float afXFOV, float afYFOV, float afFalloffPower, float afNearClip, float afFarClip) throw()
{
    MemoryContextScope kScope(0x1b);
    BSShadowLight::SetShadowMapCount(1);
    static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->spCamera = new NiCamera;
    static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->pCullingProcess = new BSCullingProcess(0);
    pCullingProcess = static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->pCullingProcess;
    static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->pCullingProcess->pPortalGraphEntry = new BSPortalGraphEntry;
    ShadowMapData* pShadowMaps = static_cast<ShadowMapData*>(lShadowMapData.QBuffer());
    pShadowMaps->pCullingProcess->m_pkCamera = pShadowMaps->spCamera;
    static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->pCullingProcess->bIgnorePreprocess = true;
    pShadowMaps = static_cast<ShadowMapData*>(lShadowMapData.QBuffer());
    pShadowMaps->iShadowMap = DAT_14384fd30.QShadowMapArrayDepthStencil();
    float fFalloffPower = afFalloffPower < 1.0f ? 1.0f : afFalloffPower;
    // Q14: the second clamp is redundant; it is kept because it reproduces the original's
    // code shape (the clamped value is copied once more before the store).
    fSpotParam[0] = fFalloffPower < 1.0f ? 1.0f : fFalloffPower;
    fNearClip = afNearClip;
    fFarClip = afFarClip;
    SetFrustumFOV(afXFOV, afYFOV, static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->spCamera, fNearClip, fFarClip);
    pFocusObject = 0;
}
}   // namespace f4m_1428d9280
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
