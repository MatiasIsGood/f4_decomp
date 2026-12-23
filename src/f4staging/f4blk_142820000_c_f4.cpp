// src/f4staging/f4blk_142820000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x14282cc00
namespace f4m_14282cc00 {
// src: PC_PDB_2019 0x14282cc00

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject) apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiColorA {
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float w;
};

extern NiPoint3 DAT_145c08da0;

class BSLight : public NiRefObject {
};

class ShadowSceneNode;

class NiAlphaAccumulator {
public:
    NiAlphaAccumulator();
    virtual ~NiAlphaAccumulator();

    unsigned char pad08[0x58 - 8];
};

enum BATCHRENDERER_CREATION_MODE {};

class BSBatchRenderer {
public:
    BSBatchRenderer(unsigned int auiMode);

    void* pFirst;
    unsigned char pad[0x548 - 0xd0];
};

namespace BSShaderManager {
    enum etRenderMode {};
}

struct SunOcclusionTest {
    SunOcclusionTest() { Reset(); }
    void Reset() { pQuery = 0; bActive = false; pGeometry = 0; uiPixels = 0; }

    void* pQuery;        // 0x0
    void* pGeometry;     // 0x8
    unsigned int uiPixels;   // 0x10
    bool bActive;        // 0x14
};

class BSShaderAccumulator : public NiAlphaAccumulator {
public:
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeBatchRendererCreationType);
    virtual ~BSShaderAccumulator();

    unsigned int uiSunPixelCount;                 // 0x58
    bool bWaitingForSunQueury;                    // 0x5c
    float fPercentSunOccludedStored;              // 0x60
    SunOcclusionTest pSunTests[3];                // 0x68
    bool b1stPerson;                              // 0xb0
    bool bZPrePass;                               // 0xb1
    NiColorA kSilhouetteColor;                    // 0xb4
    bool bRenderDecals;                           // 0xc4
    BSBatchRenderer BatchRenderer;                // 0xc8
    unsigned int uicurrentPass;                   // 0x548
    unsigned int icurrentBucket;                  // 0x54c
    bool bcurrentActiveA;                         // 0x550
    ShadowSceneNode* pActiveShadowSceneNode;      // 0x558
    BSShaderManager::etRenderMode eRenderMode;    // 0x560
    NiPointer<BSLight> spShadowLight;             // 0x568
    NiPoint3A kEyePosition;                       // 0x570
    unsigned int uiDepthPassIndex;                // 0x580
};

BSShaderAccumulator::BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeBatchRendererCreationType)
    : BatchRenderer(aeBatchRendererCreationType), uicurrentPass(0), icurrentBucket(0), bcurrentActiveA(false),
      pActiveShadowSceneNode(0), uiDepthPassIndex(0)
{
    MemoryContextScope kContext(0x1e);
    b1stPerson = false;
    bZPrePass = false;
    bWaitingForSunQueury = false;
    uiSunPixelCount = 0;
    fPercentSunOccludedStored = 1.0f;
    pSunTests[0].Reset();
    pSunTests[1].Reset();
    pSunTests[2].Reset();
    eRenderMode = (BSShaderManager::etRenderMode)0;
    spShadowLight = 0;
    bRenderDecals = true;
    kSilhouetteColor.r = 0.3f;
    kSilhouetteColor.g = 0.3f;
    kSilhouetteColor.b = 0.3f;
    kSilhouetteColor.a = 1.0f;
    kEyePosition = DAT_145c08da0;
}
}   // namespace f4m_14282cc00
