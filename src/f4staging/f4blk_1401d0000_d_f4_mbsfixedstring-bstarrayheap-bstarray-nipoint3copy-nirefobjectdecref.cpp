// src/f4staging/f4blk_1401d0000_d_f4_mbsfixedstring-bstarrayheap-bstarray-nipoint3copy-nirefobjectdecref.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1401dd040
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace f4m_1401dd040 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class NiVisibleArray;
class NiAccumulator : public NiRefObject {};
class TESWorldSpace;
class BSPortalGraphEntry;
class LocalMapRenderer;

class NiAVObject : public NiRefObject {
public:
    const NiPoint3& GetWorldTranslate() const { return kWorldTranslate; }
    bool GetFlag(unsigned __int64 mask) const { return (uiFlags & mask) != 0; }
    bool GetAppCulled() const { return GetFlag(1); }
    // The cull setter occupies virtual slot 45.
    void SetAppCulled(bool abCull) {
        (*reinterpret_cast<void (***)(NiAVObject*, bool)>(this))[45](this, abCull);
    }
    char objectState[0xa0 - 0x10];
    NiPoint3 kWorldTranslate;
    char worldTail[0x108 - 0xac];
    unsigned __int64 uiFlags;
    char boundState[0x120 - 0x110];
};
template <class T> class NiPointer {
public:
    NiPointer(T* p) : m_pObject(p) {
        if (p)
            p->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* get() const { return m_pObject; }
    T& operator*() const { return *get(); }
    T* operator->() const { return get(); }
    operator T*() const { return get(); }
    T* m_pObject;
};
class NiCamera : public NiAVObject {};
class NiNode : public NiAVObject {
public:
    NiAVObject* GetChild(unsigned int idx) const { return pChildren[idx]; }
    unsigned int GetChildCount() const { return usChildCount; }
    void* childrenVtbl;
    NiAVObject** pChildren;
    unsigned short usChildCapacity;
    unsigned short usChildCount;
    NiAVObject* GetAt(unsigned short i) const {
        if (GetChildCount() <= i)
            return 0;
        return GetChild(i);
    }
};
class BSCullingProcess;
class ShadowSceneNode : public NiNode {
public:
    char sceneState[0x225 - 0x138];
    bool bDisableLightUpdate;
    bool GetDisableLightUpdate() const { return bDisableLightUpdate; }
    void SetDisableLightUpdate(bool disable) { bDisableLightUpdate = disable; }
    void ProcessQueuedLights(BSCullingProcess*);
};

// Saves an object's app-cull flag, sets it, and puts it back when the scope ends.
class ScopedAppCull {
public:
    ScopedAppCull(NiAVObject* apObject, bool abCull) : spObject(apObject) {
        bWasCulled = spObject->GetAppCulled();
        spObject->SetAppCulled(abCull);
    }
    ~ScopedAppCull() { spObject->SetAppCulled(bWasCulled); }
    bool bWasCulled; // the listing keeps the flag at the start of each scope object
    NiPointer<NiAVObject> spObject;
};

class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray*);
    virtual ~BSCullingProcess();
    void SetAccumulator(NiAccumulator*);
    char visibleState[0x18 - 8];
    const NiCamera* pCamera;
    char frustumState[0x11c - 0x20];
    bool bCustomCullPlanes;
    char roomState[0x158 - 0x11d];
    void SetCullMode(int mode) { kCullMode = mode; }
    void SetCustomCullPlanes(bool usePlanes) { bCustomCullPlanes = usePlanes; }
    void SetCamera(const NiCamera* camera) { pCamera = camera; }
    int kCullMode;
    char cullTail[0x1a0 - 0x15c];
};
class BSShaderAccumulator : public NiAccumulator {
public:
    char accumState[0x560 - 0x10];
    int eRenderMode;
    char pad564[0x570 - 0x564];
    NiPoint3 EyePosition;
    void SetEyePosition(const NiPoint3& pos) { EyePosition = pos; }
    void SetEyePosition(const NiCamera& camera) { SetEyePosition(camera.GetWorldTranslate()); }
    void SetRenderMode(int mode) { eRenderMode = mode; }
    void ClearActivePasses(bool);
};
// The second argument is a mode number passed by value here.
extern void FUN_14282ead0(BSShaderAccumulator*, int, bool);

class TESObjectCELL;
struct BSTObjectArenaScrapAlloc;
template <class T, class Alloc, int N> class BSTObjectArena;
typedef BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32> OverlappedCellArena;
class TESObjectCELL {
public:
    char cellData[0x44];
    unsigned char cCellState;
    unsigned char GetState() const { return cCellState; }
    bool IsAttached() const { return GetState() == 8; }
    static void GetOverlappedCells(const NiPoint3&, const NiPoint3&, OverlappedCellArena&);
};
struct GridCell {
    TESObjectCELL* pCell;
};
class GridCellArray {
public:
    void* vtbl;
    int iCenterX, iCenterY;
    unsigned int uiSize;
    unsigned int GetSize() const { return uiSize; }
    GridCell* Get(unsigned int, unsigned int) const;
};
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
namespace {
struct AccumulateSceneFunctor {
    BSContainer::ForEachResult operator()(TESObjectCELL&) const;
    explicit AccumulateSceneFunctor(LocalMapRenderer* renderer) : pRenderer(renderer) {}
    void SetExterior(bool exterior) { bExterior = exterior; }
    LocalMapRenderer* pRenderer;
    bool bExterior;
};
int NearestCellSort(TESObjectCELL*, TESObjectCELL*);
} // namespace
class TESWorldSpace {
public:
    char worldData[0x88];
    bool HasFlag(unsigned int mask) const { return (cFlags & mask) != 0; }
    unsigned char cFlags;
};
class TES {
public:
    static TES* GetSingleton();
    TESObjectCELL* GetInteriorCell() const { return pInteriorCell; }
    GridCellArray* GetGridCells() const { return pGridCells; }
    char tesHead[0x18];
    GridCellArray* pGridCells;
    char tesMid[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetSkyCell() const;

    template <class Functor> __forceinline void ForEachCell(Functor& arFunctor) {
        if (GetInteriorCell()) {
            arFunctor(*GetInteriorCell());
        } else {
            GridCellArray* pGrid = GetGridCells();
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            for (unsigned int uiX = 0; uiX < pGrid->GetSize() && eResult == BSContainer::kContinue; ++uiX) {
                for (unsigned int uiY = 0; uiY < pGrid->GetSize() && eResult == BSContainer::kContinue; ++uiY) {
                    TESObjectCELL* pCell = pGrid->Get(uiX, uiY)->pCell;
                    if (pCell && pCell->IsAttached())
                        eResult = arFunctor(*pCell);
                }
            }
            if (eResult == BSContainer::kContinue) {
                TESObjectCELL* pSky = GetSkyCell();
                if (pSky && pSky->IsAttached())
                    arFunctor(*pSky);
            }
        }
    }
};
extern TES* DAT_145aa4288;
inline TES* TES::GetSingleton() {
    return DAT_145aa4288;
}

class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    ScrapHeap* pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {};
template <class T, class Alloc, int N> class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page* GetNext() const { return pNext; }
        T* begin() { return items; }
        T* end() { return begin() + N; }
        Page* pNext;
    };
    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    template <class Functor> __forceinline void ForEach(Functor aFunctor) {
        Page* pPage = GetFirstPage();
        T* pPos = GetFirstItem();
        T* pEnd = pPage->end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int uiLeft = QSize(); uiLeft != 0;) {
            --uiLeft;
            if (eResult != BSContainer::kContinue)
                break;
            eResult = aFunctor(**pPos);
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->GetNext();
                if (pPage) {
                    pPos = pPage->begin();
                    pEnd = pPage->end();
                }
            }
        }
    }
    Page* GetFirstPage() const { return pHead; }
    T* GetFirstItem() const { return reinterpret_cast<T*>(pCurrHeadPos); }
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int QSize() const { return Size; }
    unsigned int Size;
};

class CellArray : public BSTArray<TESObjectCELL*, BSTArrayHeapAllocator> {
    typedef TESObjectCELL* T;

public:
    explicit CellArray(unsigned int auiReserve) { Reserve(auiReserve); }
    void Reserve(unsigned int auiReserve) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        InitialReserve(functor, auiReserve, sizeof(T));
    }
    ~CellArray() { Clear(); }
    void Clear() {
        if (QData()) {
            Deallocate();
            size = 0;
        }
    }
    T* QData() { return static_cast<T*>(BSTArrayHeapAllocator::QBuffer()); }
    unsigned int QSize() const { return size; }
    T* GetItem(unsigned int i) { return QData() + i; }
    T& GetAt(unsigned int i) { return *GetItem(i); }
    T& operator[](unsigned int i) { return GetAt(i); }
};
struct AddCellFunctor {
    explicit AddCellFunctor(CellArray& cells) : pArray(&cells) {}
    CellArray* pArray;
};
extern void FUN_1401def90(BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32>*, AddCellFunctor*);
typedef int (*CellSortFunc)(TESObjectCELL*, TESObjectCELL*);
extern void FUN_1401dee40(BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>& arArray,
                          const CellSortFunc& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex);

template <class T> inline void ArraySwap(T& arA, T& arB) {
    T temp = arA;
    arA = arB;
    arB = temp;
}

__forceinline unsigned int ArrayQuickSortPartition(CellArray& arArray, const CellSortFunc& arFunctor,
                                                   unsigned int aiLow, unsigned int aiHigh) {
    TESObjectCELL*& rPivot = arArray[aiLow];
    unsigned int i = aiLow;
    unsigned int j = aiHigh;
    while (i < j) {
        while (i < j && arFunctor(arArray[j], rPivot) > 0)
            --j;
        while (i < j && arFunctor(arArray[i], rPivot) <= 0)
            ++i;
        if (i < j) {
            TESObjectCELL*& leftCell = arArray[i];
            TESObjectCELL*& rightCell = arArray[j];
            ArraySwap(leftCell, rightCell);
        }
    }
    ArraySwap(arArray[aiLow], arArray[j]);
    return j;
}

__forceinline void ArrayQuickSort(CellArray& arArray, const CellSortFunc& arFunctor) {
    if (arArray.QSize() > 1) {
        unsigned int uiHigh = arArray.QSize() - 1;
        if (0 < uiHigh) {
            unsigned int uiPivot = ArrayQuickSortPartition(arArray, arFunctor, 0, uiHigh);
            if (uiPivot > 0)
                FUN_1401dee40(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.QSize() - 1)
                FUN_1401dee40(arArray, arFunctor, uiPivot + 1, uiHigh);
        }
    }
}

class BSDistantObjectInstanceRenderer {
public:
    char state[0x70];
    void SetEnabled(bool enabled) { bEnabled = enabled; }
    bool bEnabled;
};
extern BSDistantObjectInstanceRenderer& FUN_1401e09a0();
struct RenderTargetProperties {
    unsigned int uiWidth, uiHeight;
    char rest[0x18];
};
namespace BSGraphics {
class Texture;
enum SetRenderTargetMode { Mode0, Mode1, Mode2, Mode3 };
enum Usage { DefaultUsage };
class RenderTargetManager {
public:
    static RenderTargetManager& GetSingleton();
    void AcquireDepthStencil(int);
    void AcquireRenderTarget(int);
    void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
    void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
    void SetTextureDepth(unsigned int, int);
    void SetTextureRenderTarget(unsigned int, int, bool);
    void ReleaseDepthStencil(int);
    void ReleaseRenderTarget(int);
    Texture* SaveRenderTargetToTexture(int, bool, bool, Usage);
    RenderTargetProperties aRenderTargets[64];
    const RenderTargetProperties& GetProperties(int index) const { return aRenderTargets[index]; }
};
class Renderer {
public:
    static Renderer& GetSingleton();
    void SetClearColor(float, float, float, float);
    void ResetZPrePass();
    void ResetState();
    void ClearColor();
    void Flush();
};
class State {
public:
    static State& GetSingleton();
    void SetCameraData(const NiCamera*, bool, float, float);
};
} // namespace BSGraphics
extern BSGraphics::RenderTargetManager DAT_14384fd30;
inline BSGraphics::RenderTargetManager& BSGraphics::RenderTargetManager::GetSingleton() {
    return DAT_14384fd30;
}
extern BSGraphics::Renderer DAT_1461e0900;
inline BSGraphics::Renderer& BSGraphics::Renderer::GetSingleton() {
    return DAT_1461e0900;
}
extern BSGraphics::State DAT_146541ef0;
inline BSGraphics::State& BSGraphics::State::GetSingleton() {
    return DAT_146541ef0;
}
extern NiCamera* DAT_146721ae0;
extern ShadowSceneNode* DAT_146721b70;
struct Sky {
    static Sky* GetSingleton();
    char state[0x60];
    NiAVObject* GetRoot() const { return spRoot.get(); }
    NiPointer<NiAVObject> spRoot;
};
extern Sky* DAT_1458d0a98;
inline Sky* Sky::GetSingleton() {
    return DAT_1458d0a98;
}
extern float DAT_1458de3d8, DAT_1458de3dc, DAT_1458de3e0;
extern bool DAT_1438c4e44, DAT_1438c4e45, DAT_1438c8270, DAT_146723030, DAT_146721c19;
extern int DAT_1467219a4;
extern float DAT_146723070, DAT_146723074, DAT_146723078, DAT_14672307c;
extern bool DAT_1436da5e0, DAT_1436da580;
extern unsigned int DAT_1436da5f8;
class Main {
public:
    static Main* GetSingleton();
    BSPortalGraphEntry* GetCameraPortalGraphEntry();
};
extern Main* DAT_145aa4278;
inline Main* Main::GetSingleton() {
    return DAT_145aa4278;
}
struct BSPortalGraph {
    char state[0x58];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AlwaysRenderArray;
};
class BSPortalGraphEntry {
public:
    char state[0x10];
    BSPortalGraph* GetGraph() const { return pPortalGraph; }
    BSPortalGraph* pPortalGraph;
};
class BSShaderUtil {
public:
    static void AccumulateSceneArray(NiCamera*, const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>&,
                                     BSCullingProcess&, bool);
    static void AccumulateScene(NiCamera*, NiAVObject*, BSCullingProcess&, bool);
    static void RenderScene(NiCamera*, BSShaderAccumulator*, bool);
};
extern void FUN_1401de700(NiCamera*, BSShaderAccumulator*, int, int, int); // RenderLocalMapScene
class ImageSpaceShaderParam {
public:
    char state[0x90];
    void SetPixelConstant(int, float, float, float, float);
};
struct ImageSpaceEffect {
    char state[0xa8];
    void SetActive(bool active) { bActive = active; }
    bool bActive;
};
class ImageSpaceManager {
public:
    static ImageSpaceManager* GetSingleton();
    char state[0x18];
    ImageSpaceEffect* GetEffect(unsigned index) const { return pEffects[index]; }
    ImageSpaceEffect** pEffects;
};
extern ImageSpaceManager* DAT_1467220e8;
inline ImageSpaceManager* ImageSpaceManager::GetSingleton() {
    return DAT_1467220e8;
}
// The effect index is passed as an integer and the effect parameter points to shader constants.
extern void FUN_1427da0d0(ImageSpaceManager*, int, int, int, ImageSpaceShaderParam*); // RenderEffect
struct RenderState {
    unsigned int uiDirty;
    char pad04[0x10];
    unsigned int uiTextureDirty;
    char pad18[0x10];
    bool bHasTexture;
    char pad29[0xa8 - 0x29];
    int iAlphaBlendMode;
    char padac[0x3e8 - 0xac];
    void* pTexture;
    void MarkDirty(unsigned int mask) { uiDirty |= mask; }
    void MarkTextureDirty(unsigned int stage) {
        uiTextureDirty |= 1u << stage;
        MarkDirty(1);
    }
    int GetAlphaBlendMode() const { return iAlphaBlendMode; }
    void SetAlphaBlendMode(int aiMode) {
        if (GetAlphaBlendMode() != aiMode) {
            MarkDirty(4);
            iAlphaBlendMode = aiMode;
        }
    }
    void SetTexture(void* apTexture) {
        if (pTexture != apTexture) {
            pTexture = apTexture;
            bHasTexture = apTexture != 0;
            MarkTextureDirty(1);
        }
    }
};
struct RenderContext {
    char pad0000[0x1b70];
    RenderState state;
    RenderState& GetState() { return state; }
};
extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;
inline RenderState& CurrentRenderState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->GetState() : DAT_1461ddc68->GetState();
}
inline void SetAlphaBlendMode(int mode) {
    CurrentRenderState().SetAlphaBlendMode(mode);
}
inline void SetTexture(void* texture) {
    CurrentRenderState().SetTexture(texture);
}
class NiTexture {
public:
    static NiTexture* CreateEmpty(const BSFixedString&, bool, bool);
    char state[0x38];
    void SetRendererTexture(void* texture) { pRendererTexture = texture; }
    void* pRendererTexture;
};
class BSScaleformRenderer {
public:
    void SetCurrentRenderTarget();
};
struct BSScaleformManager {
    static BSScaleformManager* GetSingleton();
    char state[0x18];
    BSScaleformRenderer* GetRenderer() const { return pRenderer; }
    BSScaleformRenderer* pRenderer;
};
extern BSScaleformManager* DAT_1458de410;
inline BSScaleformManager* BSScaleformManager::GetSingleton() {
    return DAT_1458de410;
}

class LocalMapCamera {
public:
    virtual ~LocalMapCamera();
    virtual void Slot1();
    virtual void Slot2();
    NiCamera* GetCamera() const { return spCamera.get(); }
    const NiPoint3& GetMinExtent() const { return MinExtent; }
    const NiPoint3& GetMaxExtent() const { return MaxExtent; }
    virtual void Update(); // +0x18
    char cameraState[0x38 - 8];
    NiPoint3 MaxExtent;
    NiPoint3 MinExtent;
    char pad50[8];
    NiPointer<NiCamera> spCamera;
    char pad60[8];
};
namespace BSGraphics {
inline void SetPassEnabled(bool value) {
    DAT_1438c4e44 = value;
}
inline bool GetPassEnabled() {
    return DAT_1438c4e44;
}
inline void SetSecondaryPassEnabled(bool value) {
    DAT_1438c4e45 = value;
}
inline void SetPassIndex(int value) {
    DAT_1467219a4 = value;
}
inline void SetMapMode(bool value) {
    DAT_1438c8270 = value;
}
inline bool GetMapMode() {
    return DAT_1438c8270;
}
inline void SetParamX(float value) {
    DAT_146723070 = value;
}
inline float GetParamX() {
    return DAT_146723070;
}
inline void SetParamY(float value) {
    DAT_146723074 = value;
}
inline float GetParamY() {
    return DAT_146723074;
}
inline void SetParamZ(float value) {
    DAT_146723078 = value;
}
inline float GetParamZ() {
    return DAT_146723078;
}
inline void SetParamW(float value) {
    DAT_14672307c = value;
}
inline float GetParamW() {
    return DAT_14672307c;
}
inline void SetMapEnabled(bool value) {
    DAT_146723030 = value;
}
inline bool GetMapEnabled() {
    return DAT_146723030;
}
inline void SetUpdateEnabled(bool value) {
    DAT_146721c19 = value;
}
inline void SetCamera(NiCamera* value) {
    DAT_146721ae0 = value;
}
inline NiCamera* GetCamera() {
    return DAT_146721ae0;
}
inline ShadowSceneNode* GetWorld() {
    return DAT_146721b70;
}
} // namespace BSGraphics
class LocalMapRenderer {
public:
    BSCullingProcess Culler;
    LocalMapCamera Camera;
    NiPointer<BSShaderAccumulator> spAccumulator;
    ImageSpaceShaderParam ImageSpaceParam;
    int iRenderTarget;
    int iRenderMode;
    NiPointer<NiNode> spFogOfWarOverlay;
    int GetRenderTarget() const { return iRenderTarget; }
    const LocalMapCamera& GetMapCamera() const { return Camera; }
    bool IsLocalMap() const { return GetRenderTarget() == 0x14; }
    BSShaderAccumulator* GetAccumulator() const { return spAccumulator; }
    NiCamera* GetCamera() const { return GetMapCamera().GetCamera(); }
    int GetDepthTarget() const { return IsLocalMap() ? 0xb : 1; }
    int GetAlbedoTarget() const { return IsLocalMap() ? 0x17 : 0x16; }
    int GetNormalTarget() const { return IsLocalMap() ? 0x15 : 0x1b; }
    unsigned int GetEffectIndex() const { return IsLocalMap() ? 0x99 : 0x98; }
    LocalMapCamera& GetMapCamera() { return Camera; }
    NiNode* GetOverlay() const { return spFogOfWarOverlay.get(); }
    bool NeedsCellSort(const OverlappedCellArena& cells) const {
        return IsLocalMap() && cells.QSize() > GetMaxCellCount();
    }
    bool IsOverlappingCellCullingEnabled() const { return DAT_1436da5e0; }
    unsigned int GetMaxCellCount() const { return DAT_1436da5f8; }
    bool DrawFogOfWar() const { return DAT_1436da580; }
    bool UsesMapMode() const { return iRenderMode == 0x25; }
    const RenderTargetProperties& GetRenderTargetProperties() const {
        return BSGraphics::RenderTargetManager::GetSingleton().GetProperties(GetRenderTarget());
    }
    unsigned int GetWidth() const { return GetRenderTargetProperties().uiWidth; }
    unsigned int GetHeight() const { return GetRenderTargetProperties().uiHeight; }
    ImageSpaceShaderParam& GetImageSpaceParam() { return ImageSpaceParam; }
    inline void SetupCuller(BSCullingProcess& culler, NiCamera* camera) {
        culler.SetAccumulator(GetAccumulator());
        culler.SetCullMode(3);
        culler.SetCustomCullPlanes(false);
        culler.SetCamera(camera);
    }
    inline void SetImageSpaceConstants() {
        GetImageSpaceParam().SetPixelConstant(0, 1.0f / static_cast<float>(GetWidth()),
                                              1.0f / static_cast<float>(GetHeight()), 0.0f, 0.0f);
    }
    void SetDepthTarget(int depth) {
        BSGraphics::RenderTargetManager::GetSingleton().SetTextureDepth(1, depth);
    }
    void SetNormalTarget(int normal) {
        BSGraphics::RenderTargetManager::GetSingleton().SetTextureRenderTarget(2, normal, false);
    }
    void SetCameraData(NiCamera* camera) {
        BSGraphics::SetCamera(camera);
        BSGraphics::State::GetSingleton().SetCameraData(camera, false, 0.0f, 1.0f);
    }
    void SetMapParams(float x, float y, float z) {
        BSGraphics::SetParamX(x);
        BSGraphics::SetParamY(y);
        BSGraphics::SetParamZ(z);
    }
    void SetupFogOfWar();
    NiTexture* Render(bool aSaveToTexture);
};

// src: PC_PDB_2019 0x1401dd040
NiTexture* LocalMapRenderer::Render(bool aSaveToTexture) {
    ShadowSceneNode* pWorld = BSGraphics::GetWorld();
    ScopedAppCull grass(pWorld->GetChild(3), true);
    ScopedAppCull local(Sky::GetSingleton()->GetRoot(), false);
    FUN_1401e09a0().SetEnabled(false);
    NiCamera* pCamera = GetCamera();
    NiCamera* pOldCamera = BSGraphics::GetCamera();
    SetCameraData(pCamera);
    BSCullingProcess Culler(0);
    SetupCuller(Culler, pCamera);
    GetMapCamera().Update();
    bool bOldLightUpdate = pWorld->GetDisableLightUpdate();
    pWorld->SetDisableLightUpdate(true);
    bool bOldPassEnabled = BSGraphics::GetPassEnabled();
    BSGraphics::SetPassEnabled(false);
    BSGraphics::SetSecondaryPassEnabled(false);
    BSGraphics::SetPassIndex(0);
    BSGraphics::Renderer::GetSingleton().SetClearColor(DAT_1458de3d8, DAT_1458de3dc, DAT_1458de3e0, 1.0f);
    bool bOldMapMode = BSGraphics::GetMapMode();
    BSGraphics::SetMapMode(UsesMapMode());
    NiPoint3 savedParams;
    savedParams.x = BSGraphics::GetParamX();
    savedParams.y = BSGraphics::GetParamY();
    savedParams.z = BSGraphics::GetParamZ();
    float fSavedW = BSGraphics::GetParamW();
    SetMapParams(10.0f, 10.0f, 60.0f);
    bool bOldMapEnabled = BSGraphics::GetMapEnabled();
    BSGraphics::SetMapEnabled(true);
    GetAccumulator()->SetRenderMode(0x12);
    GetAccumulator()->SetEyePosition(*pCamera);
    BSGraphics::Renderer::GetSingleton().ResetZPrePass();
    AccumulateSceneFunctor accumFunc(this);
    if (TES::GetSingleton()->GetWorldSpace()) {
        TESWorldSpace* pWorldSpace = TES::GetSingleton()->GetWorldSpace();
        accumFunc.SetExterior(false);
        if (!(pWorldSpace->HasFlag(0x40)))
            accumFunc.SetExterior(true);
    } else {
        accumFunc.SetExterior(true);
    }
    if (IsOverlappingCellCullingEnabled()) {
        TES* pTES = TES::GetSingleton();
        if (pTES->GetInteriorCell()) {
            accumFunc(*pTES->GetInteriorCell());
        } else {
            OverlappedCellArena overlappingCells;
            TESObjectCELL::GetOverlappedCells(GetMapCamera().GetMinExtent(), GetMapCamera().GetMaxExtent(),
                                              overlappingCells);
            if (NeedsCellSort(overlappingCells)) {
                CellArray nearestOverlappingCells(overlappingCells.QSize());
                AddCellFunctor addFunctor(nearestOverlappingCells);
                FUN_1401def90(&overlappingCells, &addFunctor);
                CellSortFunc pSort = NearestCellSort;
                ArrayQuickSort(nearestOverlappingCells, pSort);
                for (unsigned int i = 0; i < GetMaxCellCount(); ++i)
                    accumFunc(*nearestOverlappingCells[i]);
            } else {
                overlappingCells.ForEach(accumFunc);
            }
        }
    } else {
        TES::GetSingleton()->ForEachCell(accumFunc);
    }
    BSPortalGraphEntry* pEntry = Main::GetSingleton()->GetCameraPortalGraphEntry();
    if (pEntry && pEntry->GetGraph())
        BSShaderUtil::AccumulateSceneArray(pCamera, pEntry->GetGraph()->AlwaysRenderArray, Culler, false);
    BSShaderUtil::AccumulateScene(pCamera, pWorld->GetAt(9), Culler, false);
    BSShaderUtil::AccumulateScene(pCamera, pWorld->GetAt(8), Culler, false);
    BSGraphics::SetUpdateEnabled(false);
    BSGraphics::GetWorld()->ProcessQueuedLights(&Culler);
    BSGraphics::Renderer::GetSingleton().ResetState();
    int iDepthTarget = GetDepthTarget();
    int iAlbedoTarget = GetAlbedoTarget();
    int iNormalTarget = GetNormalTarget();
    if (IsLocalMap()) {
        BSGraphics::RenderTargetManager::GetSingleton().AcquireDepthStencil(iDepthTarget);
        BSGraphics::RenderTargetManager::GetSingleton().AcquireRenderTarget(iNormalTarget);
    }
    BSGraphics::RenderTargetManager::GetSingleton().AcquireRenderTarget(iAlbedoTarget);
    FUN_1401de700(pCamera, GetAccumulator(), iAlbedoTarget, iNormalTarget, iDepthTarget);
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentRenderTarget(0, 2, BSGraphics::Mode3);
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentRenderTarget(1, -1, BSGraphics::Mode0);
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentDepthStencilTarget(1, BSGraphics::Mode3, 0,
                                                                                 false);
    if (DrawFogOfWar()) {
        BSGraphics::RenderTargetManager::GetSingleton().SetCurrentRenderTarget(0, iAlbedoTarget,
                                                                               BSGraphics::Mode0);
        BSGraphics::RenderTargetManager::GetSingleton().SetCurrentDepthStencilTarget(0, BSGraphics::Mode3, 0,
                                                                                     false);
        BSGraphics::Renderer::GetSingleton().SetClearColor(1.0f, 1.0f, 1.0f, 0.0f);
        BSGraphics::Renderer::GetSingleton().ClearColor();
        BSGraphics::Renderer::GetSingleton().Flush();
        SetupFogOfWar();
        GetAccumulator()->ClearActivePasses(false);
        GetAccumulator()->SetRenderMode(0);
        BSShaderUtil::AccumulateScene(GetCamera(), GetOverlay(), Culler, false);
        SetAlphaBlendMode(0);
        BSShaderUtil::RenderScene(pCamera, GetAccumulator(), false);
        SetAlphaBlendMode(3);
    }
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentDepthStencilTarget(0, BSGraphics::Mode3, 0,
                                                                                 false);
    SetImageSpaceConstants();
    SetDepthTarget(iDepthTarget);
    SetNormalTarget(iNormalTarget);
    unsigned int uiEffect = GetEffectIndex();
    ImageSpaceManager::GetSingleton()->GetEffect(uiEffect)->SetActive(false);
    FUN_1427da0d0(ImageSpaceManager::GetSingleton(), uiEffect, iAlbedoTarget, GetRenderTarget(),
                  &GetImageSpaceParam());
    if (IsLocalMap()) {
        BSGraphics::RenderTargetManager::GetSingleton().ReleaseDepthStencil(iDepthTarget);
        BSGraphics::RenderTargetManager::GetSingleton().ReleaseRenderTarget(iNormalTarget);
    }
    BSGraphics::RenderTargetManager::GetSingleton().ReleaseRenderTarget(iAlbedoTarget);
    SetTexture(0);
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentRenderTarget(0, 1, BSGraphics::Mode3);
    NiTexture* pResult = 0;
    if (aSaveToTexture) {
        pResult = NiTexture::CreateEmpty(BSFixedString("LocalMap"), false, false);
        pResult->SetRendererTexture(BSGraphics::RenderTargetManager::GetSingleton().SaveRenderTargetToTexture(
            0x13, false, false, BSGraphics::DefaultUsage));
    }
    BSScaleformManager::GetSingleton()->GetRenderer()->SetCurrentRenderTarget();
    SetCameraData(pOldCamera);
    pWorld->SetDisableLightUpdate(bOldLightUpdate);
    BSGraphics::SetPassIndex(0);
    SetMapParams(savedParams.x, savedParams.y, savedParams.z);
    BSGraphics::SetMapEnabled(bOldMapEnabled);
    BSGraphics::SetParamW(fSavedW);
    BSGraphics::SetPassEnabled(bOldPassEnabled);
    BSGraphics::SetSecondaryPassEnabled(bOldPassEnabled);
    BSGraphics::SetMapMode(bOldMapMode);
    GetAccumulator()->ClearActivePasses(false);
    FUN_14282ead0(GetAccumulator(), 5, false);
    FUN_1401e09a0().SetEnabled(true);
    return pResult;
}
}   // namespace f4m_1401dd040
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
