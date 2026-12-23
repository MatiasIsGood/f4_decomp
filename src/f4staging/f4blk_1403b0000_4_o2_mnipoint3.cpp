// src/f4staging/f4blk_1403b0000_4_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x1403b4d90
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403b4d90 {
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class ExtraDataList;
class bhkWorld;
struct LOADED_CELL_DATA;
struct NavMeshArray;
class TESObjectLAND;
class BGSLightingTemplate;

template <unsigned int T_BITS, unsigned int T_AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ExtraDataList {
public:
    bhkWorld* GetbhkWorld() const;
};

class TESWorldSpace {
public:
    float GetDefaultWaterHeight();
};

class ExteriorCellSingleton {
public:
    bhkWorld* pWorld;
};

extern ExteriorCellSingleton* DAT_1458d0a90;

struct GridCell {
    TESObjectCELL* pCell;
};

class GridCellArray {
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiGridSize;
};

class TES {
public:
    TESObjectCELL* GetSkyCell() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    GridCellArray* pGridCellArray;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TESObjectCELL* pInteriorCell;
};

extern TES* DAT_145aa4288;

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool HasWater() const { return (sCellFlags >> 1) & 1; }
    bhkWorld* GetPhysicsWorld() const {
        return IsInterior() ? spExtraList->GetbhkWorld() : DAT_1458d0a90->pWorld;
    }

    bool GetWaterHeight(
        const NiPoint3& arPos,
        float& arHeight,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterRef);

private:
    bool GetWaterHeightForLoadedData(
        LOADED_CELL_DATA* apLoadedData,
        bhkWorld* apWorld,
        const NiPoint3& arPos,
        float& arHeight,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterRef) const;

public:

    void* pFullNameVtbl;
    BSFixedString cFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArrayHeapAllocator kReferencesAlloc;
    BSTArrayBase kReferencesBase;
    void* spAutoWater;
    uint64_t WaterSet[6];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    unsigned int RootVisibilityCellID;
    unsigned short usVisCalcDate;
    unsigned short usPreCombineDate;
};

struct WaterHeightCellFunctor {
    TESObjectCELL* pThis;
    bool* pHitWater;
    const NiPoint3* pStartingPos;
    float* pHeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >** pOutWaterRef;
};

// Lambda operator() <lambda_9d229b4f7325ee38c0398078a47c0bd9>::operator()(TESObjectCELL*)
int FUN_1403c8550(WaterHeightCellFunctor* apFunctor, TESObjectCELL* apCell);

// src: PC_PDB_2019 0x1403b4d90
bool TESObjectCELL::GetWaterHeight(
    const NiPoint3& arPos,
    float& arHeight,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterRef)
{
    NiPoint3 startingPos(arPos.x, arPos.y, arPos.z);

    if (IsInterior() && !HasWater()) {
        arHeight = -FLT_MAX;
        return false;
    }

    float fHeight = -FLT_MAX;
    if (HasWater() && !IsInterior()) {
        if (!(fWaterHeight >= 2147483648.0f)) {
            fHeight = fWaterHeight;
        } else if (pWorldSpace) {
            fHeight = pWorldSpace->GetDefaultWaterHeight();
        }
    }
    arHeight = fHeight;

    bool bhitWater = false;
    if (pLoadedData) {
        bhitWater = GetWaterHeightForLoadedData(pLoadedData, GetPhysicsWorld(), startingPos, arHeight, aphOutWaterRef);
    }

    if (!bhitWater) {
        WaterHeightCellFunctor kFunctor;
        kFunctor.pThis = this;
        kFunctor.pHitWater = &bhitWater;
        kFunctor.pStartingPos = &startingPos;
        kFunctor.pHeight = &arHeight;
        kFunctor.pOutWaterRef = &aphOutWaterRef;

        TES* pTES = DAT_145aa4288;
        TESObjectCELL* pInterior = pTES->pInteriorCell;
        if (pInterior) {
            if (pInterior != this && pInterior->pLoadedData) {
                bhitWater = GetWaterHeightForLoadedData(
                    pInterior->pLoadedData,
                    pInterior->GetPhysicsWorld(),
                    startingPos,
                    arHeight,
                    aphOutWaterRef);
            }
        } else {
            GridCellArray* pGrid = pTES->pGridCellArray;
            int eResult = 1;
            for (uint32_t x = 0; x < pGrid->uiGridSize && eResult == 1; ++x) {
                for (uint32_t y = 0; y < pGrid->uiGridSize && eResult == 1; ++y) {
                    TESObjectCELL* pCell = pGrid->Get(x, y)->pCell;
                    if (pCell && pCell->cCellState == 8) {
                        if (pCell != this && pCell->pLoadedData) {
                            bhitWater = GetWaterHeightForLoadedData(
                                pCell->pLoadedData,
                                pCell->GetPhysicsWorld(),
                                startingPos,
                                arHeight,
                                aphOutWaterRef);
                        }
                        eResult = bhitWater ? 0 : 1;
                    }
                }
            }
            if (eResult == 1) {
                TESObjectCELL* pSkyCell = pTES->GetSkyCell();
                if (pSkyCell && pSkyCell->cCellState == 8) {
                    FUN_1403c8550(&kFunctor, pSkyCell);
                }
            }
        }
    }

    return bhitWater;
}
}   // namespace f4m_1403b4d90
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
