// src/f4staging/f4blk_1400f0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1400f7d50
namespace f4m_1400f7d50 {
// src: PC_PDB_2019 0x1400f7d50

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pVisibleSet;
    uint32_t uiFlags;
};

class BSPortalGraph;
class BSCullingProcess;
class BGSLocation;
class TESWorldSpace;

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
public:
    char pad00[0x134];
    uint16_t usChildCount;
};

class BGSEncounterZone
{
public:
    void DetermineLevel();
};

class ExtraDataList
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

class TESObjectCELL
{
public:
    BGSEncounterZone* GetEncounterZone();
    void Detach(bool abFlag1, bool abFlag2);
    BGSLocation* GetLocation();
    void AttachToWorld(NiNode* apRoot);
    bool LoadAllTempData();
    void AttachModels(bool abFlag);
    void AttachCombinedObjectArt();
    NiNode* Load3D();
    void AttachLights(bool abFlag);
    uint32_t FUN_1403c2110();
    uint32_t GetQueuedRefCount() { return FUN_1403c2110(); }

    enum CELL_STATE { CS_ATTACHED = 4, CS_DETACHING = 8 };

    char pad00[0x44];
    uint8_t cCellState;
    char pad45[0x48 - 0x45];
    ExtraDataList* spExtraList;
    char pad50[0x80 - 0x50];
    int iRefCount;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    void EnableQueuedCellAttachDetach(bool abEnable);
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;
};

class BGSTerrainManager
{
public:
    static void Show();
    static void Hide();
};

class TESWorldSpace
{
public:
    void DetachPortalGraph();
    TESObjectCELL* GetSkyCell();
};

class ShadowSceneNode
{
public:
    void SetPortalGraph(BSPortalGraph* apGraph);
    void ProcessQueuedLights(BSCullingProcess* apProcess);
};

class TESDataHandler
{
public:
    void CloseAllTES(bool abFlag);
};

class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_HIGH = 2, IO_TASK_PRIORITY_LOW = 4 };

class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class NavMeshObstacleManager
{
public:
    void ForceUpdateAllObstacles();
};

class BSShaderManager
{
public:
    static void SetInterior(bool abInterior);
    static void ClearAllShaderPassStages();
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool abFlag);
}

namespace JobListManager
{
    void Reset();
}

namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        void Update(bool abFlag);
    };
}

class LoadedAreaBound
{
public:
    void Clear();
};

struct ExteriorCellData
{
    char pad00[0x172];
    bool bExteriorLoaded;
};

class ExteriorCellSingleton
{
public:
    ExteriorCellData* pData;
};

class BGSSaveLoadGame
{
public:
    bool GetLoading() const { return (uiGlobalFlags >> 1) & 1; }

    char pad00[0x360];
    uint32_t uiGlobalFlags;
};

class BSTEventSinkStub
{
public:
    virtual void Slot00();
};

class TES : public BSTEventSinkStub
{
public:
    void LoadInterior(TESObjectCELL* apNewInterior, const NiPoint3* apPos);
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abFlag, TESObjectCELL* apCell);
    void PurgeBufferedCells();
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void SetAtmosphere(TESObjectCELL* apCell);
    void RemoveAllGrass();
    void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag1, bool abFlag2);
    void HideLoadingMenu(BGSLocation* apLocation, bool abFlag1, float afTime, bool abFlag2);
    void RemoveCellFromInteriorBuffer(TESObjectCELL* apCell);
    void ActivateAllSubmergedReferencesIslands();

    TESObjectCELL* GetCurrentCell()
    {
        if (pInteriorCell)
            return pInteriorCell;
        if (iCurrentGridX != 0x7fffffff && iCurrentGridY != 0x7fffffff)
            return GetGridCellCell(iCurrentGridX, iCurrentGridY);
        return 0;
    }


protected:
    void DetachGridCells();
    uint32_t FreeExteriorBuffer(bool abFlag, TESWorldSpace* apWorld);
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    void AddToInteriorBuffer(TESObjectCELL* apCell);

public:
    void* pSink2;
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    void* pObjLODWaterRoot;
    void* pObjLight;
    void* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    uint32_t iTempInteriorBufferSize;
    uint32_t iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    void* pTACRegionFilter;
    void* pSky;
    char listActiveImageSpaceModifiers[0x10];
    uint32_t iTotalToLoad;
    uint32_t iLoaded;
    uint64_t CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    char DeadCount[0x18];
    void* spPreloadedAddonNodes;
    void* BloodDecalPreload1;
    void* spPreloadedForms;
    void* spPreloadedDefaultModels;
    void* pParticleCacheHead;
    uint32_t iPlaceableWaterCount;
    void* pNavMeshInfoMap;
    LoadedAreaBound* spLoadedAreaBound;
};

class QueuedCellAttachDetachGuard
{
public:
    QueuedCellAttachDetachGuard(GridCellArray* apArray) : pArray(apArray) { pArray->EnableQueuedCellAttachDetach(false); }
    ~QueuedCellAttachDetachGuard() { pArray->EnableQueuedCellAttachDetach(true); }
    GridCellArray* pArray;
};

inline int FloorToInt(float afValue)
{
    float ftrunc = (float)(int)afValue;
    if (!(afValue - ftrunc >= 0.0f))
        ftrunc -= 1.0f;
    return (int)ftrunc;
}

extern ExteriorCellSingleton* DAT_1458d0a90;
extern ShadowSceneNode* DAT_146721b70;
extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadGame* DAT_145a73360;
extern ProcessLists* DAT_1458cee98;
extern IOManager* DAT_145fff088;
extern TES* DAT_145aa4288;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bPreemptivelyUnloadCells;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iLargeIntRefCount;

void TES::LoadInterior(TESObjectCELL* apNewInterior, const NiPoint3* apPos)
{
    QueuedCellAttachDetachGuard QueuedGuard(pGridCellA);
    DAT_1458d0a90->pData->bExteriorLoaded = false;
    TESObjectCELL* poldcell = pInteriorCell;
    if (poldcell == apNewInterior) {
        UpdateCurrentGridCell(*apPos, false, 0);
        return;
    }
    bool bLoading = DAT_145a73360->GetLoading();
    if (bPreemptivelyUnloadCells.uValue.b) {
        uint32_t ufreed;
        if (poldcell) {
            DetachGridCells();
            ufreed = FreeExteriorBuffer(true, 0);
        } else
            ufreed = FreeExteriorBuffer(true, 0);
        if (ufreed && bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
    }
    BGSEncounterZone* pzone = apNewInterior->GetEncounterZone();
    if (pzone)
        pzone->DetermineLevel();
    RemoveAllGrass();
    DAT_146721b70->SetPortalGraph(0);
    DAT_146721b70->ProcessQueuedLights(0);
    bool bwasInterior = false;
    if (poldcell) {
        bwasInterior = true;
        poldcell->Detach(bwasInterior, false);
        BSShaderManager::ClearAllShaderPassStages();
    }
    if (!IsInteriorBuffered(apNewInterior)) {
        JobListManager::Reset();
        TESObjectCELL* plast = pInteriorBuffer[iInteriorBufferSize.uValue.u - 1];
        if (plast)
            RemoveCellFromInteriorBuffer(plast);
    }
    pInteriorCell = apNewInterior;
    BSShaderManager::SetInterior(true);
    if (apNewInterior) {
        if (iSaveGridX == 0x7fffffff && !bwasInterior) {
            iSaveGridX = iCurrentGridX;
            iSaveGridY = iCurrentGridY;
            if (DAT_1458cf080) {
                for (uint32_t x = 0; x < uGridsToLoad.uValue.u; ++x) {
                    for (uint32_t y = 0; y < uGridsToLoad.uValue.u; ++y) {
                        TESObjectCELL* pgridcell = pGridCellA->Get(x, y)->pCell;
                        if (pgridcell && pgridcell->cCellState == TESObjectCELL::CS_DETACHING)
                            pgridcell->Detach(false, false);
                    }
                }
                if (!GetCurrentCell()->spExtraList->GetInteriorLODWorldSpace())
                    BGSTerrainManager::Hide();
                else
                    BGSTerrainManager::Show();
                if (pWorldSpace)
                    pWorldSpace->DetachPortalGraph();
                NiUpdateData UpdateData;
                pLODLandRoot->Update(UpdateData);
            }
        }
        if (pWorldSpace) {
            TESObjectCELL* pskycell = pWorldSpace->GetSkyCell();
            if (pskycell && pskycell->cCellState == TESObjectCELL::CS_DETACHING)
                pskycell->Detach(true, false);
        }
        iCurrentGridX = FloorToInt(apPos->x) >> 12;
        iCurrentGridY = FloorToInt(apPos->y) >> 12;
        apNewInterior->LoadAllTempData();
        if (bPreemptivelyUnloadCells.uValue.b && apNewInterior->iRefCount > iLargeIntRefCount.uValue.i)
            PurgeBufferedCells();
        if (apNewInterior->iRefCount && apNewInterior->cCellState != TESObjectCELL::CS_ATTACHED)
            ShowLoadingMenu(apNewInterior->GetLocation(), true, false);
        apNewInterior->AttachToWorld(pObjRoot);
        if (spLoadedAreaBound)
            spLoadedAreaBound->Clear();
        DAT_1458cee98->ProcessInitPackageLocationsQueue();
        apNewInterior->AttachModels(true);
        SetAtmosphere(apNewInterior);
        if (!bLoading) {
            if (apNewInterior->GetQueuedRefCount())
                DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
            DAT_1458cee98->ProcessInitPackageLocationsQueue();
            DAT_1458cee98->ProcessInitAnimPositionQueue();
            DAT_1458cee98->ProcessSyncPositionQueue();
            if (apNewInterior->GetQueuedRefCount())
                DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
        }
        apNewInterior->AttachCombinedObjectArt();
        DAT_145aa4288->ActivateAllSubmergedReferencesIslands();
        if (bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
        DAT_1458cf080->CloseAllTES(false);
        NiNode* p3d = apNewInterior->Load3D();
        if (!p3d->usChildCount) {
            NiUpdateData UpdateData;
            p3d->Update(UpdateData);
        }
        apNewInterior->AttachLights(true);
        AddToInteriorBuffer(apNewInterior);
    }
    if (bRunningCellTests || bRunningCellTests2)
        HideLoadingMenu(0, false, -1.0f, false);
    DAT_1458d0aa8->Update(true);
    if (bAllowUnusedPurge)
        BSTextureDB::PurgeUnusedTextures(false);
    if (!DAT_145a73360->GetLoading())
        DAT_1458d0af8->ForceUpdateAllObstacles();
}
}   // namespace f4m_1400f7d50
