// src/f4staging/f4blk_1400f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1400fb020
namespace f4m_1400fb020 {
class TESObjectCELL;
class TESWorldSpace;
struct GridCell;

// src: PC_PDB_2019 (GridCellArray)
class GridCellArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
    bool GetAttached(unsigned int auiX, unsigned int auiY) const;
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESObjectCELL* LoadCell(int aiX, int aiY);
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    TESObjectCELL* GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace* apWorldSpace, bool abLoad);
};

extern TESDataHandler* DAT_1458cf080;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

// src: PC_PDB_2019 (MODEL_COUNT_TYPE)
enum MODEL_COUNT_TYPE
{
    MODEL_COUNT_ATTACHED,
    MODEL_COUNT_GRID
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);

    char pad00[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x28];
    int iCurrentGridX;
    int iCurrentGridY;
    char pad50[0x88];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 0x1400fb020
void TES::InitModelsToLoad(MODEL_COUNT_TYPE aeType)
{
    short sGridSize = static_cast<short>(uGridsToLoad.uValue.u);
    short sStartX = static_cast<short>(iCurrentGridX) - static_cast<short>(uGridsToLoad.uValue.u >> 1);
    short sStartY = static_cast<short>(iCurrentGridY) - static_cast<short>(uGridsToLoad.uValue.u >> 1);
    for (short sX = 0; sX < sGridSize; ++sX)
    {
        for (short sY = 0; sY < sGridSize; ++sY)
        {
            switch (aeType)
            {
            case MODEL_COUNT_ATTACHED:
                if (pGridCellA->GetAttached(sX, sY))
                    continue;
                break;
            case MODEL_COUNT_GRID:
                if (pGridCellA->Get(sX, sY))
                    continue;
                break;
            }
            if (pWorldSpace && !pWorldSpace->LoadCell(sStartX + sX, sStartY + sY))
                DAT_1458cf080->GetCellFromCellCoord(sStartX + sX, sStartY + sY, pWorldSpace, true);
        }
    }
}
}   // namespace f4m_1400fb020

// @f4 0x1400fb180
namespace f4m_1400fb180 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct BGSLocation;
struct BSFixedString { char data[16]; };
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_UPDATE = 0, UI_MESSAGE_TYPE_SHOW = 1 };
struct LoadingEvent { unsigned char flag; };

extern bool DAT_1458d08b3;                       // TES::bLoadingMenuOpen
extern bool DAT_1458d08c0;                       // TES::bLoadingMenuDisabled
extern bool DAT_145a54482;                       // BGSTerrainManager::bLoadScreen
extern bool DAT_1465422a1;                       // ImmediateTextureLoads
extern void* DAT_1458d0898;                      // UI instance
extern void* DAT_1458d0ac8;                      // UIMessageQueue instance
extern void* DAT_1458d0ae0;                      // SubtitleManager instance
extern void* DAT_1467220e8;                      // ImageSpaceManager instance

extern "C" void FUN_140654a10(void* apSky);
extern "C" void FUN_141b268c0();
extern "C" void FUN_1412b3310(void* apManager);
extern "C" void FUN_142043f30(void* apUI);
extern "C" void FUN_1412b9410(bool aFade, bool aImmediate, float aTime, bool aSkip, float aDelay, void* apDone, bool aHold, unsigned int aFlags);
extern "C" BSFixedString const& FUN_14204b6d0();
extern "C" void FUN_14204cb90(void* apQueue, BSFixedString const& arText, UI_MESSAGE_TYPE aType);
extern "C" void FUN_142042430(void* apUI);
extern "C" void FUN_140cbcea0(bool aLoading);
extern "C" void FUN_1427daa90(void* apManager, void* apData);
extern "C" void FUN_140d0cdc0();
extern "C" void* FUN_140100e90();
extern "C" void FUN_14010af40(void* apSource, LoadingEvent const& arEvent);
extern "C" BSFixedString const& FUN_14204b790();
extern "C" void FUN_1412b9b70(UI_MESSAGE_TYPE aType, BSFixedString const& arText, BGSLocation* apLocation, bool aInterior);

class TES {
    unsigned char before[0x98];
public:
    void* pSky;                                  // 0x98
private:
    unsigned char between[0x25];
public:
    bool bRunningCellTests;                      // 0xc5
    bool bRunningCellTests2;                     // 0xc6
private:
    unsigned char after[0x139];
public:
    // src: PC_PDB_2019 0x1400fb180
    void ShowLoadingMenu(BGSLocation* apLoadLocation, bool aLoadingToInterior, bool aSimpleView);
};

extern TES* DAT_145aa4288;                       // tes

struct TagScope {
    unsigned int saved;
    TagScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x42; }
    ~TagScope() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x1400fb180
void TES::ShowLoadingMenu(BGSLocation* apLoadLocation, bool aLoadingToInterior, bool aSimpleView)
{
    if (!DAT_1458d08b3) {
        if (!DAT_1458d08c0) {
            TES* tes = DAT_145aa4288;
            if (!tes || (!tes->bRunningCellTests && !tes->bRunningCellTests2)) {
                DAT_145a54482 = true;
                if (tes && tes->pSky)
                    FUN_140654a10(tes->pSky);
                FUN_141b268c0();
                FUN_1412b3310(DAT_1458d0ae0);
                {
                    TagScope scope;
                    FUN_142043f30(DAT_1458d0898);
                    FUN_1412b9410(false, true, 0.0f, true, 0.0f, nullptr, true, 0);
                    void* queue = DAT_1458d0ac8;
                    BSFixedString const& loadingText = FUN_14204b6d0();
                    FUN_14204cb90(queue, loadingText, UI_MESSAGE_TYPE_SHOW);
                }
                FUN_142042430(DAT_1458d0898);
                FUN_140cbcea0(true);
                DAT_1458d08b3 = true;
                DAT_1465422a1 = true;
                FUN_1427daa90(DAT_1467220e8, nullptr);
                FUN_140d0cdc0();
            }
        } else {
            int savedTag = DAT_146a8c9c0;
            DAT_146a8c9c0 = 0x42;
            FUN_142043f30(DAT_1458d0898);
            DAT_146a8c9c0 = savedTag;
        }
    }

    LoadingEvent event;
    event.flag = true;
    FUN_14010af40(FUN_140100e90(), event);
    if (!aSimpleView) {
        BSFixedString const& text = FUN_14204b790();
        FUN_1412b9b70(UI_MESSAGE_TYPE_UPDATE, text, apLoadLocation, aLoadingToInterior);
    }
}
}   // namespace f4m_1400fb180

// @f4 0x1400fb770
namespace f4m_1400fb770 {
class TES;
class TESObjectCELL;
class TESWorldSpace;
class NiNode;
class NiAVObject;

struct GridCell {
    TESObjectCELL* pCell;  // 0x00
};

class GridCellArray {
public:
    GridCell* Get(unsigned int x, unsigned int y) const;
};

class TESObjectCELL {
public:
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    void* unk28;      // 0x28
    void* unk30;      // 0x30
    void* unk38;      // 0x38
    uint32_t unk40;   // 0x40
    uint8_t unk44;    // 0x44
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

class NiUpdateData {
public:
    float fTime;       // 0x00
    uint32_t unk04;    // 0x04
    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t unk10;    // 0x10
    uint32_t unk14;    // 0x14
    uint32_t uiFlags;  // 0x18
};

class NiAVObject {
public:
    void Update(NiUpdateData& updateData);
};

class NiNode : public NiAVObject {
};

struct SetCullMarkersMultiBoundFunctor {
    TESObjectCELL* pCell;  // 0x00
    bool abDohide;         // 0x08
};

extern "C" {
extern void* DAT_1458cf080;
extern unsigned int DAT_1436d9b50;
extern class TES* DAT_145aa4288;
extern TESObjectCELL* DAT_1459d6ef0;
extern void FUN_140104310(TESObjectCELL* pCell, SetCullMarkersMultiBoundFunctor* pFunctor);
extern void FUN_140101000(TESObjectCELL* pCell, bool abDohide);
}

class TES {
public:
    void CullMarkers(bool abDohide);

    void* unk00;                             // 0x00
    void* unk08;                             // 0x08
    void* pGridDistantA;                     // 0x10
    GridCellArray* pGridCellA;               // 0x18
    NiNode* pObjRoot;                        // 0x20
    void* pLODLandRoot;                      // 0x28
    void* pObjLODWaterRoot;                  // 0x30
    void* pObjLight;                         // 0x38
    void* pObjFog;                           // 0x40
    int iCurrentGridX;                       // 0x48
    int iCurrentGridY;                       // 0x4C
    int iCurrentQueuedX;                     // 0x50
    int iCurrentQueuedY;                     // 0x54
    TESObjectCELL* pInteriorCell;            // 0x58
    TESObjectCELL** pInteriorBuffer;         // 0x60
    TESObjectCELL** pExteriorBuffer;         // 0x68
    unsigned int iTempInteriorBufferSize;    // 0x70
    unsigned int iTempExteriorBufferSize;    // 0x74
    int iSaveGridX;                          // 0x78
    int iSaveGridY;                          // 0x7C
    void* pfnTACCallbackFunc;                // 0x80
    void* pTACCallbackData;                  // 0x88
    void* pTACRegionFilter;                  // 0x90
    void* pSky;                              // 0x98
    uint64_t listActiveImageSpaceModifiers0; // 0xA0
    uint64_t listActiveImageSpaceModifiers1; // 0xA8
    unsigned int iTotalToLoad;               // 0xB0
    unsigned int iLoaded;                    // 0xB4
    uint64_t CellCaptureStartTime;           // 0xB8
    bool bDisablePercentageUpdate;           // 0xC0
    bool bShowLANDborders;                   // 0xC1
    bool bFadeWhenLoading;                   // 0xC2
    bool bForceUpdateMultiBoundExterior;     // 0xC3
    bool bCollisionBoxes;                    // 0xC4
    bool bRunningCellTests;                  // 0xC5
    bool bRunningCellTests2;                 // 0xC6
    bool bRunningGraphicsTests;              // 0xC7
    bool bRunningCellListGraphicsTests;      // 0xC8
    bool bRunningSubmergedObjectTest;        // 0xC9
    bool bAllowUnusedPurge;                  // 0xCA
    float fCell_delta_x;                     // 0xCC
    float fCell_delta_y;                     // 0xD0
    uint32_t unkD4;                          // 0xD4
    TESWorldSpace* pWorldSpace;              // 0xD8
};

// src: PC_PDB_2019 0x1400fb770
void TES::CullMarkers(bool abDohide)
{
    if (!DAT_1458cf080)
        return;

    for (unsigned int i = 0; i < DAT_1436d9b50; ++i) {
        for (unsigned int j = 0; j < DAT_1436d9b50; ++j) {
            TESObjectCELL* pCell = pGridCellA->Get(i, j)->pCell;
            if (pCell && pCell->unk44 == 8)
                FUN_140101000(pCell, abDohide);
        }
    }

    if (DAT_145aa4288->pInteriorCell)
        FUN_140101000(DAT_145aa4288->pInteriorCell, abDohide);

    if (DAT_145aa4288->pWorldSpace) {
        TESObjectCELL* pSkyCell = DAT_145aa4288->pWorldSpace->GetSkyCell();
        if (pSkyCell)
            FUN_140101000(pSkyCell, abDohide);
    }

    NiUpdateData updateData;
    updateData.fTime = 0.0f;
    updateData.unk08 = 0;
    updateData.unk0c = 0;
    updateData.unk10 = 0;
    updateData.unk14 = 0;
    updateData.uiFlags = 0;
    pObjRoot->Update(updateData);
}
}   // namespace f4m_1400fb770

// @f4 0x1400fb880
namespace f4m_1400fb880 {
// src: PC_PDB_2019 0x1400fb880

class TES;
class TESObjectCELL;
class TESWorldSpace;
class NiNode;
class NiAVObject;

struct GridCell {
    TESObjectCELL* pCell;  // 0x00
};

class GridCellArray {
public:
    GridCell* Get(unsigned int x, unsigned int y) const;
};

class TESObjectCELL {
public:
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    void* unk28;      // 0x28
    void* unk30;      // 0x30
    void* unk38;      // 0x38
    uint32_t unk40;   // 0x40
    uint8_t unk44;    // 0x44
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

class NiUpdateData {
public:
    float fTime;       // 0x00
    uint32_t unk04;    // 0x04
    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t unk10;    // 0x10
    uint32_t unk14;    // 0x14
    uint32_t uiFlags;  // 0x18
};

class NiAVObject {
public:
    void Update(NiUpdateData& updateData);
};

class NiNode : public NiAVObject {
};

struct SetCullMarkersMultiBoundFunctor {
    TESObjectCELL* pCell;  // 0x00
    bool abDohide;         // 0x08
};

extern "C" {
extern void* DAT_1458cf080;
extern unsigned int DAT_1436d9b50;
extern class TES* DAT_145aa4288;
extern TESObjectCELL* DAT_1459d6ef0;
extern void FUN_140104310(TESObjectCELL* pCell, SetCullMarkersMultiBoundFunctor* pFunctor);
}

class TES {
public:
    void CullMultibounds(bool abDohide);

    void* unk00;                             // 0x00
    void* unk08;                             // 0x08
    void* pGridDistantA;                     // 0x10
    GridCellArray* pGridCellA;               // 0x18
    NiNode* pObjRoot;                        // 0x20
    void* pLODLandRoot;                      // 0x28
    void* pObjLODWaterRoot;                  // 0x30
    void* pObjLight;                         // 0x38
    void* pObjFog;                           // 0x40
    int iCurrentGridX;                       // 0x48
    int iCurrentGridY;                       // 0x4C
    int iCurrentQueuedX;                     // 0x50
    int iCurrentQueuedY;                     // 0x54
    TESObjectCELL* pInteriorCell;            // 0x58
    TESObjectCELL** pInteriorBuffer;         // 0x60
    TESObjectCELL** pExteriorBuffer;         // 0x68
    unsigned int iTempInteriorBufferSize;    // 0x70
    unsigned int iTempExteriorBufferSize;    // 0x74
    int iSaveGridX;                          // 0x78
    int iSaveGridY;                          // 0x7C
    void* pfnTACCallbackFunc;                // 0x80
    void* pTACCallbackData;                  // 0x88
    void* pTACRegionFilter;                  // 0x90
    void* pSky;                              // 0x98
    uint64_t listActiveImageSpaceModifiers0; // 0xA0
    uint64_t listActiveImageSpaceModifiers1; // 0xA8
    unsigned int iTotalToLoad;               // 0xB0
    unsigned int iLoaded;                    // 0xB4
    uint64_t CellCaptureStartTime;           // 0xB8
    bool bDisablePercentageUpdate;           // 0xC0
    bool bShowLANDborders;                   // 0xC1
    bool bFadeWhenLoading;                   // 0xC2
    bool bForceUpdateMultiBoundExterior;     // 0xC3
    bool bCollisionBoxes;                    // 0xC4
    bool bRunningCellTests;                  // 0xC5
    bool bRunningCellTests2;                 // 0xC6
    bool bRunningGraphicsTests;              // 0xC7
    bool bRunningCellListGraphicsTests;      // 0xC8
    bool bRunningSubmergedObjectTest;        // 0xC9
    bool bAllowUnusedPurge;                  // 0xCA
    float fCell_delta_x;                     // 0xCC
    float fCell_delta_y;                     // 0xD0
    uint32_t unkD4;                          // 0xD4
    TESWorldSpace* pWorldSpace;              // 0xD8
};

// src: PC_PDB_2019 0x1400fb880
void TES::CullMultibounds(bool abDohide)
{
    if (!DAT_1458cf080)
        return;

    for (unsigned int i = 0; i < DAT_1436d9b50; ++i) {
        for (unsigned int j = 0; j < DAT_1436d9b50; ++j) {
            TESObjectCELL* pCell = pGridCellA->Get(i, j)->pCell;
            if (pCell && pCell->unk44 == 8) {
                SetCullMarkersMultiBoundFunctor kFunctor;
                kFunctor.pCell = DAT_1459d6ef0;
                kFunctor.abDohide = abDohide;
                FUN_140104310(pCell, &kFunctor);
            }
        }
    }

    if (DAT_145aa4288->pInteriorCell) {
        SetCullMarkersMultiBoundFunctor kFunctor;
        kFunctor.pCell = DAT_1459d6ef0;
        kFunctor.abDohide = abDohide;
        FUN_140104310(DAT_145aa4288->pInteriorCell, &kFunctor);
    }

    if (DAT_145aa4288->pWorldSpace) {
        TESObjectCELL* pSkyCell = DAT_145aa4288->pWorldSpace->GetSkyCell();
        if (pSkyCell) {
            SetCullMarkersMultiBoundFunctor kFunctor;
            kFunctor.pCell = DAT_1459d6ef0;
            kFunctor.abDohide = abDohide;
            FUN_140104310(pSkyCell, &kFunctor);
        }
    }

    NiUpdateData updateData;
    updateData.fTime = 0.0f;
    updateData.unk08 = 0;
    updateData.unk0c = 0;
    updateData.unk10 = 0;
    updateData.unk14 = 0;
    updateData.uiFlags = 0;
    pObjRoot->Update(updateData);
}
}   // namespace f4m_1400fb880

// @f4 0x1400fb9d0
namespace f4m_1400fb9d0 {
// src: PC_PDB_2019 0x1400fb9d0
// TES::SortExteriorBuffer: compacts the exterior cell buffer around the queued grid centre.

class TESObjectCELL {
public:
    void GetDataXandY(int& aiX, int& aiY) const;
};
extern "C" void FUN_1403b1080(TESObjectCELL* apCell, int& aiX, int& aiY);

extern "C" int DAT_1436d4888;
extern "C" int DAT_1436d9b50;

class TES {
    unsigned char pad0[0x48];
public:
    int iCurrentGridX;          // 0x48
    int iCurrentGridY;          // 0x4c
    int iCurrentQueuedX;        // 0x50
    int iCurrentQueuedY;        // 0x54
    unsigned char pad58[0x68 - 0x58];
    TESObjectCELL** pExteriorBuffer; // 0x68

    void SortExteriorBuffer();  // src: PC_PDB_2019 0x1400fb9d0
};

void TES::SortExteriorBuffer()
{
    if (iCurrentGridX == iCurrentQueuedX && iCurrentGridY == iCurrentQueuedY)
        return;

    unsigned int dest = 0;
    unsigned int i = (unsigned int)DAT_1436d9b50;
    int half = (int)(i >> 1);
    i = i * i;
    if (i >= (unsigned int)(DAT_1436d4888 - 1))
        return;

    for (; i < (unsigned int)(DAT_1436d4888 - 1); ++i) {
        TESObjectCELL* cell = pExteriorBuffer[i];
        if (!cell)
            break;
        int cellX, cellY;
        FUN_1403b1080(cell, cellX, cellY);
        int dx = iCurrentQueuedX - cellX;
        int dy = iCurrentQueuedY - cellY;
        if (dx >= -half && dx <= half && dy >= -half && dy <= half && dest != 0) {
            memmove(&pExteriorBuffer[dest + 1], &pExteriorBuffer[dest], (i - dest) * sizeof(TESObjectCELL*));
            i = dest + 1;
            pExteriorBuffer[dest] = cell;
            dest = 0;
        } else {
            dest = i;
        }
    }
}
}   // namespace f4m_1400fb9d0

// @f4 0x1400fbb00
namespace f4m_1400fbb00 {
extern int32_t DAT_1436d4888;

class TESObjectCELL
{
public:
    uint8_t unk00[0x44];
    uint8_t cCellState; // 0x44
};

class TES
{
public:
    uint8_t unk00[0x68];
    TESObjectCELL** pExteriorBuffer; // 0x68

    void MoveToEndOfExteriorBuffer(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x1400fbb00
void TES::MoveToEndOfExteriorBuffer(TESObjectCELL* apCell)
{
    if (!apCell)
    {
        return;
    }

    int32_t limit = DAT_1436d4888 - 1;
    for (int32_t i = 0; i < limit; ++i)
    {
        TESObjectCELL* cell = pExteriorBuffer[i];
        if (apCell == cell)
        {
            while (i < limit)
            {
                TESObjectCELL* next = pExteriorBuffer[i + 1];
                if (!next || next->cCellState != 8)
                {
                    break;
                }
                pExteriorBuffer[i] = next;
                ++i;
            }
            pExteriorBuffer[i] = apCell;
            return;
        }
        if (!cell)
        {
            return;
        }
    }
}
}   // namespace f4m_1400fbb00

// @f4 0x1400fbba0
namespace f4m_1400fbba0 {
struct ObjectOwner {
    char pad_00[0x18];
    void* handler;
    char pad_20[0x48];
    void** slots;
};

extern uint32_t DAT_1436d4888;
extern void* DAT_1458cf080;
extern BSTArrayHeapAllocator DAT_1458d0908;
extern BSTArrayBase DAT_1458d0918;

void FUN_1401d37c0(void* handler);
void FUN_140113b30(void* registry, void* item);

void FUN_1400fbba0(ObjectOwner* owner, void* item, bool notify)
{
    bool removed = false;
    uint32_t index = 0;
    for (uint32_t count = DAT_1436d4888; index < count; ++index) {
        if (item == owner->slots[index]) {
            FUN_1401d37c0(owner->handler);
            if (notify) {
                FUN_140113b30(DAT_1458cf080, item);
            }
            owner->slots[index] = 0;
            removed = true;
            while (index < DAT_1436d4888 - 1) {
                owner->slots[index] = owner->slots[index + 1];
                ++index;
            }
            owner->slots[DAT_1436d4888 - 1] = 0;
            break;
        }
    }

    uint32_t found = 0xFFFFFFFF;
    if (DAT_1458d0918.size != 0) {
        void** slot = static_cast<void**>(DAT_1458d0908.data);
        for (uint32_t i = 0; i < DAT_1458d0918.size && found == 0xFFFFFFFF; ++i, ++slot) {
            if (*slot == item) {
                found = i;
            }
        }
        if (found != 0xFFFFFFFF) {
            uint32_t count = 1;
            uint32_t tail = DAT_1458d0918.size - found - 1;
            if (tail < count) {
                count = tail;
            }
            DAT_1458d0918.MoveItems(DAT_1458d0908.data, found, DAT_1458d0918.size - count, count, sizeof(void*));
            --DAT_1458d0918.size;
            if (!removed && notify) {
                FUN_140113b30(DAT_1458cf080, item);
            }
        }
    }
}
}   // namespace f4m_1400fbba0

// @f4 0x1400fbd00
namespace f4m_1400fbd00 {
class TESObjectCELL {
public:
    uint8_t unk00[0x10];
    uint32_t bit0 : 1;
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
    uint32_t bit3 : 1;
    uint32_t bit4 : 1;

    bool IsInterior() const {
        return bit4 != 0;
    }
};

struct InteriorCellArray {
    TESObjectCELL** data;
    uint32_t capacity;
    uint32_t pad0C;
    BSTArrayBase base;
};

extern InteriorCellArray DAT_1458d08f0;
extern void* DAT_1458cf080;
extern uint32_t DAT_1436d4870;

extern "C" void FUN_140113b30(void* mgr, TESObjectCELL* cell);

class TES {
public:
    uint8_t unk00[0x60];
    TESObjectCELL** exteriorCells;

    void RemoveCellFromInteriorBuffer(TESObjectCELL* pCell);
};

void TES::RemoveCellFromInteriorBuffer(TESObjectCELL* pCell) {
    if (pCell && pCell->IsInterior()) {
        uint32_t count = DAT_1458d08f0.base.size;
        int idx = -1;
        for (uint32_t i = 0; i < count && idx == -1; ++i) {
            if (DAT_1458d08f0.data[i] == pCell) {
                idx = static_cast<int>(i);
            }
        }
        if (idx != -1) {
            uint32_t c = 1;
            uint32_t rem = count - static_cast<uint32_t>(idx) - 1;
            if (rem < c) {
                c = rem;
            }
            DAT_1458d08f0.base.MoveItems(DAT_1458d08f0.data, static_cast<uint32_t>(idx), count - c, c, sizeof(TESObjectCELL*));
            --DAT_1458d08f0.base.size;
            FUN_140113b30(DAT_1458cf080, pCell);
        }
        return;
    }

    uint32_t extCount = DAT_1436d4870;
    uint32_t i = 0;
    for (; i < extCount; ++i) {
        if (pCell == exteriorCells[i]) {
            FUN_140113b30(DAT_1458cf080, pCell);
            exteriorCells[i] = nullptr;
            extCount = DAT_1436d4870;
            break;
        }
    }

    for (; i < extCount - 1; ++i) {
        exteriorCells[i] = exteriorCells[i + 1];
        extCount = DAT_1436d4870;
    }
    exteriorCells[extCount - 1] = nullptr;
}
}   // namespace f4m_1400fbd00

// @f4 0x1400fbe70
namespace f4m_1400fbe70 {
class Entry;
class Arg;

class Holder
{
public:
    Entry* entry000;
    uint8_t unknown008[0x10];
    void* source018;
    uint8_t unknown020[0x38];
    Entry* entry058;
};

extern uint32_t DAT_1436d9b50;

Entry* FUN_1403b4aa0(Entry* entry, Arg* context);
Holder* FUN_1401d2d00(void* source, uint32_t value, uint32_t value2);

Entry* FUN_1400fbe70(Holder* holder, Arg* context)
{
    Entry* entry = holder->entry058;
    if (!entry)
    {
        uint32_t value = DAT_1436d9b50 >> 1;
        Holder* found = FUN_1401d2d00(holder->source018, value, value);
        entry = found->entry000;
        if (!entry)
            return nullptr;
    }
    return FUN_1403b4aa0(entry, context);
}
}   // namespace f4m_1400fbe70

// @f4 0x1400fbec0
namespace f4m_1400fbec0 {
class Entry;
class Arg;

class Holder
{
public:
    Entry* entry000;
    uint8_t unknown008[0x10];
    void* source018;
    uint8_t unknown020[0x38];
    Entry* entry058;
};

extern uint32_t DAT_1436d9b50;

Entry* FUN_1403b4aa0(Entry* entry, Arg* context);
Holder* FUN_1401d2d00(void* source, uint32_t value, uint32_t value2);

Entry* FUN_1400fbec0(Holder* holder, Arg* context)
{
    Entry* entry = holder->entry058;
    if (!entry)
    {
        uint32_t value = DAT_1436d9b50 >> 1;
        Holder* found = FUN_1401d2d00(holder->source018, value, value);
        entry = found->entry000;
        if (!entry)
            return nullptr;
    }
    return FUN_1403b4aa0(entry, context);
}
}   // namespace f4m_1400fbec0

// @f4 0x1400fbf10
namespace f4m_1400fbf10 {
struct TESWorldSpace;

struct NiPoint3_1400fbf10
{
    float x;
    float y;
    float z;
};

extern uint32_t DAT_1458d0698;
extern char DAT_142c4bb83[];
extern uint8_t DAT_1458d0690[];
extern uintptr_t DAT_142b543e0;
void FUN_1401b2d50(void*, void*);
extern "C" int atexit(void (*)(void));
const void* FUN_1404939f0(const TESWorldSpace*, const NiPoint3_1400fbf10&);

class TES_1400fbf10
{
public:
    const void* FUN_1400fbf10(const NiPoint3_1400fbf10& arWorldLoc, TESWorldSpace* apWorldSpace) const;
    uint8_t pad0[0xd8];
    TESWorldSpace* pWorldSpace;
};

const void* TES_1400fbf10::FUN_1400fbf10(const NiPoint3_1400fbf10& arWorldLoc, TESWorldSpace* apWorldSpace) const
{
    TESWorldSpace* space = apWorldSpace ? apWorldSpace : pWorldSpace;
    if (space != nullptr)
        return FUN_1404939f0(space, arWorldLoc);
    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        FUN_1401b2d50(DAT_1458d0690, DAT_142c4bb83);
        atexit((void (*)())&DAT_142b543e0);
    }
    return (const void*)DAT_1458d0690;
}
}   // namespace f4m_1400fbf10

// @f4 0x1400fbf80
namespace f4m_1400fbf80 {
extern "C" void* DAT_145aa4288;
extern "C" void* DAT_1458d0a90;
extern "C" uint8_t DAT_1458d08b0;
extern "C" void* FUN_1403b49a0(void* self);

extern "C" void FUN_1400fbf80()
{
    uint8_t bl = (DAT_1458d08b0 == 0) ? 1 : 0;
    DAT_1458d08b0 = bl;
    void* rax = DAT_145aa4288;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x58);
    if (rcx != nullptr) {
        rcx = FUN_1403b49a0(rcx);
    } else {
        void* p = DAT_1458d0a90;
        rcx = *reinterpret_cast<void**>(p);
    }
    if (rcx != nullptr) {
        uint8_t al = (bl == 0) ? 1 : 0;
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x172) = al;
    }
}
}   // namespace f4m_1400fbf80

// @f4 0x1400fbfe0
namespace f4m_1400fbfe0 {
extern "C" void* FUN_1403b49a0(void* self);
extern "C" void* DAT_145aa4288;
extern "C" void* DAT_1458d0a90;

extern "C" void FUN_1400fbfe0(void* self, uint8_t flag)
{
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(DAT_145aa4288) + 0x58);
    void* world;
    if (cell != nullptr) {
        world = FUN_1403b49a0(cell);
    } else {
        world = *reinterpret_cast<void**>(DAT_1458d0a90);
    }
    if (world != nullptr) {
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(world) + 0x172) = (flag == 0);
    }
}
}   // namespace f4m_1400fbfe0
