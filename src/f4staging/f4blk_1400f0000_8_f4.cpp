// src/f4staging/f4blk_1400f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1400f8250
namespace f4m_1400f8250 {
// src: PC_PDB_2019 0x1400f8250

class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}
    float x, y;
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pVisibleSet;
    uint32_t uiFlags;
};

class NiNode;
class BSPortalGraph;
class BSGeometry;
class BGSLocation;
class TESClimate;
struct GridCell;

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

class TESObjectCELL
{
public:
    BSPortalGraph* GetPortalGraph() const;
    void Detach(bool abFlag1, bool abFlag2);
    void ChangeProcessLevel(bool abHigh, bool abFlag);
    void AttachModels(bool abFlag);
    void RegisterCombinedObjectVisibility();
    BGSLocation* GetLocation();
    void AttachToWorld(NiNode* apRoot);

    enum CELL_STATE { CS_ATTACHED = 4, CS_DETACHING = 8 };

    char pad00[0x44];
    uint8_t cCellState;
    char pad45[0x80 - 0x45];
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
    bool HasAllCellsLoaded() const;
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;
    void AttachToWorld(NiNode* apRoot, uint32_t auiX, uint32_t auiY);
    void AttachAllLand3D();
};

class BGSTerrainManager
{
public:
    enum UPDATE_TYPE { UPDATE_FORCE = 2 };
    static void Show();
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& areType, bool abFlag);

    char pad00[0x10];
    void* pLODData;
};

class TESWorldSpace
{
public:
    void AttachPortalGraph();
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    TESObjectCELL* GetSkyCell();
    bool GetNoSky() const;

    char pad00[0x190];
    TESClimate* pClimate;
};

class Sky
{
public:
    enum SKY_MODE { SM_NONE = 0, SM_INTERIOR = 1, SM_SKYDOME_ONLY = 2, SM_FULL = 3 };
    void SetMode(SKY_MODE aeMode);
    void SetNoSky(bool abNoSky)
    {
        if (abNoSky)
            uiFlags |= 0x80;
        else
            uiFlags &= ~0x80;
    }

    char pad00[0x28];
    TESClimate* pCurrentClimate;
    char pad30[0x36c - 0x30];
    SKY_MODE eMode;
    char pad370[0x394 - 0x370];
    uint32_t uiFlags;
};

class ShadowSceneNode
{
public:
    void SetPortalGraph(BSPortalGraph* apGraph);
    void RemoveAllLights();

    char pad00[0x238];
    BSPortalGraph* pPortalGraph;
};

class PlayerCharacter
{
public:
    bool IsPipboyLightOn() const;
    void TogglePipboyLight();
    void ReAddLights();
};

class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* apCell);
};

class ModelLoader
{
public:
    bool IsFileQueuedForCell(TESObjectCELL* apCell, bool abFlag);
};

class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_LOW = 4 };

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
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool abFlag);
}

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

class TESWaterSystem
{
public:
    char pad00[0xbc];
    bool bUpdateWater;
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
    void LeaveInterior(const NiPoint3* apPos);
    BSGeometry* GetLandGeometry(const NiPoint3& arPos);
    void PurgeBufferedCells();
    void FUN_1400f7a90(TESWorldSpace* apWorldSpace, bool abFlag);
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abFlag, TESObjectCELL* apCell);
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag1, bool abFlag2);
    void HideLoadingMenu(BGSLocation* apLocation, bool abFlag1, float afTime, bool abFlag2);
    void InitDistantTextureBlending();
    void ActivateAllSubmergedReferencesIslands();
    void UpdateGridLights();

protected:
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    void UpdateEdgeCellVisibility();
    void HideUnneededLandPasses();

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
    Sky* pSky;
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
};

class QueuedCellAttachDetachGuard
{
public:
    QueuedCellAttachDetachGuard(GridCellArray* apArray) : pArray(apArray) { pArray->EnableQueuedCellAttachDetach(false); }
    ~QueuedCellAttachDetachGuard() { pArray->EnableQueuedCellAttachDetach(true); }
    GridCellArray* pArray;
};

extern ExteriorCellSingleton* DAT_1458d0a90;
extern ShadowSceneNode* DAT_146721b70;
extern PlayerCharacter* DAT_145aa4388;
extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadGame* DAT_145a73360;
extern ModelLoader* DAT_1458cee90;
extern ProcessLists* DAT_1458cee98;
extern IOManager* DAT_145fff088;
extern TES* DAT_145aa4288;
extern TESWaterSystem* DAT_1458d0ab0;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bPreemptivelyUnloadCells;
extern SettingT<INISettingCollection> iLargeIntRefCount;
extern bool DAT_1458d08b2;
extern bool DAT_146721c18;
extern NiPoint2 DAT_146721c04;
extern NiPoint2 DAT_146721c0c;
extern float DAT_146721bac;
extern float DAT_146721c14;
extern bool DAT_146721b24;

void TES::LeaveInterior(const NiPoint3* apPos)
{
    QueuedCellAttachDetachGuard QueuedGuard(pGridCellA);
    BSShaderManager::SetInterior(false);
    DAT_1458d0a90->pData->bExteriorLoaded = true;
    TESObjectCELL* pcell = pInteriorCell;
    if (pcell) {
        BSPortalGraph* pgraph = DAT_146721b70->pPortalGraph;
        if (pgraph == pcell->GetPortalGraph())
            DAT_146721b70->SetPortalGraph(0);
        if (DAT_145aa4388->IsPipboyLightOn())
            DAT_145aa4388->TogglePipboyLight();
        pcell->Detach(true, false);
        if (!IsInteriorBuffered(pcell))
            DAT_1458cf080->UnloadCell(pcell);
        else
            pcell->ChangeProcessLevel(true, false);
        pInteriorCell = 0;
        if (!DAT_145a73360->GetLoading()) {
            if (iSaveGridX != 0x7fffffff) {
                if (pGridCellA->HasAllCellsLoaded()) {
                    iCurrentGridX = iSaveGridX;
                    iCurrentGridY = iSaveGridY;
                    if (DAT_1458cf080) {
                        for (uint32_t x = 0; x < uGridsToLoad.uValue.u; ++x) {
                            for (uint32_t y = 0; y < uGridsToLoad.uValue.u; ++y) {
                                TESObjectCELL* pgridcell = pGridCellA->Get(x, y)->pCell;
                                if (pgridcell && pgridcell->cCellState == TESObjectCELL::CS_ATTACHED) {
                                    pGridCellA->AttachToWorld(pObjRoot, x, y);
                                    pgridcell->AttachModels(false);
                                    pgridcell->RegisterCombinedObjectVisibility();
                                }
                            }
                        }
                        BGSTerrainManager::Show();
                        if (pWorldSpace)
                            pWorldSpace->AttachPortalGraph();
                        NiUpdateData UpdateData;
                        pLODLandRoot->Update(UpdateData);
                    }
                } else {
                    iCurrentGridX = 0x7fffffff;
                    iCurrentGridY = 0x7fffffff;
                    iCurrentQueuedX = 0x7fffffff;
                    iCurrentQueuedY = 0x7fffffff;
                }
                iSaveGridX = 0x7fffffff;
                iSaveGridY = 0x7fffffff;
            } else if (!GetLandGeometry(*apPos)) {
                iCurrentGridX = 0x7fffffff;
                iCurrentGridY = 0x7fffffff;
                iCurrentQueuedX = 0x7fffffff;
                iCurrentQueuedY = 0x7fffffff;
            }
        }
        DAT_146721b70->RemoveAllLights();
    }

    bool bLoading = DAT_145a73360->GetLoading();
    if (bPreemptivelyUnloadCells.uValue.b && pcell && pcell->iRefCount > iLargeIntRefCount.uValue.i) {
        TESWorldSpace* pworld = pWorldSpace;
        PurgeBufferedCells();
        FUN_1400f7a90(pworld, true);
    }
    UpdateCurrentGridCell(*apPos, false, 0);
    if (pWorldSpace) {
        BGSTerrainManager* pmanager = pWorldSpace->GetTerrainManager(true);
        pmanager->Update(*apPos, BGSTerrainManager::UPDATE_FORCE, false);
    }
    DAT_145aa4388->ReAddLights();
    BGSTerrainManager::Show();
    TESObjectCELL* pcurrentcell = GetGridCellCell(iCurrentGridX, iCurrentGridY);
    if (DAT_1458cee90->IsFileQueuedForCell(pcurrentcell, true))
        ShowLoadingMenu(pcurrentcell->GetLocation(), false, false);
    if (pWorldSpace) {
        TESObjectCELL* pskycell = pWorldSpace->GetSkyCell();
        if (pskycell && pskycell->cCellState != TESObjectCELL::CS_DETACHING) {
            pskycell->AttachToWorld(pObjRoot);
            pskycell->AttachModels(false);
        }
    }
    if (!bLoading) {
        DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_LOW);
        DAT_1458cee98->ProcessInitPackageLocationsQueue();
        DAT_1458cee98->ProcessInitAnimPositionQueue();
        DAT_1458cee98->ProcessSyncPositionQueue();
        DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_LOW);
    }
    UpdateEdgeCellVisibility();
    pGridCellA->AttachAllLand3D();
    DAT_145aa4288->InitDistantTextureBlending();
    HideUnneededLandPasses();
    ActivateAllSubmergedReferencesIslands();
    UpdateGridLights();
    if (pSky->eMode != Sky::SM_NONE) {
        bool bNoSky = false;
        Sky::SKY_MODE eMode = Sky::SM_FULL;
        TESClimate* pclimate = 0;
        if (pWorldSpace) {
            bNoSky = pWorldSpace->GetNoSky();
            pclimate = pWorldSpace->pClimate;
            if (pclimate)
                eMode = bNoSky ? Sky::SM_INTERIOR : Sky::SM_SKYDOME_ONLY;
        }
        pSky->SetNoSky(bNoSky);
        pSky->pCurrentClimate = pclimate;
        pSky->SetMode(eMode);
    }
    if (bRunningCellTests || bRunningCellTests2)
        HideLoadingMenu(0, false, -1.0f, false);
    if (bAllowUnusedPurge)
        BSTextureDB::PurgeUnusedTextures(false);
    DAT_1458d0ab0->bUpdateWater = true;
    NiPoint2 kcenter((iCurrentGridX + 0.5f) * 4096.0f, (iCurrentGridY + 0.5f) * 4096.0f);
    DAT_1458d08b2 = false;
    DAT_146721c18 = false;
    DAT_146721c0c = kcenter;
    DAT_146721c04 = kcenter;
    DAT_146721c14 = DAT_146721bac;
    DAT_146721b24 = pWorldSpace && pWorldSpace->GetTerrainManager(false)->pLODData;
    if (!DAT_145a73360->GetLoading())
        DAT_1458d0af8->ForceUpdateAllObstacles();
}
}   // namespace f4m_1400f8250
