// src/f4staging/f4blk_1400f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1400ff970
namespace f4m_1400ff970 {
// An array position.
template <class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pCurrent(arOther.pCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
    void clear()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class TESObjectCELL;

template <class T, class Allocator, class U> bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const U& arValue);

// src: PC_PDB_2019 (NiUpdateData)
struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}

    float fTime;
    void* pCamera;
    void* pVisibleSet;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject
{
public:
    // NiAVObject::Update.
    void FUN_141ba3be0(NiUpdateData& arData);

    char pad00[0xa0];
    NiPoint3 kWorldTranslate;
};

// src: PC_PDB_2019 (GridCellArray)
class GridCellArray
{
public:
    virtual ~GridCellArray();
    virtual void DetachAll();
    virtual void KillAll();
    virtual bool SetCenter(int aiX, int aiY);

    void EnableQueuedCellAttachDetach(bool abEnable);
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool IsRefListLocked();
};

// src: PC_PDB_2019 (BGSTerrainManager)
class BGSTerrainManager
{
public:
    enum UPDATE_TYPE
    {
        UPDATE_NONE,
        UPDATE_NORMAL,
        UPDATE_FORCE
    };

    void UnloadAll(bool abImmediate, bool abKeepRoot);
    void Update(const NiPoint3& arPosition, const UPDATE_TYPE& areType, bool abForce);
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    void FreeLoadedWorldData();
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    // TESDataHandler::UnloadCell.
    void FUN_140113b30(TESObjectCELL* apCell);
    void CloseAllTES(bool abForce);
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 4
};

// src: PC_PDB_2019 (IOManager)
class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

namespace BSTextureDB
{
void PurgeUnusedTextures(bool abForce);
} // namespace BSTextureDB

// src: PC_PDB_2019 (MODEL_COUNT_TYPE)
enum MODEL_COUNT_TYPE
{
    MODEL_COUNT_FULL,
    MODEL_COUNT_GRID
};

// The camera whose root node marks where terrain loads.
struct PlayerCameraRoot
{
    char pad000[0x140];
    NiAVObject* pCameraRoot;
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    void ReloadGridCells(bool abFullreload);
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
    // TES::SetWorldSpace.
    void FUN_1400f7a90(TESWorldSpace* apWorldSpace, bool abInitPositionVars);

protected:
    void GridArrayLoad();

public:
    char pad00[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x8];
    NiAVObject* pLODLandRoot;
    char pad30[0x18];
    int iCurrentGridX;
    int iCurrentGridY;
    char pad50[0x8];
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    char pad70[0x5a];
    bool bAllowUnusedPurge;
    char padCB[0xd];
    TESWorldSpace* pWorldSpace;
};

extern TESDataHandler* DAT_1458cf080;
extern ProcessLists* DAT_1458cee98;
extern IOManager* DAT_145fff088;
extern PlayerCameraRoot* DAT_145aa4358;
// The grid size setting.
extern Setting DAT_1436d4880;
// TES::bReloading.
extern bool DAT_1458d09cc;
// The preloaded exterior cells.
extern BSTArray<TESObjectCELL*, BSTArrayHeapAllocator> DAT_1458d0908;

// Marks the grid as reloading and holds back queued cell attaches for its lifetime.
struct GridReloadGuard
{
    explicit GridReloadGuard(GridCellArray* apGrid) : pGrid(apGrid)
    {
        DAT_1458d09cc = true;
        pGrid->EnableQueuedCellAttachDetach(false);
    }
    ~GridReloadGuard()
    {
        DAT_1458d09cc = false;
        pGrid->EnableQueuedCellAttachDetach(true);
    }

    GridCellArray* pGrid;
};

// src: PC_PDB_2019 0x1400ff970
void TES::ReloadGridCells(bool abFullreload)
{
    if (DAT_1458cf080 && !pInteriorCell && !DAT_1458d09cc)
    {
        GridReloadGuard kGuard(pGridCellA);
        if (abFullreload && pWorldSpace)
        {
            pGridCellA->DetachAll();
            pWorldSpace->GetTerrainManager(false)->UnloadAll(true, false);
            BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_FORCE;
            pWorldSpace->GetTerrainManager(false)->Update(DAT_145aa4358->pCameraRoot->kWorldTranslate, eType, false);
            pGridCellA->SetCenter(iCurrentGridX, iCurrentGridY);
            TESWorldSpace* pOldWorldSpace = pWorldSpace;
            for (unsigned int i = 0; i < DAT_1436d4880.uValue.u; ++i)
            {
                if (pExteriorBuffer[i] && !pExteriorBuffer[i]->IsRefListLocked())
                {
                    DAT_1458cf080->FUN_140113b30(pExteriorBuffer[i]);
                    RemoveFirstEqualFast(DAT_1458d0908, pExteriorBuffer[i]);
                    pExteriorBuffer[i] = 0;
                }
            }
            for (BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>::iterator it = DAT_1458d0908.begin(), itEnd = DAT_1458d0908.end(); it != itEnd; ++it)
                DAT_1458cf080->FUN_140113b30(*it);
            DAT_1458d0908.clear();
            int iLoaded = 0;
            for (__int64 i = 0; i < DAT_1436d4880.uValue.i; ++i)
            {
                if (pExteriorBuffer[i])
                    ++iLoaded;
            }
            if (!iLoaded && pWorldSpace)
            {
                pWorldSpace->FreeLoadedWorldData();
                pWorldSpace = 0;
            }
            FUN_1400f7a90(pOldWorldSpace, true);
            if (bAllowUnusedPurge)
                BSTextureDB::PurgeUnusedTextures(false);
            InitModelsToLoad(MODEL_COUNT_FULL);
            GridArrayLoad();
            DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_CRITICAL);
            DAT_1458cee98->ProcessInitPackageLocationsQueue();
            DAT_1458cee98->ProcessInitAnimPositionQueue();
            DAT_1458cee98->ProcessSyncPositionQueue();
            DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_CRITICAL);
        }
        else
        {
            pGridCellA->SetCenter(iCurrentGridX, iCurrentGridY);
            InitModelsToLoad(MODEL_COUNT_GRID);
            GridArrayLoad();
        }
        NiUpdateData UpdateData;
        pLODLandRoot->FUN_141ba3be0(UpdateData);
        if (bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
        DAT_1458cf080->CloseAllTES(false);
    }
}
}   // namespace f4m_1400ff970

// @f4 0x1400ffca0
namespace f4m_1400ffca0 {
class TESObjectCELL {
public:
    char formAndComponents[64];
    unsigned short cellFlags, gameFlags;
    unsigned char cellState;
};
class TESWorldSpace {
public:
    char formHeader[20];
    unsigned formID;
};
class TESDataHandler;
class ProcessLists;
class BGSSaveLoadGame {
public:
    char loadState[0x360];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class NiUpdateData {
public:
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
};
class NiAVObject {};
class NiNode : public NiAVObject {
public:
    char objectAndChildren[0x134];
    unsigned short childCount;
};
class TES {
public:
    void* eventSinks[2];
    void *pGridDistantA, *pGridCellA, *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot, *pObjLight, *pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL *pInteriorCell, **pInteriorBuffer, **pExteriorBuffer;
    unsigned iTempInteriorBufferSize, iTempExteriorBufferSize;
    int iSaveGridX, iSaveGridY;
    char loadingState[88];
    TESWorldSpace* pWorldSpace;
protected:
    void GridArrayLoad();
};

extern bool DAT_1458d08b3, DAT_1436d4dc8, DAT_1465422a0, DAT_1436d4de0;
extern unsigned DAT_1436d9b50, DAT_1436d4888;
extern TESDataHandler* DAT_1458cf080;
extern TES* DAT_145aa4288;
extern BGSSaveLoadGame* DAT_145a73360;
extern ProcessLists* DAT_1458cee98;
extern TESObjectCELL** DAT_1458d0908;
extern BSTArrayBase DAT_1458d0918;
extern __declspec(thread) unsigned DAT_146a8c9c0, DAT_146a8c8bc;
extern void FUN_14035db90(unsigned, int, int, TESWorldSpace*, int);
extern void FUN_1400ff750(TES*, int, int, int, int);
extern TESObjectCELL* FUN_140113480(TESDataHandler*, int, int, TESWorldSpace*, bool);
extern bool FUN_140100450(TES*, TESObjectCELL*);
extern void FUN_140100520(TES*, TESObjectCELL*);
extern void FUN_1401007a0(TES*, TESObjectCELL*);
extern void FUN_140cdc280(BGSSaveLoadGame*, bool);
extern void FUN_140f05d90(ProcessLists*);
extern void FUN_1403b99d0(TESObjectCELL*, bool);
extern void FUN_1403b3c20(TESObjectCELL*);
extern NiNode* FUN_1403b2140(TESObjectCELL*);
extern void FUN_141ba3be0(NiAVObject*, NiUpdateData&);
extern void FUN_140495050(TESWorldSpace*);

static inline int FindCell(TESObjectCELL* cell)
{
    unsigned count = DAT_1458d0918.size;
    int index = -1;
    unsigned i = 0;
    for (; i < count && index == -1; ++i)
        if (DAT_1458d0908[i] == cell) index = i;
    return index;
}

static inline bool IsExteriorBuffered(TESObjectCELL* cell)
{
    bool found = false;
    for (unsigned i = 0; i < DAT_1436d4888 && !found; ++i)
        found = DAT_145aa4288->pExteriorBuffer[i] == cell;
    if (!found) {
        found = FindCell(cell) != -1;
    }
    return found;
}

class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};

// src: PC_PDB_2019 0x1400ffca0
void TES::GridArrayLoad()
{
    ScopedMemoryContext context(0x67);
    bool previousSetting = DAT_1465422a0;
    DAT_1465422a0 = DAT_1458d08b3 ? DAT_1436d4dc8 : previousSetting;
    short startX = short(iCurrentGridX - (DAT_1436d9b50 >> 1));
    short startY = short(iCurrentGridY - (DAT_1436d9b50 >> 1));
    bool combined = false;
    if (DAT_1458d08b3) combined = true;
    DAT_145a73360->flags |= 0x10;
    if (DAT_1458d08b3 && DAT_1436d4de0)
        FUN_14035db90(pWorldSpace->formID, startX, startY, pWorldSpace, 0);
    short gridSize = short(DAT_1436d9b50);
    for (short x = 0; x < gridSize; ++x) {
        for (short y = 0; y < gridSize; ++y) {
            FUN_1400ff750(this, x, y, startX + x, startY + y);
            TESObjectCELL* cell = FUN_140113480(DAT_1458cf080, startX + x, startY + y, pWorldSpace, false);
            if (cell) {
                bool interior = (cell->cellFlags & 1) != 0;
                if (interior ? FUN_140100450(DAT_145aa4288, cell) : IsExteriorBuffered(cell)) {
                    if (interior) FUN_140100520(this, cell);
                    else FUN_1401007a0(this, cell);
                }
            }
        }
    }
    DAT_145a73360->flags &= ~0x10u;
    if (!DAT_145a73360->HasFlag(1)) {
        bool allowChanges = !(DAT_146a8c8bc & 1);
        DAT_146a8c8bc |= 1;
        bool initializing = ((DAT_146a8c8bc >> 3) & 1) != 0;
        DAT_146a8c8bc |= 8;
        FUN_140cdc280(DAT_145a73360, false);
        if (initializing) DAT_146a8c8bc |= 8;
        else DAT_146a8c8bc &= ~8u;
        if (!allowChanges) DAT_146a8c8bc |= 1;
        else DAT_146a8c8bc &= ~1u;
    }
    FUN_140f05d90(DAT_1458cee98);
    gridSize = short(DAT_1436d9b50);
    for (short x = 0; x < gridSize; ++x) {
        for (short y = 0; y < gridSize; ++y) {
            if (pWorldSpace) {
                TESObjectCELL* cell = FUN_140113480(DAT_1458cf080, startX + x, startY + y, pWorldSpace, false);
                if (cell) {
                    if (cell->cellState == 7) {
                        FUN_1403b99d0(cell, !combined);
                        FUN_1403b3c20(cell);
                        NiNode* root = FUN_1403b2140(cell);
                        if (!root->childCount) {
                            NiUpdateData UpdateData;
                            FUN_141ba3be0(root, UpdateData);
                        }
                    }
                    if (cell->cellFlags & 1) FUN_140100520(this, cell);
                    else FUN_1401007a0(this, cell);
                }
            }
        }
    }
    if (pWorldSpace) FUN_140495050(pWorldSpace);
    DAT_1465422a0 = DAT_1458d08b3 ? previousSetting : DAT_1465422a0;

}
}   // namespace f4m_1400ffca0
