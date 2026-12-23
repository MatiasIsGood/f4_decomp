// src/f4staging/f4blk_142880000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14288b290
namespace f4m_14288b290 {
// BSTArrayBase's out-of-line members (bound in the shared symbol map).
void FUN_141b10d00(BSTArrayBase* pBase);  // constructor
void FUN_141b10fc0(BSTArrayBase* pBase);  // destructor
bool FUN_141b10d50(BSTArrayBase* pBase, const BSTArrayBase::IAllocatorFunctor& kFunctor, uint32_t uiCapacity,
                   uint32_t uiItemSize);  // InitialReserve

// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}

    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) { pItem[0] = apItem; }

    T& operator*() const { return *pItem[0]; }
    T* operator->() const { return pItem[0]; }
    operator T*() const { return pItem[0]; }
    BSTArrayIterator& operator++()
    {
        ++pItem[0];
        return *this;
    }
    bool operator!=(const BSTArrayIterator& kOther) const { return pItem[0] != kOther.pItem[0]; }

    T* pItem[1];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t auiSize, uint32_t auiCapacity)
    {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        size = 0;
        if (FUN_141b10d50(this, kFunctor, auiCapacity > auiSize ? auiCapacity : auiSize, sizeof(T)) && auiSize) {
            ConstructDefaultItems(0, auiSize);
            size = auiSize;
        }
    }

    ~BSTArray()
    {
        if (Allocator::data) {
            T* pItem = static_cast<T*>(Allocator::data);
            const uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i) {
                pItem->~T();
                ++pItem;
            }

            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size ? static_cast<T*>(Allocator::data) + size : 0); }

private:
    void ConstructDefaultItems(uint32_t auiStart, uint32_t auiCount);
};

class NiNode;
class NiCamera;
class BSShaderAccumulator;
class NiFrustumPlanes;

class NiBound {
public:
    float fData[4];
};

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kOther)
    {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }

    float x, y, z;
};

class NiColorA {
public:
    NiColorA& operator=(const NiColorA& kOther)
    {
        r = kOther.r;
        g = kOther.g;
        b = kOther.b;
        a = kOther.a;
        return *this;
    }

    float r, g, b, a;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_lRefCount))
            DeleteThis();
    }

    volatile long m_lRefCount;  // 08
};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();  // 20

    char pad10[0xa0 - 0x10];
    NiPoint3 m_kWorldTranslate;  // A0
    char padac[0xb0 - 0xac];
    NiBound m_kWorldBound;       // B0
    char padc0[0x108 - 0xc0];
    unsigned __int64 m_uFlags;   // 108
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                // 08
    unsigned short m_usMaxSize;  // 10
    unsigned short m_usSize;     // 12
    unsigned short m_usESize;    // 14
    unsigned short m_usGrowBy;   // 16
};

class NiNode : public NiAVObject {
public:
    char pad110[0x120 - 0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

class NiCamera : public NiAVObject {
public:
    char pad110[0x1a0 - 0x110];
};

class BSShaderAccumulator : public NiRefObject {
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void StartAccumulating(NiCamera* pCamera);  // 140

    char pad10[0xb4 - 0x10];
    NiColorA kSilhouetteColor;     // B4
    char padc4[0x558 - 0xc4];
    void* pShadowSceneNode;        // 558
    unsigned int uiRenderMode;     // 560
    char pad564[0x570 - 0x564];
    NiPoint3 kEyePosition;         // 570
};

class BSCullingGroup;

namespace CullingJob {
    struct SubGroup;

    void BeginBatch();
    void AddGroupToBatch(BSCullingGroup* pGroup, bool bArg1, bool bArg2, BSShaderAccumulator* pAccumulator,
                         const NiCamera* pCamera, const NiFrustumPlanes* pPlanes);
}

bool FUN_141ccb850();  // batched culling enabled
void FUN_141ccb880();  // wait for the batch
void FUN_141ccb8a0();  // wait for the batch's passes

class BSCuller;

template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    ~BSTObjectArena();
};

class BSCullingGroup {
public:
    struct CullerArenaAlloc;

    ~BSCullingGroup() { Cleanup(true, true); }

    void Reset();
    void StartAdding(const NiCamera* pCamera);
    void Add(NiAVObject* pObject, const NiBound& kBound, unsigned int uiFlags);
    void Process(bool bArg);
    void AccumulatePasses(BSShaderAccumulator* pAccumulator) const;
    void Cleanup(bool bArg1, bool bArg2);

    char pad000[0x60];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kSubGroups;  // 60
    char pad061[0x98 - 0x61];
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers0;  // 98
    char pad099[0xd8 - 0x99];
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers1;  // D8
    char pad0d9[0x118 - 0xd9];
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers2;  // 118
    char pad119[0x170 - 0x119];
};

namespace BSGraphics {
    enum SetRenderTargetMode {
        SRTM_CLEAR = 0
    };

    class RenderTargetManager {
    public:
        void SetCurrentCubeMapRenderTarget(int iTarget, SetRenderTargetMode eMode, int iView);
        void SetCurrentDepthStencilTarget(int iTarget, SetRenderTargetMode eMode, int iSlice, bool bReadOnly);
        void SetCurrentViewportForceToRenderTargetDimensions();
    };

    // The renderer's cached pipeline state (layout as used here).
    struct RendererShadowState {
        unsigned int uiStateUpdateFlags;  // 00
        char pad04[0xa8 - 0x04];
        unsigned int uiRasterStateCullMode;  // A8
        char padac[0xbc - 0xac];
        unsigned int uiAlphaBlendMode;       // BC
    };

    struct RenderContext {
        char pad0000[0x1b70];
        RendererShadowState kShadowState;
    };
}

extern __declspec(thread) BSGraphics::RenderContext* DAT_146a8cb20;  // this thread's render context
extern BSGraphics::RenderContext* DAT_1461ddc68;                     // the default render context
extern BSGraphics::RenderTargetManager DAT_14384fd30;                // the render target manager
extern void* DAT_146721b70;                                          // the scene's shadow scene node

namespace BSGraphics {
    inline RendererShadowState& GetShadowState()
    {
        RenderContext* context = DAT_146a8cb20;
        if (context) {
            return context->kShadowState;
        }
        return DAT_1461ddc68->kShadowState;
    }

    inline void SetRasterStateCullMode(unsigned int uiMode)
    {
        RendererShadowState& kState = GetShadowState();
        if (kState.uiRasterStateCullMode != uiMode) {
            kState.uiStateUpdateFlags |= 4;
            kState.uiRasterStateCullMode = uiMode;
        }
    }

    inline void SetAlphaBlendMode(unsigned int uiMode)
    {
        RendererShadowState& kState = GetShadowState();
        if (kState.uiAlphaBlendMode != uiMode) {
            kState.uiStateUpdateFlags |= 8;
            kState.uiAlphaBlendMode = uiMode;
        }
    }
}

class BSShaderUtil {
public:
    static void RenderScene(NiCamera* pCamera, BSShaderAccumulator* pAccumulator, bool bArg);
};

class BSCubeMapCamera : public NiCamera {
public:
    enum etFace { FACE_COUNT = 6 };
    enum etFaceEnableFlags { FACE_ALL = 0x3f };

    void SetupTransformation(etFace eFace);

protected:
    void ClickCubeMap(etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene, bool abLODOnly);

public:
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> spCubeMapSceneA;  // 1A0
    NiPointer<BSShaderAccumulator> spAccumulator;    // 1B8
    NiPointer<BSShaderAccumulator> spAccumulatorBackground;  // 1C0
    NiPointer<NiCamera> spCameraBackground;          // 1C8
    NiColorA kSilhouetteColor;                       // 1D0
};

// src: PC_PDB_2019 0x14288b290
void BSCubeMapCamera::ClickCubeMap(etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene,
                                   bool abLODOnly)
{
    BSTArray<BSCullingGroup, BSScrapArrayAllocator> cgA(spCubeMapSceneA.size, spCubeMapSceneA.size);
    bool bBatched = FUN_141ccb850();

    unsigned int uiMask = 1;
    for (unsigned int uiFace = 0; uiFace < FACE_COUNT; ++uiFace, uiMask += uiMask) {
        if (!(aeFaceEnableFlags & uiMask))
            continue;

        DAT_14384fd30.SetCurrentCubeMapRenderTarget(0, BSGraphics::SRTM_CLEAR, uiFace);
        DAT_14384fd30.SetCurrentDepthStencilTarget(7, BSGraphics::SRTM_CLEAR, 0, false);
        BSGraphics::SetRasterStateCullMode(3);
        DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
        SetupTransformation(static_cast<etFace>(uiFace));
        if (!spCubeMapSceneA.size)
            continue;

        spAccumulator->StartAccumulating(this);
        spAccumulator->pShadowSceneNode = DAT_146721b70;
        if (abSilhouette) {
            spAccumulator->uiRenderMode = 0x17;
            spAccumulator->kSilhouetteColor = kSilhouetteColor;
        } else if (abLODOnly) {
            spAccumulator->uiRenderMode = 0x15;
        } else {
            spAccumulator->uiRenderMode = 0;
        }
        spAccumulator->kEyePosition = m_kWorldTranslate;

        if (bBatched)
            CullingJob::BeginBatch();

        BSTArray<BSCullingGroup, BSScrapArrayAllocator>::iterator cgIter = cgA.begin();
        for (NiPointer<NiAVObject>& spObj : spCubeMapSceneA) {
            NiPointer<NiAVObject>* pIter = &spObj;
            cgIter->Reset();
            cgIter->StartAdding(this);
            NiNode* pNode = (*pIter)->IsNode();
            if (pNode) {
                for (unsigned int i = 0; i < pNode->m_kChildren.m_usSize; ++i) {
                    NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
                    if (pChild && !(pChild->m_uFlags & 1))
                        cgIter->Add(pChild, pChild->m_kWorldBound, 0);
                }
            } else {
                cgIter->Add(*pIter, (*pIter)->m_kWorldBound, 0);
            }

            if (bBatched) {
                CullingJob::AddGroupToBatch(cgIter, false, false, spAccumulator, 0, 0);
            } else {
                cgIter->Process(false);
                cgIter->AccumulatePasses(spAccumulator);
            }
            ++cgIter;
        }

        if (bBatched) {
            FUN_141ccb880();
            FUN_141ccb8a0();
        }
        BSGraphics::SetAlphaBlendMode(2);
        BSShaderUtil::RenderScene(this, spAccumulator, false);
        BSGraphics::SetAlphaBlendMode(1);
    }

    if (abClearScene && spCubeMapSceneA.data) {
        NiPointer<NiAVObject>* pItem = static_cast<NiPointer<NiAVObject>*>(spCubeMapSceneA.data);
        const uint32_t uiSize = spCubeMapSceneA.size;
        if (uiSize) {
            uint64_t uiCount = uiSize;
            do {
                pItem->~NiPointer<NiAVObject>();
                ++pItem;
            } while (--uiCount);
        }
        spCubeMapSceneA.size = 0;
    }
}
}   // namespace f4m_14288b290
