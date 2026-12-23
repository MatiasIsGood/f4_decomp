// src/f4staging/f4blk_1400f0000_5_f2_mnipoint2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1400f5d60
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace f4m_1400f5d60 {
#define NIPOINT2_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class TESForm;
class TESWorldSpace;
class BGSLocation;

// src: PC_PDB_2019 (TESObjectCELL: TESForm at 0, TESFullName at 0x20; the members used here)
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x140008880 (kept copy)
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? 0 : pWorldSpace; }
    // src: reasoned name (cell states 6 to 8: attach queued, attaching, attached)
    bool IsAttached() const { int iState = cCellState; return iState >= 6 && iState <= 8; }
    void GetDataXandY(int& arX, int& arY) const;
    bool IsRefListLocked();

    char pad00[0x40];               // TESForm, TESFullName, GrassCreateLock, GrassTaskLock
    unsigned short sCellFlags;      // 0x40
    unsigned short sCellGameFlags;  // 0x42
    unsigned char cCellState;       // 0x44
    char pad45[0xc8 - 0x45];
    TESWorldSpace* pWorldSpace;     // 0xc8
};

// src: PC_PDB_2019 (GridArray: virtual table; slot 2 KillAll, slot 3 SetCenter from the map)
class GridArray {
public:
    virtual ~GridArray();
    virtual void Unk_01();
    virtual void KillAll();
    virtual bool SetCenter(int aiX, int aiY);
};

// src: PC_PDB_2019
class GridCellArray : public GridArray {
public:
    bool HasPendingAttachDetach() const;
    void PerformQueuedCellAttachDetach(bool abAll);
};

// src: PC_PDB_2019 (LoadedRectUpdateDelay at 0xd4)
class BGSTerrainManager {
public:
    enum UPDATE_TYPE {};
    void Update(const NiPoint3& aViewPos, const UPDATE_TYPE& aeUpdateType, bool abExteriorPreload);

    char pad00[0xd4];
    unsigned int LoadedRectUpdateDelay;   // 0xd4
};

class TESWorldSpace {
public:
    BGSTerrainManager* GetTerrainManager(bool abAllowCreate);
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& arCoord) const;
};

// src: PC_PDB_2019 (LoadedAreaBound: NiRefObject at 0, bRecomputeBounds at 0x40)
class LoadedAreaBound {
public:
    char pad00[0x40];
    bool bRecomputeBounds;   // 0x40
};

namespace BSPrecomputedVisibility {
    // src: PC_PDB_2019 (bIsPaused at 0x104)
    class MultiCellVisibilityData {
    public:
        void Update(bool abImmediate);
        void Pause();
        void Resume();

        char pad00[0x104];
        bool bIsPaused;   // 0x104
    };
}

// src: PC_PDB_2019 (iIOManagerThreadID at 0x1420)
class IOManager {
public:
    void Pause();
    void Resume();

    char pad00[0x1420];
    unsigned int iIOManagerThreadID;   // 0x1420
};

// src: PC_PDB_2019 (iGlobalFlags at 0x360)
class BGSSaveLoadGame {
public:
    char pad00[0x360];
    unsigned int iGlobalFlags;   // 0x360
};

class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char aeType, unsigned int auiIndex);
    void UnloadCell(TESObjectCELL* apCell);
};

class ExteriorCellLoader {
public:
    void PostProcessCompletedTasks();
    unsigned int TryCancelTasks();
    void WaitForTasks();
};

class BGSDynamicPersistenceManager {
public:
    void Pause();
    void Resume();
};

class BGSGrassManager {
public:
    void RemoveCellGrass(TESObjectCELL& arCell);
};

// src: reasoned layout (the singleton's first member is tested before the grass pass)
class ExteriorCellSingleton {
public:
    void* pFirst;
};

namespace BSTextureDB {
    void PurgeUnusedTextures(bool abFullFlush);
}

enum MODEL_COUNT_TYPE {};

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the heap block, then the count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
};

extern bool DAT_1436d4858;
extern unsigned int DAT_1436d4870;
extern unsigned int DAT_1436d9b50;
extern bool DAT_1436d48b8;
extern unsigned int DAT_1436d4888;
extern float DAT_1458d0924;
extern float DAT_146721c08;
extern float DAT_145c08fdc;

extern const float DAT_142c48d60;   // 1.0f, the floor's step of one (a shared float constant)

// Rounds down to a whole number.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (afValue - fResult >= 0.0f)
        return fResult;
    return fResult - DAT_142c48d60;
}

extern bool DAT_1458d08b1;                                    // bQueuedGridShift
extern NiPoint3 DAT_1458d0920;                                // QueuedGridShiftPosition
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;   // pinstanceS
extern BGSSaveLoadGame* DAT_145a73360;                        // the save-load game singleton
extern bool DAT_1458d08b2;
extern bool DAT_14384dccc;
extern NiPoint2 DAT_146721c04;
extern NiPoint2 DAT_146721c0c;
extern NiPoint2 DAT_145c08fd8;
extern float DAT_146721bac;
extern float DAT_146721c14;
extern bool DAT_146721c18;
extern ExteriorCellLoader* DAT_1459d66b0;
extern TESDataHandler* DAT_1458cf080;                         // pinstanceS
extern BGSDynamicPersistenceManager* DAT_1458d0888;           // pInstanceS
extern ExteriorCellSingleton* DAT_1458d0a90;                  // pInstanceS
extern int DAT_1458d4710;
extern BGSGrassManager* DAT_1458d0a98;                        // pinstanceS
extern IOManager* DAT_145fff088;
extern BSTArray<TESObjectCELL*, BSTArrayHeapAllocator> DAT_1458d0908;   // PreloadedExtCellA

// src: PC_PDB_2019 0x140104a90 (kept copy)
template <class T, class Allocator, class Key>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const Key& arItem)
{
    unsigned int uiFound = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size && uiFound == 0xFFFFFFFF; ++i) {
        // Q14: a sign-extended index gives the game's pointer walk in the inlined copy (an unsigned index keeps [base + i*8])
        if (static_cast<T*>(arArray.data)[(int)i] == arItem)
            uiFound = i;
    }
    if (uiFound != 0xFFFFFFFF) {
        unsigned int uiTail = arArray.size - uiFound - 1;
        unsigned int uiMove = uiTail < 1 ? uiTail : 1;
        arArray.MoveItems(arArray.data, uiFound, arArray.size - uiMove, uiMove, sizeof(T));
        --arArray.size;
    }
    return uiFound != 0xFFFFFFFF;
}

// src: PC_PDB_2019 (TES, 0x138 bytes)
class TES {
public:
    void HandleQueuedLoadedAreaShift();
    bool IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued);
    void InitGridCells(const NiPoint3& arPos, bool abFullReload);
    void ClearOldestBufferedExterior(bool abDownToQueued);
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
    void ShowLoadingMenu(BGSLocation* apLoadLocation, bool abLoadingToInterior, bool abSimpleView);
    bool AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiX, int aiY);
    void FUN_1400f7a90(TESForm* apWorldSpace, bool abFlag);
protected:
    void GridArrayLoad();
    void UpdateEdgeCellVisibility();
    void HideUnneededLandPasses();
public:

    void* pEventSinks[2];               // BSTEventSink<StreamOpenedEvent>, BSTEventSink<PositionPlayerEvent>
    void* pGridDistantA;                // 0x10
    GridCellArray* pGridCellA;          // 0x18
    void* pObjRoot;                     // 0x20
    void* pLODLandRoot;                 // 0x28
    void* pObjLODWaterRoot;             // 0x30
    void* pObjLight;                    // 0x38
    void* pObjFog;                      // 0x40
    int iCurrentGridX;                  // 0x48
    int iCurrentGridY;                  // 0x4c
    int iCurrentQueuedX;                // 0x50
    int iCurrentQueuedY;                // 0x54
    TESObjectCELL* pInteriorCell;       // 0x58
    TESObjectCELL** pInteriorBuffer;    // 0x60
    TESObjectCELL** pExteriorBuffer;    // 0x68
    unsigned int iTempInteriorBufferSize;   // 0x70
    unsigned int iTempExteriorBufferSize;   // 0x74
    int iSaveGridX;                     // 0x78
    int iSaveGridY;                     // 0x7c
    char pad80[0xca - 0x80];
    bool bAllowUnusedPurge;             // 0xca
    float fCell_delta_x;                // 0xcc
    float fCell_delta_y;                // 0xd0
    TESWorldSpace* pWorldSpace;         // 0xd8
    char padE0[0x130 - 0xe0];
    LoadedAreaBound* spLoadedAreaBound; // 0x130 NiPointer<LoadedAreaBound>
};
extern TES* DAT_145aa4288;

 // Is a cell inside a square of cells.
static inline bool SquareContains(int aiMinX, int aiMinY, int aiSize, int aiX, int aiY)
{
    return aiX >= aiMinX && aiX < aiMinX + aiSize && aiY >= aiMinY && aiY < aiMinY + aiSize;
}

 // src: PC_PDB_2019 0x1400f5d60
void TES::HandleQueuedLoadedAreaShift()
{
    if (DAT_1458d08b1 || pGridCellA->HasPendingAttachDetach())
        DAT_1458d0aa8->Pause();
    if (pGridCellA->HasPendingAttachDetach())
        pGridCellA->PerformQueuedCellAttachDetach(false);
    else
        ClearOldestBufferedExterior(true);
    if (DAT_1458d08b1) {
        bool bLoading = static_cast<bool>((DAT_145a73360->iGlobalFlags >> 1) & 1);
        pGridCellA->PerformQueuedCellAttachDetach(true);
        if (iCurrentGridX == 0x7fffffff || iCurrentGridY == 0x7fffffff) {
            float fOne = DAT_142c48d60;
            {
                float fValue = DAT_1458d0920.x;
                float fTrunc = (float)(int)fValue;
                if (!(fValue - fTrunc >= 0.0f))
                    fTrunc -= fOne;
                iCurrentGridX = (int)fTrunc >> 12;
            }
            {
                float fValue = DAT_1458d0924;
                float fTrunc = (float)(int)fValue;
                if (!(fValue - fTrunc >= 0.0f))
                    fTrunc -= fOne;
                iCurrentGridY = (int)fTrunc >> 12;
            }
            iCurrentQueuedX = iCurrentGridX;
            iCurrentQueuedY = iCurrentGridY;
            BGSLocation* pLocation = 0;
            if (pWorldSpace)
                pLocation = pWorldSpace->GetLocationForWorldCoord(DAT_1458d0920);
            ShowLoadingMenu(pLocation, false, false);
            DAT_1458d0888->Pause();
            IOManager* pIOManager = DAT_145fff088;
            bool bIOPaused;
            if (GetCurrentThreadId() != pIOManager->iIOManagerThreadID) {
                pIOManager->Pause();
                bIOPaused = true;
            } else {
                bIOPaused = false;
            }
            InitGridCells(DAT_1458d0920, false);
            if (bIOPaused)
                DAT_145fff088->Resume();
            DAT_1458d0888->Resume();
        } else {
            DAT_14384dccc = false;
            int iX = (int)FloorFloat(DAT_1458d0920.x) >> 12;
            int iY = (int)FloorFloat(DAT_1458d0924) >> 12;
            if (bLoading && static_cast<bool>((DAT_145a73360->iGlobalFlags >> 5) & 1)) {
                iX = iCurrentGridX;
                iY = iCurrentGridY;
            }
            iCurrentQueuedX = iX;
            iCurrentQueuedY = iY;
            int iDeltaX = iX - iCurrentGridX;
            iCurrentGridX = iX;
            int iDeltaY = iY - iCurrentGridY;
            iCurrentGridY = iY;
            DAT_146721c04 = DAT_146721c0c;
            DAT_146721c0c = NiPoint2((float(iCurrentGridX) + 0.5f) * 4096.0f, (float(iCurrentGridY) + 0.5f) * 4096.0f);
            if ((DAT_146721c04.x == DAT_145c08fd8.x && DAT_146721c08 == DAT_145c08fdc) || abs(iDeltaX) > 1 || abs(iDeltaY) > 1)
                DAT_146721c04 = DAT_146721c0c;
            DAT_1458d08b2 = true;
            DAT_146721c14 = DAT_146721bac;
            DAT_146721c18 = true;
            HideUnneededLandPasses();
            if (!pInteriorCell) {
                DAT_1459d66b0->PostProcessCompletedTasks();
                if (DAT_1459d66b0->TryCancelTasks())
                    DAT_1459d66b0->WaitForTasks();
            }
            if (!pInteriorCell || bLoading) {
                if (DAT_1436d4858) {
                    unsigned int uiUnloaded = 0;
                    for (unsigned int i = 0; i < DAT_1436d4870; ++i) {
                        if (pInteriorBuffer[i] && (!pInteriorCell || pInteriorBuffer[i] != pInteriorCell) &&
                            !pInteriorBuffer[i]->IsRefListLocked()) {
                            DAT_1458cf080->UnloadCell(pInteriorBuffer[i]);
                            ++uiUnloaded;
                            pInteriorBuffer[i] = 0;
                        }
                    }
                    if (uiUnloaded && bAllowUnusedPurge)
                        BSTextureDB::PurgeUnusedTextures(false);
                }
                if (!pWorldSpace)
                    FUN_1400f7a90(DAT_1458cf080->GetFormOfTypeAtIndex(0x4a, 0), true);
                pGridCellA->SetCenter(iX, iY);
                bool bPersistencePaused = false;
                if (!AllCellsInGridLoaded(pWorldSpace, iCurrentGridX, iCurrentGridY)) {
                    bPersistencePaused = true;
                    DAT_1458d0888->Pause();
                }
                if (abs(iDeltaX) > 1 || abs(iDeltaY) > 1)
                    InitModelsToLoad(MODEL_COUNT_TYPE(0));
                GridArrayLoad();
                if (DAT_1458d0a90->pFirst) {
                    int iOldY = iCurrentGridY - iDeltaY;
                    int iOldX = iCurrentGridX - iDeltaX;
                    int iRadius = DAT_1458d4710;
                    for (int iCellY = iOldY - iRadius; iCellY <= iRadius + iOldY; ++iCellY) {
                        for (int iCellX = iOldX - iRadius; iCellX <= iRadius + iOldX; ++iCellX) {
                            if (abs(iCellY - iCurrentGridY) > iRadius || abs(iCellX - iCurrentGridX) > iRadius) {
                                TESObjectCELL* pCell = GetGridCellCell(iCellX, iCellY);
                                if (pCell)
                                    DAT_1458d0a98->RemoveCellGrass(*pCell);
                            }
                        }
                    }
                }
                UpdateEdgeCellVisibility();
                if (bPersistencePaused)
                    DAT_1458d0888->Resume();
            }
            if (bAllowUnusedPurge)
                BSTextureDB::PurgeUnusedTextures(false);
            if (!pInteriorCell && pWorldSpace && !bLoading) {
                pWorldSpace->GetTerrainManager(false)->LoadedRectUpdateDelay = 0xFFFFFFFF;
                pWorldSpace->GetTerrainManager(false)->Update(DAT_1458d0920, BGSTerrainManager::UPDATE_TYPE(3), false);
            }
            DAT_14384dccc = true;
        }
        DAT_1458d0aa8->Update(bLoading);
        if (spLoadedAreaBound)
            spLoadedAreaBound->bRecomputeBounds = true;
        DAT_1458d08b1 = false;
    }
    // Q14: is the cell part of the current or the queued loaded area; the game has this test inline in the loop below
    auto IsCellInLoadedArea = [](TESObjectCELL* apCell) -> bool {
        TES* pTES = DAT_145aa4288;
        if (pTES->pInteriorCell)
            return apCell == pTES->pInteriorCell;
        TESWorldSpace* pWorldSpace = DAT_145aa4288->pWorldSpace;
        if (pWorldSpace == apCell->GetWorldSpace()) {
             int iX, iY;
            apCell->GetDataXandY(iX, iY);
            const int iHalf = DAT_1436d9b50 >> 1;
            if (SquareContains(pTES->iCurrentGridX - iHalf, pTES->iCurrentGridY - iHalf, DAT_1436d9b50, iX, iY))
                return true;
            if (SquareContains(pTES->iCurrentQueuedX - iHalf, pTES->iCurrentQueuedY - iHalf, DAT_1436d9b50, iX, iY))
                return true;
         }
        return false;
    };
    if (DAT_1436d48b8) {
        for (unsigned int i = 0; i < DAT_1436d4888; ++i) {
            TESObjectCELL* pCell = pExteriorBuffer[i];
            if (pCell && !IsCellInLoadedArea(pCell) && !pCell->IsAttached()) {
                for (; i < DAT_1436d4888 - 1; ++i)
                    pExteriorBuffer[i] = pExteriorBuffer[i + 1];
                pExteriorBuffer[DAT_1436d4888 - 1] = 0;
                DAT_1458cf080->UnloadCell(pCell);
                RemoveFirstEqualFast(DAT_1458d0908, pCell);
                i = DAT_1436d4888;
            }
        }
    }
    if (!DAT_1458d08b1 && DAT_1458d0aa8->bIsPaused && !pGridCellA->HasPendingAttachDetach()) {
        DAT_1458d0aa8->Resume();
        if (pWorldSpace)
            pWorldSpace->GetTerrainManager(false)->LoadedRectUpdateDelay = 3;
    }
}
}   // namespace f4m_1400f5d60
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
