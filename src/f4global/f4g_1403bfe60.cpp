#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiTransform.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContextScope {
    unsigned uiPrevious;
    explicit MemoryContextScope(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

#include "NiPointer.h"

class NiAVObject : public NiRefObject {
  public:
    char pad10[0x60];
    NiTransform m_kWorld;
    char padB0[0x70];
};

template <class T> class NiTObjectArray {
  public:
    virtual ~NiTObjectArray();
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
  public:
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void DetachChild(NiAVObject *pkChild);
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class AddCellGrassTask {
  public:
    virtual void Destroy(unsigned auiFlags);
    char pad08[0x28];
    long m_uiRefCount;
    char pad34[0x3c];
    bool bCancel;
    void DecRefCount() {
        long refs = _InterlockedDecrement(&m_uiRefCount);
        if (refs == 0)
            Destroy(1);
    }
};

extern bool FUN_140153cc0(const TESForm *self);

class BSTObjectArenaScrapAllocBase {
    void *pScrapHeap;

  public:
    BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
    struct Page {
        T values[N];
        Page *next;
    };
    Page *head, **next, *tail, *free;
    T *endValue, *firstValue;
    unsigned size;

  public:
    BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
    ~BSTObjectArena();
    struct Iterator {
        T *value;
        Page *page;
        Iterator(T *v, Page *p) : value(v), page(p) {}
        void advance() {
            ++value;
            if (value >= page->values + N) {
                page = page->next;
                if (page)
                    value = page->values;
            }
        }
    };
    Iterator end() const {
        T *v = endValue;
        if (tail && v >= tail->values + N && tail->next)
            v = tail->next->values;
        return Iterator(v, 0);
    }
    Iterator begin() const { return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head); }
};
typedef BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32> RefArena;

class BSTIteratorBase {
  public:
    ~BSTIteratorBase() {}
};
template <class T> struct ArrayIterator : BSTIteratorBase {
    T *current;
    ArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
    void operator++() { ++current; }
};
template <class T> class CellArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    T &operator[](int aiIndex) { return static_cast<T *>(data)[aiIndex]; }
    ArrayIterator<T> begin() {
        T *first = nullptr;
        if (size)
            first = static_cast<T *>(data);
        return first;
    }
    ArrayIterator<T> end() { return !size ? nullptr : static_cast<T *>(data) + size; }
};

struct CellAttachDetachEvent {
    class TESObjectCELL *pCell;
    int eType;
};
extern void FUN_140100e00(const CellAttachDetachEvent &arEvt);

class TESObjectLAND {
  public:
    bool FUN_1403a5f30();
    void FUN_1403a22c0();
    // ClearLandShaderBuffers receives the result of the second GetLand call as its object.
    void FUN_1403a7ff0();
};
class ModelLoader {
  public:
    void FUN_1400e4240(TESObjectCELL *apCell);
};
class ExtraDataList {
  public:
    void FUN_140099440(NiPointer<AddCellGrassTask> &arTask);
    unsigned FUN_14008f990();
    void FUN_14008f9c0(unsigned aiTime);
};
class TES {
  public:
    char pad00[0x20];
    NiNode *pObjRoot;
    char pad28[0x30];
    TESObjectCELL *pInteriorCell;
    void FUN_140100520(TESObjectCELL *apCell);
    void FUN_1400fbb00(TESObjectCELL *apCell);
};
class ProcessLists {
  public:
    void FUN_140f0d960(const TESObjectCELL *apCell);
    void FUN_140f03a20(TESObjectCELL *apCell, bool abChangeLevel, bool abForceLastSeenTime);
};
class NavMeshObstacleManager {
  public:
    void FUN_140757260(TESObjectREFR *apRef);
    void FUN_140757710(TESObjectREFR *apDoorRef);
};
class TESDataHandler {
  public:
    char pad0000[0x100d];
    bool bSaveLoadGame;
    bool FUN_14011b060(unsigned aiFormID);
};
class BGSSaveLoadGame {
  public:
    char pad000[0x360];
    unsigned uiFlags;
    bool GetSaveFlag() const { return (uiFlags >> 1) & 1; }
    void FUN_140cdd070(TESForm *apForm);
};
class BGSLargeRefData {
  public:
    void FUN_140375120(TESObjectCELL *apCell, bool abAttach);
};
class BGSTerrainManager {
  public:
    char pad00[0x3c];
    bool bInitialUpdateDone;
    enum UPDATE_TYPE { DetachCell = 3 };
    void Update(const NiPoint3 &aViewPos, const UPDATE_TYPE &aeUpdateType, bool abExteriorPreload);
};
class BSPortalGraph {
  public:
    void FUN_141cbce60(NiAVObject *pkChild);
    void FUN_141cbd1b0(NiNode *apNode);
};
class TESWorldSpace {
  public:
    char pad000[0x88];
    unsigned char cFlags;
    char pad089[0x258 - 0x89];
    BGSLargeRefData LargeRefData;
    BGSTerrainManager *FUN_140493070(bool abAllowCreate);
    BSPortalGraph *FUN_1404949c0();
};
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
  public:
    void FUN_1427af590(NiAVObject *ap3D);
    void FUN_1427af250(unsigned aCellID);
};
}
class Calendar {
  public:
    unsigned FUN_140d1db40() const;
};
struct CameraOwner {
    char pad000[0x140];
    NiAVObject *pCameraNode;
};
struct DetachSetting {
    char pad00[0x25];
    bool bValue;
};
struct VisibilityEntry {
    char pad00[0xc];
    volatile unsigned uiState;
    char pad10[0x10];
    void *pData;
};
struct EXTERIOR_DATA {
    int iCellX;
    int iCellY;
};
struct LOADED_CELL_DATA {
    char pad000[0xd8];
    CellArray<NiPointer<NiNode>> AttachedTransitionCellA;
    char pad0f0[0x1b8 - 0xf0];
    NiPointer<BSPortalGraph> spPortalGraph;
    NiPointer<NiNode> spCell3D;
    char pad1c8[0x20c - 0x1c8];
    unsigned int RefsAttachedDelay;
    char pad210[5];
    bool bRefsFullyLoaded;
};

extern ModelLoader *DAT_1458cee90;
extern TES *DAT_145aa4288;
extern ProcessLists *DAT_1458cee98;
extern NavMeshObstacleManager *DAT_1458d0af8;
extern TESDataHandler *DAT_1458cf080;
extern BGSSaveLoadGame *DAT_145a73360;
extern CameraOwner *DAT_145aa4358;
extern BSPrecomputedVisibility::MultiCellVisibilityData *DAT_1458d0aa8;
extern Calendar *DAT_1458d0ac0;
extern DetachSetting *DAT_145aa4278;

class TESObjectCELL : public TESForm {
  public:
    char pad20[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    EXTERIOR_DATA *pCellDataExterior;
    TESObjectLAND *pCellLand;
    float fWaterHeight;
    class NavMeshArray *pNavMeshes;
    CellArray<NiPointer<TESObjectREFR>> ReferencesA;
    void *spAutoWater;
    char WaterSet[0x30];
    BSSpinLock kSpinLock;
    TESWorldSpace *pWorldSpace;
    LOADED_CELL_DATA *pLoadedData;
    class BGSLightingTemplate *pLightingTemplate;
    VisibilityEntry *hVisibilityData;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    NiNode *Get3D() const {
        NiNode *pNode = 0;
        if (pLoadedData)
            pNode = pLoadedData->spCell3D;
        return pNode;
    }
    __forceinline NiAVObject *Get3DChild(unsigned short ausIndex) const {
        if (pLoadedData) {
            NiNode *node = pLoadedData->spCell3D;
            if (node && ausIndex < node->m_kChildren.m_usSize)
                return node->m_kChildren.m_pBase[ausIndex];
        }
        return 0;
    }
    BSPortalGraph *GetPortalGraph() const {
        if (pLoadedData && pLoadedData->spPortalGraph)
            return pLoadedData->spPortalGraph;
        if (!IsInterior() && pWorldSpace)
            return pWorldSpace->FUN_1404949c0();
        return 0;
    }
    bool IsVisibilityLoaded() const {
        if (!hVisibilityData)
            return false;
        unsigned uiState = hVisibilityData->uiState & 0x70000000;
        return (uiState == 0x30000000 || uiState == 0x40000000) && hVisibilityData->pData;
    }
    bool UseWideCellCoords() const {
        if (pCellDataExterior) {
            int iX = pCellDataExterior->iCellX;
            int iY = pCellDataExterior->iCellY;
            if (iX < -128 || iX > 127 || iY < -128 || iY > 127)
                return true;
        }
        return false;
    }
    void WaitForGrassCreate() {
        unsigned uiSpin = 0;
        while (GrassCreateLock.lockCount != 0) {
            if (uiSpin < 10000) {
                ++uiSpin;
                Sleep(0);
            } else
                Sleep(1);
        }
        _mm_mfence();
    }

    void Detach(bool abDetachHavok, bool abDetachingDuringCellUnload);
    void FUN_1403c5670();
    void FUN_1403c4720();
    void FUN_1403c3ed0(const NiPointer<TESObjectREFR> &arspRef, RefArena &arOutObstaclesToRemove,
                       RefArena &arOutDoorsToRemove) const;
    void FUN_1403b8e10(bool abDisabled);
    TESObjectLAND *FUN_1403b1530();
    void FUN_1403b4830();
    void FUN_1403b42e0();
};

// src: PC_PDB_2019 0x1403bfe60
void TESObjectCELL::Detach(bool abDetachHavok, bool abDetachingDuringCellUnload) {
    MemoryContextScope context(0x67);
    int eOldState = cCellState;
    if (eOldState == 7 || eOldState == 8) {
        CellAttachDetachEvent detaching = {this, 2};
        FUN_140100e00(detaching);
        cCellState = 5;
        if (pCellLand && pCellLand->FUN_1403a5f30())
            pCellLand->FUN_1403a22c0();
        DAT_1458cee90->FUN_1400e4240(this);
        {
            BSAutoLock<BSSpinLock> lock(GrassTaskLock);
            NiPointer<AddCellGrassTask> sptask;
            spExtraList.pPtr->FUN_140099440(sptask);
            if (sptask)
                sptask->bCancel = true;
        }
        WaitForGrassCreate();
        if (IsInterior())
            DAT_145aa4288->FUN_140100520(this);
        else
            DAT_145aa4288->FUN_1400fbb00(this);
        if (abDetachHavok)
            FUN_1403c5670();
        DAT_145aa4288->pObjRoot->DetachChild(Get3D());
        RefArena obstaclesToRemove;
        RefArena doorsToRemove;
        FUN_1403c4720();
        for (int i = ReferencesA.size - 1; i >= 0; --i) {
            NiPointer<TESObjectREFR> spref(ReferencesA[i]);
            if (spref)
                FUN_1403c3ed0(spref, obstaclesToRemove, doorsToRemove);
        }
        kSpinLock.Unlock();
        DAT_1458cee98->FUN_140f0d960(this);
        for (RefArena::Iterator it = obstaclesToRemove.begin(), last = obstaclesToRemove.end();
             it.value != last.value; it.advance())
            DAT_1458d0af8->FUN_140757260(*it.value);
        for (RefArena::Iterator it = doorsToRemove.begin(), last = doorsToRemove.end(); it.value != last.value;
             it.advance())
            DAT_1458d0af8->FUN_140757710(*it.value);
        cCellState = 4;
        bCellDetached = true;
        if (!abDetachingDuringCellUnload && DAT_1458cf080 && !DAT_1458cf080->bSaveLoadGame)
            DAT_1458cee98->FUN_140f03a20(this, true, true);
        if (DAT_1458cf080->FUN_14011b060(iFormID))
            DAT_145a73360->FUN_140cdd070(this);
        if (!IsInterior() && pWorldSpace) {
            TESWorldSpace *pWorld = pWorldSpace;
            pWorld->LargeRefData.FUN_140375120(this, false);
            if (!DAT_145aa4288->pInteriorCell && !DAT_1458cf080->bSaveLoadGame) {
                BGSTerrainManager *pTerrain = pWorld->FUN_140493070(false);
                if (pTerrain->bInitialUpdateDone)
                    pTerrain->Update(DAT_145aa4358->pCameraNode->m_kWorld.m_Translate, BGSTerrainManager::DetachCell,
                                     false);
            }
        }
        BSPortalGraph *pPortalGraph = GetPortalGraph();
        if (pPortalGraph) {
            pPortalGraph->FUN_141cbce60(Get3DChild(0));
            pPortalGraph->FUN_141cbce60(Get3DChild(1));
            pPortalGraph->FUN_141cbce60(Get3DChild(4));
            if (!IsInterior() && pWorldSpace && (pWorldSpace->cFlags & 0x40)) {
                for (unsigned i = 0; i < 4; ++i) {
                    NiNode *pNode = static_cast<NiNode *>(Get3DChild(2));
                    pPortalGraph->FUN_141cbce60(pNode ? static_cast<NiAVObject*>(pNode->m_kChildren.m_pBase[i]) : 0);
                }
            }
            pPortalGraph->FUN_141cbd1b0(static_cast<NiNode *>(Get3DChild(3)));
            if (pLoadedData) {
                for (auto object : pLoadedData->AttachedTransitionCellA) {
                    if (object) {
                        pPortalGraph->FUN_141cbce60(object);
                        DAT_1458d0aa8->FUN_1427af590(object);
                    }
                }
            }
        }
        FUN_1403b8e10(true);
        CellAttachDetachEvent detached = {this, 3};
        FUN_140100e00(detached);
        if (FUN_1403b1530())
            FUN_1403b1530()->FUN_1403a7ff0();
        FUN_1403b4830();
        if (IsVisibilityLoaded())
            DAT_1458d0aa8->FUN_1427af250(iFormID);
        pLoadedData->RefsAttachedDelay = 0;
        pLoadedData->bRefsFullyLoaded = false;
    }
    FUN_1403b42e0();
    if (eOldState >= 4 && !FUN_140153cc0(this)) {
        unsigned uiHoursPassed = DAT_1458d0ac0->FUN_140d1db40();
        if (uiHoursPassed != 0xffffffff || spExtraList.pPtr->FUN_14008f990() != 0) {
            if (!((DAT_145a73360->GetSaveFlag() || DAT_145aa4278->bValue) && uiHoursPassed))
                spExtraList.pPtr->FUN_14008f9c0(uiHoursPassed);
            if (uiHoursPassed) {
                AddChange(0x40000000);
                if (!IsInterior()) {
                    if (UseWideCellCoords())
                        AddChange(0x10000000);
                    else
                        AddChange(0x20000000);
                }
            } else {
                RemoveChange(0x70000000);
            }
        }
    }
}
