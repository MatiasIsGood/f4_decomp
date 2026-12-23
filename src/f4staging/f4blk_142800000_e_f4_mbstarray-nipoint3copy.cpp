// src/f4staging/f4blk_142800000_e_f4_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x14280e5b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14280e5b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context
extern uint32_t DAT_1438c99a8;

class NiColor {
public:
    float r, g, b;
};

extern NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern NiColor DAT_145c0a048;    // NiColor::WHITE

BSFixedString* FUN_141b41d40(BSFixedString* apThis, const char* apString);   // BSFixedString(const char*)
void FUN_141b41e60(BSFixedString* apThis);                                  // ~BSFixedString()

class AutoMemContext {
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() { if (pObject) pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        InitialReserve(kFunctor, auiCount, sizeof(T));
    }
    ~BSTArray();

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
    void Clear()
    {
        if (data) {
            if (size)
                DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
    void SetSize(uint32_t auiSize)
    {
        bool bOk = true;
        if (size != auiSize && capacity < auiSize) {
            if (capacity == 0)
                bOk = Allocate(auiSize, sizeof(T));
            else
                bOk = Reallocate(auiSize, size, 0, 0, sizeof(T));
        }
        if (bOk)
            size = auiSize;
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class NiObjectNET : public NiRefObject {
};

void FUN_141b97820(NiObjectNET* apThis, const BSFixedString& arName);   // NiObjectNET::SetName

class NiAVObject : public NiObjectNET {
public:
    uint8_t pad_0010[0xbc - 0x10];
    float fLocalScale;                 // 0xbc
    uint8_t pad_00c0[0x108 - 0xc0];
    volatile uint64_t uiFlags;         // 0x108
    uint8_t pad_0110[0x120 - 0x110];
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned int auiChildren);

    uint8_t pad_0120[0x140 - 0x120];
};

class NiLight : public NiAVObject {
public:
    void SetDiffuseColor(const NiColor& arColor) { kDiff = arColor; }
    void SetSpecularColor(const NiColor& arColor) { kSpec = arColor; }

    NiColor kDiff;                     // 0x120 (fields from the base's tail)
    NiColor kSpec;                     // 0x12c
    uint8_t pad_0138[0x190 - 0x138];
};

class NiDirectionalLight : public NiLight {
public:
    NiDirectionalLight();
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, true); }
};

class BSLight : public NiRefObject {
public:
    BSLight();
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, true); }
    virtual void SetLight(NiLight* apLight);

    uint8_t pad_0010[0x190 - 0x10];
};

class BSShadowLight : public BSLight {
public:
    void SetGodrayEmitter(bool abEmitter);
    void SetGodrayNearClipDistance(float afDistance);
};

void FUN_1428c9ad0(BSShadowLight* apLight, float afValue);
void FUN_1428c9af0(BSShadowLight* apLight, unsigned int auiValue);

class BSShadowDirectionalLight : public BSShadowLight {
public:
    BSShadowDirectionalLight(unsigned int auiShadowMapIndex);

    uint8_t pad_0190[0x2e0 - 0x190];
};

class BSFogProperty : public NiRefObject {
public:
    BSFogProperty();
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }

    uint8_t pad_0010[0x30 - 0x10];
    NiColor kNearColor;                // 0x30
    NiColor kFarColor;                 // 0x3c
    uint64_t uiFlags;                  // 0x48
    float fNear;                       // 0x50
    float fFar;                        // 0x54
    uint8_t pad_0058[0x70 - 0x58];

    void SetFogDistances(float afNear, float afFar) { fNear = afNear; fFar = afFar; }
    NiColor kHighColor;                // 0x70
    uint8_t pad_007c[0x88 - 0x7c];
};

class SpinLock : public BSSpinLock {
public:
    SpinLock() { owningThread = 0; lockCount = 0; }
};

class NonReentrantSpinLock : public BSNonReentrantSpinLock {
public:
    NonReentrantSpinLock() { uiLock = 0; }
};

class NiTexture : public NiRefObject {};
class BSPortalGraph;
namespace BSDeferredDecal { class BSDFDecal : public NiRefObject {}; }

class ShadowSceneNode : public NiNode {
public:
    ShadowSceneNode(unsigned int auiLightQueueAddSize, unsigned int auiLightQueueRemoveSize);
    virtual ~ShadowSceneNode();

    bool bFrustumAddedToVis;                                     // 0x140
    float fStoredFarClip;                                        // 0x144
    unsigned int uiVisibleNonShadowLights;                       // 0x148
    unsigned int uiVisibleShadowLights;                          // 0x14c
    unsigned int uiVisibleAmbientLights;                         // 0x150
    BSTArray<NiPointer<BSLight> > lLightList;                    // 0x158
    BSTArray<NiPointer<BSLight> > lShadowLightList;              // 0x170
    BSTArray<NiPointer<BSLight> > lAmbientLightList;             // 0x188
    BSTArray<NiPointer<BSLight> > lLightQueueAdd;                // 0x1a0
    BSTArray<NiPointer<BSLight> > lLightQueueRemove;             // 0x1b8
    SpinLock SSNLightQueueCrit;                                  // 0x1d0
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;  // 0x1d8
    NonReentrantSpinLock DecalListLock;                          // 0x1f0
    BSLight* pSunLight;                                          // 0x1f8
    BSLight* pCloudSunLight;                                     // 0x200
    BSShadowDirectionalLight* pSunShadowLight;                   // 0x208
    BSLight* pLocalSunLight;                                     // 0x210
    NiPoint3 AverageLightPos;                                    // 0x218
    unsigned char cSceneGraphIndex;                              // 0x224
    bool bDisableLightUpdate;                                    // 0x225
    bool bWireframe;                                             // 0x226
    bool bOpaqueWireframe;                                       // 0x227
    bool bAlwaysUpdateLights;                                    // 0x228
    NiPointer<BSFogProperty> spFog;                              // 0x230
    BSPortalGraph* pBSPortalGraph;                               // 0x238
    BSTArray<BSShadowLight*> lShadowLightAccum;                  // 0x240
    unsigned int ui1stPersonShadowMask;                          // 0x258
    float kPrevViewProjTransform[32];                            // 0x25c
    NiPoint3 kPrevViewTranslate[2];                              // 0x2dc
    unsigned int uiPrevTransformIndex;                           // 0x2f4
    float fWorldWetnessLevel;                                    // 0x2f8
    float fWorldRainLevel;                                       // 0x2fc
    NiPoint3 kLightingOffset;                                    // 0x300
    NiPoint3 kEyePosition;                                       // 0x30c
    bool bAllowLightRemoveQueues;                                // 0x318
    NiPointer<NiTexture> spWetnessEnvMap;                        // 0x320
    float fWindMagnitude;                                        // 0x328
};

// src: PC_PDB_2019 0x14280e5b0
ShadowSceneNode::ShadowSceneNode(unsigned int auiLightQueueAddSize, unsigned int auiLightQueueRemoveSize)
    : NiNode(0), lLightQueueAdd(auiLightQueueAddSize), lLightQueueRemove(auiLightQueueRemoveSize)
{
    AutoMemContext kContext(0x1b);
    BSFixedString kName;
    FUN_141b97820(this, *FUN_141b41d40(&kName, "shadow scene node"));
    FUN_141b41e60(&kName);

    lLightList.Clear();
    bDisableLightUpdate = false;
    kEyePosition = DAT_145c08da0;
    pBSPortalGraph = 0;
    uiPrevTransformIndex = 0;

    NiDirectionalLight* pDirLight = new NiDirectionalLight;
    pDirLight->SetDiffuseColor(DAT_145c0a048);
    pDirLight->SetSpecularColor(DAT_145c0a048);

    pSunLight = new BSLight;
    pSunLight->SetLight(pDirLight);
    pCloudSunLight = 0;
    pLocalSunLight = 0;

    unsigned int uiShadowMapIndex = DAT_1438c99a8;
    pSunShadowLight = new BSShadowDirectionalLight(uiShadowMapIndex);
    pSunShadowLight->SetLight(pDirLight);
    pSunShadowLight->SetGodrayEmitter(true);
    pSunShadowLight->SetGodrayNearClipDistance(1.0f);
    FUN_1428c9ad0(pSunShadowLight, 0.0f);
    FUN_1428c9af0(pSunShadowLight, 0x40);

    lShadowLightAccum.SetSize(10);
    for (uint32_t i = 0; i < 10; ++i)
        lShadowLightAccum[i] = 0;

    uiFlags |= 0x800;
    fLocalScale = 1.0f;
    uiFlags |= 0x2000;
    bWireframe = false;
    bOpaqueWireframe = false;
    bAlwaysUpdateLights = false;
    kLightingOffset = DAT_145c08da0;
    bAllowLightRemoveQueues = true;
    ui1stPersonShadowMask = 0;
    fWindMagnitude = 3.0f;

    spFog = new BSFogProperty;
    spFog->uiFlags = 0;
    spFog->SetFogDistances(500000.0f, 500000.0f);
    NiColor kGrey = { 0.5f, 0.5f, 0.5f };
    spFog->kNearColor = kGrey;
    spFog->kFarColor = kGrey;
    spFog->kHighColor = kGrey;

    fWorldWetnessLevel = 0.0f;
    fWorldRainLevel = 0.0f;
    uiVisibleNonShadowLights = 0;
    uiVisibleShadowLights = 0;
}
}   // namespace f4m_14280e5b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
