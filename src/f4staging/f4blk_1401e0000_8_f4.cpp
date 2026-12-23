// src/f4staging/f4blk_1401e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1401e8040
namespace f4m_1401e8040 {
extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

// Scope guard name inferred from its use.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

protected:
    volatile long m_uiRefCount; // 08
};

enum BATCHRENDERER_CREATION_MODE
{
    BATCHRENDERER_CREATION_MODE_UNKNOWN
};

class BSShaderAccumulator : public NiRefObject
{
public:
    explicit BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    // Layout not known: neutral scalars up to the real size (0x590, from the allocation).
    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68;
    uint64_t uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8;
    uint32_t uiUnknownC0;   // meaning unknown
    bool bUnknownC4;        // meaning unknown
    uint8_t ucUnknownC5;    // meaning unknown
    uint16_t usUnknownC6;   // meaning unknown
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0;
    uint64_t uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100;
    uint64_t uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140;
    uint64_t uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    uint64_t uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200;
    uint64_t uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260;
    uint64_t uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0;
    uint64_t uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0;
    uint64_t uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320;
    uint64_t uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340;
    uint64_t uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint64_t uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380;
    uint64_t uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0;
    uint64_t uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;
    uint64_t uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0;
    uint64_t uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    uint64_t uiUnknown408, uiUnknown410;
    bool bUnknown418;       // meaning unknown
    uint8_t ucUnknown419;   // meaning unknown
    uint16_t usUnknown41A;  // meaning unknown
    uint32_t uiUnknown41C;  // meaning unknown
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438;
    uint64_t uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458;
    uint64_t uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478;
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498;
    uint64_t uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8;
    uint64_t uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8;
    uint64_t uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518;
    uint64_t uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558;
    uint64_t uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578;
    uint64_t uiUnknown580, uiUnknown588;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<BSShaderAccumulator> DAT_1458df5b8; // spAccumulator

class VatsEffectControl
{
public:
    static void InitSDM();
};

// src: PC_PDB_2019 0x1401e8040
void VatsEffectControl::InitSDM()
{
    MemoryContextScope kContext(0x57);
    BSShaderAccumulator* pNew = new BSShaderAccumulator(static_cast<BATCHRENDERER_CREATION_MODE>(0x63));
    DAT_1458df5b8 = pNew;
    DAT_1458df5b8->bUnknownC4 = false;
    DAT_1458df5b8->bUnknown418 = false;
}
}   // namespace f4m_1401e8040

// @f4 0x1401e84e0
namespace f4m_1401e84e0 {
class VatsEffectTarget {
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& a_other) : ptr(a_other.ptr)
    {
        if (a_other.ptr) {
            _InterlockedIncrement(&a_other.ptr->refCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    T* ptr;
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;

class VatsEffectControl {
public:
    static void AddOcclusionQuery(const VatsEffectTargetPtr& aspTarget);
};

extern BSSpinLock DAT_1458df5c0;
extern BSTArrayHeapAllocator DAT_1458df4e0;
extern BSTArrayBase DAT_1458df4f0;

// src: PC_PDB_2019 0x1401e84e0
// Appends the target (with a new reference) to the global occlusion-query list under its lock, when it is set.
void VatsEffectControl::AddOcclusionQuery(const VatsEffectTargetPtr& aspTarget)
{
    BSAutoLock<BSSpinLock> guard(DAT_1458df5c0);
    if (aspTarget.ptr) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_1458df4e0);
        const uint32_t index = DAT_1458df4f0.AddUninitialized(functor, DAT_1458df4e0.capacity, 8);
        if (index != 0xffffffff) {
            new (static_cast<VatsEffectTargetPtr*>(DAT_1458df4e0.data) + index) VatsEffectTargetPtr(aspTarget);
        }
    }
}
}   // namespace f4m_1401e84e0

// @f4 0x1401e87f0
namespace f4m_1401e87f0 {
class NiVisibleArray;
class NiAccumulator {
};
class ShadowSceneNode;

class NiAVObject {
};

class NiCamera : public NiAVObject {
};

class BSGeometry : public NiAVObject {
public:
    unsigned int UpdateShaderProperty();
};

class BSShaderAccumulator : public NiAccumulator {
public:
    char pad000[0x558];
    ShadowSceneNode *pActiveShadowSceneNode;
    unsigned eRenderMode;
};

class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray *apVisibleSet);
    virtual ~BSCullingProcess();

    char pad008[0x1a0 - 8];
};

namespace BSGraphics {
class OcclusionQuery;
struct RenderTargetManager;
struct Renderer;
}

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);

template <class T>
class NiPointer {
public:
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
    T *pObject;
};

template <class T, unsigned N>
class BSTSmallArray {
public:
    T *GetData() { return (uiCapacity & 0x80000000) ? reinterpret_cast<T *>(aLocal) : pHeap; }
    T &operator[](unsigned auiIndex) { return GetData()[auiIndex]; }
    unsigned size() const { return uiSize; }

    unsigned uiCapacity;
    union {
        T *pHeap;
        char aLocal[N * sizeof(void *)];
    };
    unsigned uiSize;
};

class VatsEffectTarget {
public:
    ~VatsEffectTarget();

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~VatsEffectTarget();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(this, false);
        }
    }

    volatile long refCount;
    BSTSmallArray<NiPointer<BSGeometry>, 4> Geometry;
    char pad038[0x88 - 0x38];
    BSGraphics::OcclusionQuery *pQueries[2];
    unsigned uiQueryResults[2];
    bool bHighlighted;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }
    T *get() const { return ptr; }
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }

    T *ptr;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator : public BSTArrayIteratorBase {
        iterator(T *apItem) : pItem(apItem) {}
        T &operator*() const { return *pItem; }
        iterator &operator++() {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
        T *pItem;
    };

    T *GetData() { return static_cast<T *>(data); }
    T &operator[](unsigned auiIndex) { return GetData()[auiIndex]; }
    iterator begin() {
        T *item = GetData();
        if (!size)
            item = 0;
        return iterator(item);
    }
    iterator end() {
        T *item = 0;
        if (size)
            item = GetData() + size;
        return iterator(item);
    }

    void Clear() {
        T *items = GetData();
        if (items) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                items[i].~T();
            size = 0;
        }
    }
};

typedef BSTArray<BSTSmartPointer<VatsEffectTarget> > TargetArray;

struct RenderState {
    void SetDepthMode(unsigned aeMode) {
        if (eDepthMode != aeMode) {
            uiDirty |= 4;
            eDepthMode = aeMode;
        }
    }
    void SetStencilMode(unsigned aeMode, unsigned auiRef) {
        if (eStencilMode != aeMode || uiStencilRef != auiRef) {
            uiDirty |= 4;
            eStencilMode = aeMode;
            uiStencilRef = auiRef;
        }
    }
    void SetCullMode(unsigned aeMode) {
        if (eCullMode != aeMode) {
            uiDirty |= 8;
            eCullMode = aeMode;
        }
    }

    unsigned uiDirty;
    char pad004[0xa8 - 4];
    unsigned eDepthMode;
    unsigned eStencilMode;
    unsigned pad0b0;
    unsigned uiStencilRef;
    char pad0b8[0xc0 - 0xb8];
    unsigned eCullMode;
};

struct RenderContext {
    char pad0000[0x1b70];
    RenderState state;
};

struct FinishedQueryPredicate {
};

extern void FUN_141d32ae0(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void FUN_141d32b50(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void FUN_141d318b0(BSGraphics::RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void FUN_141d31ac0(BSGraphics::RenderTargetManager *self);
extern void FUN_141d31940(BSGraphics::RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern unsigned int FUN_141d11cd0(BSGraphics::Renderer *self, BSGraphics::OcclusionQuery *apQuery, bool abWait, bool abFlush);
extern void FUN_141d11c50(BSGraphics::Renderer *self, BSGraphics::OcclusionQuery *apQuery);
extern void FUN_141d11c70(BSGraphics::Renderer *self, BSGraphics::OcclusionQuery *apQuery);
extern void FUN_141d11ca0(BSGraphics::Renderer *self, BSGraphics::OcclusionQuery *apQuery);
extern void FUN_141d0b770(BSGraphics::Renderer *self, float r, float g, float b, float a);
extern void FUN_141ccdf70(BSCullingProcess *self, NiAccumulator *apAccumulator);
extern bool FUN_1427bc790(NiAVObject *apObject, int aeFlag, bool abEnable, bool abLightingShaderOnly, int aDontSetFlag);
extern unsigned int FUN_1401e9a50(VatsEffectTarget &arTarget, NiAVObject &arCurrentObject);
extern unsigned int FUN_1401e9c00(VatsEffectTarget &arTarget);
extern void FUN_1401e9ed0(NiCamera *apCamera, VatsEffectTarget &arTarget, BSCullingProcess &arCuller);
extern void FUN_14281b340(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, bool abAddTemporalAAJitter);
extern bool FUN_1401eb000(const TargetArray *self, TargetArray &arDestArray);
extern void FUN_1401eb110(TargetArray *self, const FinishedQueryPredicate &aFunctor, bool abRemoveFast);
extern void FUN_1427d63c0(unsigned int auiRenderMode);
extern void FUN_1401e9080(NiCamera *apCamera);

extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::Renderer DAT_1461e0900;
extern BSSpinLock DAT_1458df5c0;
extern NiPointer<NiCamera> DAT_1458df5b0;
extern NiPointer<BSShaderAccumulator> DAT_1458df5b8;
extern TargetArray DAT_1458df4e0;
extern TargetArray DAT_1458df4f8;
extern ShadowSceneNode *DAT_146721b70;
extern __declspec(thread) RenderContext *DAT_146a8cb20;
extern RenderContext *DAT_1461ddc68;

static __forceinline RenderState &CurrentRenderState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

static __forceinline void SetVatsFlags(VatsEffectTarget &arTarget) {
    for (unsigned i = 0; i < arTarget.Geometry.size(); ++i) {
        NiPointer<BSGeometry> &spGeometry = arTarget.Geometry[i];
        if (spGeometry) {
            FUN_1427bc790(spGeometry, 0x34, true, false, 0x40);
            FUN_1427bc790(spGeometry, 0x3b, !arTarget.bHighlighted, false, 0x40);
            spGeometry->UpdateShaderProperty();
            FUN_1401e9a50(arTarget, *spGeometry);
        }
    }
}

static __forceinline void ClearVatsFlags(VatsEffectTarget &arTarget) {
    for (unsigned i = 0; i < arTarget.Geometry.size(); ++i) {
        NiPointer<BSGeometry> &spGeometry = arTarget.Geometry[i];
        if (spGeometry) {
            FUN_1427bc790(spGeometry, 0x34, false, false, 0x40);
            FUN_1427bc790(spGeometry, 0x3b, false, false, 0x40);
            spGeometry->UpdateShaderProperty();
            FUN_1401e9c00(arTarget);
        }
    }
}

static __forceinline void RenderQuery(NiCamera *apCamera, VatsEffectTarget &arTarget, BSCullingProcess &arCuller, BSGraphics::OcclusionQuery *apQuery) {
    SetVatsFlags(arTarget);
    FUN_1401e9ed0(apCamera, arTarget, arCuller);
    FUN_14281b340(apCamera, DAT_1458df5b8, true);
    CurrentRenderState().SetDepthMode(1);
    FUN_1401e9ed0(apCamera, arTarget, arCuller);
    FUN_141d11c70(&DAT_1461e0900, apQuery);
    FUN_14281b340(apCamera, DAT_1458df5b8, true);
    FUN_141d11ca0(&DAT_1461e0900, apQuery);
    ClearVatsFlags(arTarget);
}

class VatsEffectControl {
public:
    static void RenderQueriesAndMask(NiCamera *apCamera);
};

// src: PC_PDB_2019 0x1401e87f0
void VatsEffectControl::RenderQueriesAndMask(NiCamera *apCamera) {
    FUN_141d32ae0(&DAT_14384fd30, 4);
    BSAutoLock<BSSpinLock> lock(DAT_1458df5c0);
    NiCamera *pCamera = DAT_1458df5b0 ? DAT_1458df5b0 : apCamera;
    CurrentRenderState().SetStencilMode(0, 0xff);

    for (BSTSmartPointer<VatsEffectTarget> &spTarget : DAT_1458df4f8) {
        VatsEffectTarget *target = spTarget;
        for (unsigned i = 0; i < 2; ++i) {
            if (target->pQueries[i])
                target->uiQueryResults[i] = FUN_141d11cd0(&DAT_1461e0900, target->pQueries[i], false, false);
            if (target->uiQueryResults[i] < 0xffffffff) {
                FUN_141d11c50(&DAT_1461e0900, target->pQueries[i]);
                target->pQueries[i] = 0;
            }
        }
    }
    FinishedQueryPredicate finished;
    FUN_1401eb110(&DAT_1458df4f8, finished, true);

    if (DAT_1458df4e0.size > 0) {
        FUN_141d0b770(&DAT_1461e0900, 0.0f, 0.0f, 0.0f, 1.0f);
        FUN_141d318b0(&DAT_14384fd30, 0, 0xf, 3);
        FUN_141d31ac0(&DAT_14384fd30);
        DAT_1458df5b8->eRenderMode = 0x24;
        DAT_1458df5b8->pActiveShadowSceneNode = DAT_146721b70;

        bool bDepthSet = false;
        for (unsigned i = 0; i < DAT_1458df4e0.size; ++i) {
            VatsEffectTarget *target = DAT_1458df4e0[i];
            BSGraphics::OcclusionQuery *query = target->pQueries[1];
            if (query) {
                if (!bDepthSet) {
                    FUN_141d31940(&DAT_14384fd30, 1, 3, 0, false);
                    bDepthSet = true;
                }
                BSCullingProcess culler(0);
                FUN_141ccdf70(&culler, DAT_1458df5b8);
                CurrentRenderState().SetCullMode(1);
                CurrentRenderState().SetDepthMode(3);
                RenderQuery(pCamera, *target, culler, query);
                CurrentRenderState().SetCullMode(0);
                FUN_141ccdf70(&culler, 0);
            }
        }

        for (unsigned i = 0; i < DAT_1458df4e0.size; ++i) {
            VatsEffectTarget *target = DAT_1458df4e0[i];
            BSGraphics::OcclusionQuery *query = target->pQueries[0];
            if (query) {
                FUN_141d31940(&DAT_14384fd30, 4, 0, 0, false);
                BSCullingProcess culler(0);
                FUN_141ccdf70(&culler, DAT_1458df5b8);
                CurrentRenderState().SetDepthMode(3);
                RenderQuery(pCamera, *target, culler, query);
                CurrentRenderState().SetDepthMode(3);
                FUN_141ccdf70(&culler, 0);
            }
        }

        FUN_1401eb000(&DAT_1458df4e0, DAT_1458df4f8);
        DAT_1458df4e0.Clear();
        FUN_1427d63c0(0);
    }

    FUN_1401e9080(apCamera);
    FUN_141d32b50(&DAT_14384fd30, 4);
}
}   // namespace f4m_1401e87f0
