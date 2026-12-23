// src/f4staging/f4blk_140100000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140100140
namespace f4m_140100140 {
extern "C" void* DAT_1458cf080;
extern "C" void FUN_1401d38a0(void* self, uint8_t flag);
extern "C" void FUN_1403a8010();

struct Cls_140100140 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void FUN_140100140(Cls_140100140* self)
{
    if (DAT_1458cf080 == nullptr) {
        return;
    }
    void* p = self->ptr18;
    FUN_1401d38a0(p, 0);
    void* obj = self->ptr18;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
    FUN_1403a8010();
    FUN_1401d38a0(p, 1);
}
}   // namespace f4m_140100140

// @f4 0x1401001e0
namespace f4m_1401001e0 {
// src: PC_PDB_2019 0x1401001e0
// void TES::AddToTransitionCellBuffer(TESObjectCELL& arCell) (Shared/FileIO/TES.cpp): moves the cell to the front
// of the transition cell buffer, inserting it there if it is not in the buffer yet.

class TESObjectCELL;

bool FUN_141b10e10(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    int Find(const T& arItem) const
    {
        int iIndex = -1;
        unsigned int i = 0;
        if (size) {
            const T* pItems = (const T*)data;
            do {
                if (iIndex != -1)
                    break;
                if (*pItems == arItem)
                    iIndex = i;
                ++i;
                ++pItems;
            } while (i < size);
        }
        return iIndex;
    }

    void RemoveAt(unsigned int auiIndex)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    void Insert(unsigned int auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        if (FUN_141b10e10(this, functor, data, capacity, auiIndex, sizeof(T))) {
            T* pSlot = &((T*)data)[auiIndex];
            if (pSlot)
                *pSlot = arItem;
        }
    }
};

extern BSTArray<TESObjectCELL*> DAT_1458d08f0;   // TES::TransitionCellA, the transition cell buffer

// src: PC_PDB_2019 (TES, reduced)
class TES
{
protected:
    void AddToTransitionCellBuffer(TESObjectCELL& arCell);
};

void TES::AddToTransitionCellBuffer(TESObjectCELL& arCell)
{
    TESObjectCELL* pCell = &arCell;
    int iIndex = DAT_1458d08f0.Find(pCell);
    if (iIndex != 0) {
        if (iIndex != -1)
            DAT_1458d08f0.RemoveAt(iIndex);
        DAT_1458d08f0.Insert(0, pCell);
    }
}
}   // namespace f4m_1401001e0

// @f4 0x140100330
namespace f4m_140100330 {
struct Item;

struct ItemArrayBase : BSTArrayBase {
    bool FUN_141b10e10(IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

struct ItemArray : BSTArrayHeapAllocator, ItemArrayBase {
};

extern ItemArray DAT_1458d0908;

// Moves the item to the front of the global list, adding it when it is not there yet.
void FUN_140100330(void*, Item* item)
{
    ItemArray& list = DAT_1458d0908;
    int index = -1;
    for (int i = 0; static_cast<uint32_t>(i) < list.size && index == -1; ++i) {
        if (static_cast<Item**>(list.data)[i] == item) {
            index = i;
        }
    }
    if (index == 0) {
        return;
    }
    if (index != -1) {
        if (list.size == 1) {
            if (list.data) {
                list.size = 0;
            }
        } else {
            list.MoveItems(list.data, index, index + 1, list.size - index - 1, sizeof(Item*));
            --list.size;
        }
    }
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list);
    if (list.FUN_141b10e10(functor, list.data, list.capacity, 0, sizeof(Item*))) {
        new (static_cast<Item**>(list.data)) Item*(item);
    }
}
}   // namespace f4m_140100330

// @f4 0x140100430
namespace f4m_140100430 {
// src: reasoned name
struct FlaggedEntry {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint8_t flags;
};

bool FUN_140100450(void* context, const FlaggedEntry* entry);
bool FUN_140100720(void* context, const FlaggedEntry* entry);

// src: reasoned name
bool DispatchFlaggedEntry(void* context, const FlaggedEntry* entry)
{
    if (entry) {
        if (entry->flags & 1)
            return FUN_140100450(context, entry);

        return FUN_140100720(context, entry);
    }

    return false;
}
}   // namespace f4m_140100430

// @f4 0x140100450
namespace f4m_140100450 {
class TESObjectCELL
{
public:
    bool IsFormFlag4() const { return (formFlags >> 4) & 1; }

    char pad00[0x10];
    uint32_t formFlags;             // 0x10
};

extern TESObjectCELL** DAT_1458d08f0;   // TransitionCellA data
extern uint32_t DAT_1458d0900;          // TransitionCellA size
extern uint32_t DAT_1436d4870;          // interior buffer size

class TES
{
public:
    char pad00[0x60];
    TESObjectCELL** pInteriorBuffer;    // 0x60

    bool IsInteriorBuffered(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x140100450
bool TES::IsInteriorBuffered(TESObjectCELL* apCell)
{
    bool bFound = false;
    if (apCell && apCell->IsFormFlag4())
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < DAT_1458d0900 && index == 0xffffffff; ++i)
        {
            if (DAT_1458d08f0[i] == apCell)
                index = i;
        }
        bFound = index != 0xffffffff;
    }
    else
    {
        for (uint32_t i = 0; i < DAT_1436d4870 && !bFound; ++i)
        {
            if (pInteriorBuffer[i] == apCell)
                bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_140100450

// @f4 0x140100500
namespace f4m_140100500 {
// A game object whose flags decide which dispatcher runs.  src: reasoned name
struct DispatchNode {
    uint8_t pad000[0x40];
    uint8_t m_bFlags;           // 0x40
};

extern "C" void FUN_140100520(void* self, DispatchNode* node);
extern "C" void FUN_1401007a0(void* self, DispatchNode* node);

// Dispatches the node to the flagged or the plain handler.  src: reasoned name
void FUN_140100500(void* self, DispatchNode* node)
{
    if (!node)
        return;

    if (node->m_bFlags & 1)
        FUN_140100520(self, node);
    else
        FUN_1401007a0(self, node);
}
}   // namespace f4m_140100500

// @f4 0x140100520
namespace f4m_140100520 {
class TESObjectCELL : public TESForm
{
public:
    enum CELL_STATE
    {
        CS_ATTACHED = 6,
        CS_LOADED = 7,
        CS_UNLOADING = 8
    };

    bool IsTransitionCell() const { return (iFormFlags & 0x10) != 0; }
    CELL_STATE GetCellState() const { return (CELL_STATE)cCellState; }

    unsigned char pad_20[0x24];
    unsigned char cCellState; // 0x44
};

class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* apCell);
};

extern unsigned int DAT_1436d4870;
extern TESDataHandler* DAT_1458cf080;

class TES
{
public:
    unsigned char pad_00[0x60];
    TESObjectCELL** pInteriorBuffer; // 0x60

protected:
    void AddToTransitionCellBuffer(TESObjectCELL& arCell);
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    void AddToInteriorBuffer(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x140100520
void TES::AddToInteriorBuffer(TESObjectCELL* apCell)
{
    if (apCell && apCell->IsTransitionCell())
    {
        AddToTransitionCellBuffer(*apCell);
        return;
    }

    if (IsInteriorBuffered(apCell))
    {
        for (unsigned int i = 0; i < DAT_1436d4870; ++i)
        {
            if (pInteriorBuffer[i] == apCell)
            {
                for (unsigned int j = i; j > 0; )
                {
                    unsigned int uiPrev = j - 1;
                    pInteriorBuffer[j] = pInteriorBuffer[uiPrev];
                    j = uiPrev;
                }
                pInteriorBuffer[0] = apCell;
                return;
            }
        }
        return;
    }

    int iLast = (int)DAT_1436d4870 - 1;
    int i = iLast;
    if (i >= 0)
    {
        do
        {
            if (i == iLast && pInteriorBuffer[i])
            {
                DAT_1458cf080->UnloadCell(pInteriorBuffer[i]);
            }
            if (i == 0)
            {
                pInteriorBuffer[i] = 0;
                break;
            }
            TESObjectCELL* pPrev = pInteriorBuffer[i - 1];
            if (pPrev)
            {
                TESObjectCELL::CELL_STATE eState = pPrev->GetCellState();
                if (eState == TESObjectCELL::CS_ATTACHED || eState == TESObjectCELL::CS_LOADED || eState == TESObjectCELL::CS_UNLOADING)
                {
                    pInteriorBuffer[i] = 0;
                    break;
                }
            }
            pInteriorBuffer[i] = pPrev;
            --i;
        } while (i >= 0);
    }
    pInteriorBuffer[i] = apCell;
}
}   // namespace f4m_140100520

// @f4 0x140100670
namespace f4m_140100670 {
struct Cell_140100670;

extern uint32_t DAT_1436d4870;
extern void* DAT_1458cf080;

bool FUN_1403c1ff0(Cell_140100670* cell);
void FUN_140113b30(void* manager, Cell_140100670* cell);

struct Manager_140100670 {
    uint8_t unk00[0x58];
    Cell_140100670* currentCell;   
    Cell_140100670** cells;        
};

uint32_t FUN_140100670(Manager_140100670* manager, uint8_t flag)
{
    uint32_t removed = 0;
    for (uint32_t i = 0; i < DAT_1436d4870; ++i) {
        Cell_140100670* cell = manager->cells[i];
        if (!cell)
            continue;
        if (flag && manager->currentCell && cell == manager->currentCell)
            continue;
        if (FUN_1403c1ff0(cell))
            continue;
        FUN_140113b30(DAT_1458cf080, manager->cells[i]);
        ++removed;
        manager->cells[i] = 0;
    }
    return removed;
}
}   // namespace f4m_140100670

// @f4 0x140100720
namespace f4m_140100720 {
extern uint32_t DAT_1436d4888;
extern uint32_t DAT_1458d0918;
extern void** DAT_1458d0908;

struct Object_140100720 {
    uint8_t unk00[0x68];
    void** list;                      
};

bool FUN_140100720(Object_140100720* object, void* value)
{
    uint32_t count = DAT_1436d4888;
    uint32_t i = 0;
    bool found = false;
    while (i < count && !found) {
        found = object->list[i] == value;
        ++i;
    }

    if (!found) {
        uint32_t globalCount = DAT_1458d0918;
        uint32_t index = ~0u;
        uint32_t j = 0;
        while (j < globalCount && index == ~0u) {
            if (DAT_1458d0908[j] == value)
                index = j;
            ++j;
        }
        found = index != ~0u;
    }

    return found;
}
}   // namespace f4m_140100720

// @f4 0x1401007a0
namespace f4m_1401007a0 {
class TESWorldSpace;
class ImageSpaceModifierInstance;

// Layout from PC_PDB_2019; only the fields up to pWorldSpace are declared.
class TESObjectCELL {
public:
    // TESForm base (0x00-0x1F) and TESFullName base (0x20-0x2F): not used here.
    uint64_t uiUnknown00;           // meaning unknown (base class data)
    uint64_t uiUnknown08;           // meaning unknown (base class data)
    uint64_t uiUnknown10;           // meaning unknown (base class data)
    uint64_t uiUnknown18;           // meaning unknown (base class data)
    uint64_t uiUnknown20;           // meaning unknown (base class data)
    uint64_t uiUnknown28;           // meaning unknown (base class data)
    BSSpinLock GrassCreateLock;     // 0x30
    BSSpinLock GrassTaskLock;       // 0x38
    unsigned short sCellFlags;      // 0x40
    unsigned short sCellGameFlags;  // 0x42
    unsigned char cCellState;       // 0x44
    bool bAutoWaterLoaded;          // 0x45
    bool bCellDetached;             // 0x46
    void* spExtraList;              // 0x48 BSTSmartPointer<ExtraDataList>
    void* pCellData;                // 0x50
    void* pCellLand;                // 0x58
    float fWaterHeight;             // 0x60
    void* pNavMeshes;               // 0x68
    void* pReferencesData;          // 0x70 ReferencesA (BSTArray, not used here)
    uint32_t uiReferencesCapacity;  // 0x78
    uint32_t uiUnknown7C;           // meaning unknown (padding)
    uint32_t uiReferencesSize;      // 0x80
    uint32_t uiUnknown84;           // meaning unknown (padding)
    void* spAutoWater;              // 0x88
    uint64_t uiUnknown90;           // meaning unknown (WaterSet, a BSTSet)
    uint64_t uiUnknown98;           // meaning unknown (WaterSet)
    uint64_t uiUnknownA0;           // meaning unknown (WaterSet)
    uint64_t uiUnknownA8;           // meaning unknown (WaterSet)
    uint64_t uiUnknownB0;           // meaning unknown (WaterSet)
    uint64_t uiUnknownB8;           // meaning unknown (WaterSet)
    BSSpinLock kSpinLock;           // 0xC0
    TESWorldSpace* pWorldSpace;     // 0xC8 (union with iTempDataOffset)

    // Inline here; its out-of-line copy is 0x140008880.
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? 0 : pWorldSpace; }
    void GetDataXandY(int& aiX, int& aiY) const;
};

class TESDataHandler {
public:
    void UnloadCell(TESObjectCELL* apCell);
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS
extern unsigned int DAT_1436d9b50;      // grid size (cells per side)
extern unsigned int DAT_1436d4888;      // exterior buffer size

class TES {
public:
    void* pEventSinkVtblA;              // 0x00 BSTEventSink<StreamOpenedEvent> base
    void* pEventSinkVtblB;              // 0x08 BSTEventSink<PositionPlayerEvent> base
    void* pGridDistantA;
    void* pGridCellA;
    void* pObjRoot;
    void* pLODLandRoot;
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
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    void* pTACRegionFilter;
    void* pSky;
    BSSimpleList<ImageSpaceModifierInstance*> listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned long long CellCaptureStartTime;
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

    void SortExteriorBuffer();
    bool IsCellInLoadedArea(TESObjectCELL* apCell, bool abCheckQueued);

protected:
    void AddToExteriorBuffer(TESObjectCELL* apCell);
};

// Inlined into the target; its out-of-line copy is 0x1400f72b0.
__forceinline bool TES::IsCellInLoadedArea(TESObjectCELL* apCell, bool abCheckQueued)
{
    if (!apCell)
        return false;
    if (pInteriorCell)
        return apCell == pInteriorCell;
    if (pWorldSpace != apCell->GetWorldSpace())
        return false;

    int iX, iY;
    apCell->GetDataXandY(iX, iY);
    int iHalfGrid = DAT_1436d9b50 >> 1;
    int iMinX = iCurrentGridX - iHalfGrid;
    int iMinY = iCurrentGridY - iHalfGrid;
    if (iX >= iMinX && iX < iMinX + (int)DAT_1436d9b50
     && iY >= iMinY && iY < iMinY + (int)DAT_1436d9b50)
        return true;
    if (abCheckQueued) {
        iMinX = iCurrentQueuedX - iHalfGrid;
        iMinY = iCurrentQueuedY - iHalfGrid;
        if (iX >= iMinX && iX < iMinX + (int)DAT_1436d9b50
         && iY >= iMinY && iY < iMinY + (int)DAT_1436d9b50)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 0x1401007a0
void TES::AddToExteriorBuffer(TESObjectCELL* apCell)
{
    SortExteriorBuffer();

    bool bInGrid = pInteriorCell || IsCellInLoadedArea(apCell, false);

    TESObjectCELL* pCarry = apCell;
    unsigned int i;
    if (bInGrid || DAT_1436d9b50 * DAT_1436d9b50 >= DAT_1436d4888)
        i = 0;
    else
        i = DAT_1436d9b50 * DAT_1436d9b50;

    // Shift the buffer down from the first slot past the grid; stop when the cell is found.
    for (; i < DAT_1436d4888; i++) {
        TESObjectCELL* pOld = pExteriorBuffer[i];
        pExteriorBuffer[i] = pCarry;
        if (pOld == apCell)
            return;
        pCarry = pOld;
    }
    // The cell pushed off the end of the buffer is unloaded.
    if (pCarry)
        DAT_1458cf080->UnloadCell(pCarry);
}
}   // namespace f4m_1401007a0

// @f4 0x1401008b0
namespace f4m_1401008b0 {
class TESWorldSpace;
class TESObjectCELL {
public:
    char pad00[0x40];
    unsigned short sCellFlags;
    char pad42[2];
    unsigned char cCellState;
    char pad45[0x83];
    TESWorldSpace* pWorldSpace;
};
struct CellArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class TES {
public:
    char pad00[0x68];
    TESObjectCELL** pExteriorBuffer;
    char pad70[0x68];
    TESWorldSpace* pWorldSpace;
    unsigned int FreeExteriorBuffer(bool abBufferedonly, TESWorldSpace* apWorldSpace);
};
extern "C" {
extern int DAT_1436d4888;
extern void* DAT_1458cf080;
extern CellArray DAT_1458d0908;
bool FUN_1403c1ff0(TESObjectCELL*);
void FUN_140113b30(void*, TESObjectCELL*);
void FUN_140104a90(CellArray*, TESObjectCELL**);
void FUN_140492cc0(TESWorldSpace*);
}
unsigned int TES::FreeExteriorBuffer(bool abBufferedonly, TESWorldSpace* apWorldSpace) // src: PC_PDB_2019 0x1401008b0
{
    unsigned int freed = 0;
    for (unsigned int index = 0; index < (unsigned int)DAT_1436d4888; ++index) {
        TESObjectCELL* cell = pExteriorBuffer[index];
        if (!cell) continue;
        if (abBufferedonly) {
            unsigned int state = cell->cCellState;
            if (state == 6 || state == 7 || state == 8) continue;
        }
        if (!FUN_1403c1ff0(cell)) {
            if (!apWorldSpace || ((pExteriorBuffer[index]->sCellFlags & 1) ? 0 : pExteriorBuffer[index]->pWorldSpace) == apWorldSpace) {
                FUN_140113b30(DAT_1458cf080, pExteriorBuffer[index]);
                FUN_140104a90(&DAT_1458d0908, &pExteriorBuffer[index]);
                ++freed;
                pExteriorBuffer[index] = 0;
            }
        }
    }
    TESObjectCELL** data = (TESObjectCELL**)DAT_1458d0908.allocator.data;
    unsigned int size = DAT_1458d0908.base.size;
    TESObjectCELL** begin = !size ? 0 : data;
    TESObjectCELL** end = !size ? 0 : data + size;
    while (begin != end) {
        FUN_140113b30(DAT_1458cf080, *begin++);
    }
    if (DAT_1458d0908.allocator.data) {
        DAT_1458d0908.allocator.Deallocate();
        DAT_1458d0908.base.size = 0;
    }
    int remaining = 0;
    for (__int64 index = 0; index < DAT_1436d4888; ++index)
        if (pExteriorBuffer[index]) ++remaining;
    if (!remaining && pWorldSpace) {
        FUN_140492cc0(pWorldSpace);
        pWorldSpace = 0;
    }
    return freed;
}
}   // namespace f4m_1401008b0

// @f4 0x140100a60
namespace f4m_140100a60 {
struct Cell;
struct CellGrid
{
    uint32_t centerX;
    uint32_t centerY;
    uint32_t originX;
    uint32_t originY;
    uint32_t width;
    Cell** cells;
};

struct CellNode;
typedef void (*SetBoundary)(CellNode* node, bool boundary);

struct CellNodeDispatch
{
    void* nodeMethods[45];
    SetBoundary setBoundary;
};

struct CellNode
{
    CellNodeDispatch* dispatch;
};

struct CellScene
{
    unsigned char sceneState[0x128];
    CellNode** children;
    uint16_t childCapacity;
    uint16_t childLimit;
};

struct WorldGrid
{
    unsigned char gridState[0x18];
    CellGrid* loadedCells;
    unsigned char worldState[0xb8];
    void* activeWorld;
};

extern uint32_t DAT_1436d9b50;

Cell** FUN_1401d2d00(CellGrid* grid, uint32_t row, uint32_t column);
CellScene* FUN_1403b30f0(Cell* cell);

inline bool IsBoundary(uint32_t index)
{
    return index == 0 || index == DAT_1436d9b50 - 1;
}

inline CellNode* GetChild(CellScene* scene, uint16_t index)
{
    if (scene && index < scene->childLimit)
    {
        return scene->children[index];
    }
    return 0;
}

void FUN_140100a60(WorldGrid* world)
{
    if (!world->activeWorld)
    {
        return;
    }

    uint32_t row = 0;
    CellGrid* grid = world->loadedCells;
    uint32_t width = grid->width;
    if (width)
    {
        do
        {
            const bool boundaryRow = IsBoundary(row);
            uint32_t column = 0;
            if (width)
            {
                do
                {
                    Cell** slot = FUN_1401d2d00(grid, row, column);
                    if (slot && *slot)
                    {
                        CellNode* node = GetChild(FUN_1403b30f0(*slot), 9);
                        if (node)
                        {
                            if (boundaryRow || IsBoundary(column))
                            {
                                node->dispatch->setBoundary(node, true);
                            }
                            else
                            {
                                node->dispatch->setBoundary(node, false);
                            }
                        }
                    }

                    grid = world->loadedCells;
                    ++column;
                }
                while (column < grid->width);
            }
            grid = world->loadedCells;
            ++row;
            width = grid->width;
        }
        while (row < width);
    }
}
}   // namespace f4m_140100a60

// @f4 0x140100b60
namespace f4m_140100b60 {
extern const unsigned char DAT_142c55520[];
extern unsigned DAT_1436d9b50;
extern unsigned char DAT_1458d08b2;
__int64 FUN_1401d2d00(__int64, int, int);
__int64 FUN_1403a4710(__int64, int);
__int64 FUN_1403b1530(__int64);
__int64 FUN_140493070(__int64, int);
void FUN_1427bc3e0(__int64, int, char);
typedef unsigned __int64 u64_140100b60;

void FUN_140100b60(__int64 a1)
{
    u64_140100b60 v2 = *(u64_140100b60*)(a1 + 0xd8);
    if (v2 != 0 && *(unsigned char*)(FUN_140493070((__int64)v2, 0) + 0x3d) != 0 && DAT_1436d9b50 == 5)
    {
        u64_140100b60 v3 = *(u64_140100b60*)(a1 + 0x18);
        unsigned int v4 = 0;
        unsigned int v5 = *(unsigned int*)(v3 + 0x10);
        if (v5 != 0)
        {
            do
            {
                unsigned int v6 = 0;
                if (v5 != 0)
                {
                    do
                    {
                        unsigned char v7 = 0;
                        if (DAT_1458d08b2 != 0)
                        {
                            if (v4 == 2 && v6 == v4)
                                v7 = 1;
                        }
                        else
                        {
                            v7 = DAT_142c55520[5 * (unsigned __int64)v4 + v6];
                        }

                        u64_140100b60 p = (u64_140100b60)FUN_1401d2d00((__int64)v3, (int)v4, (int)v6);
                        u64_140100b60* q = (u64_140100b60*)p;
                        if (p != 0 && *q != 0)
                        {
                            for (int i = 0; i < 4; ++i)
                            {
                                u64_140100b60 x = (u64_140100b60)FUN_1403b1530((__int64)*q);
                                u64_140100b60 y = (u64_140100b60)FUN_1403a4710((__int64)x, i);
                                if (y != 0)
                                {
                                    FUN_1427bc3e0((__int64)*(u64_140100b60*)(y + 0x138), 0x2e, (char)(v7 == 0));
                                }
                            }
                        }
                        v3 = *(u64_140100b60*)(a1 + 0x18);
                        ++v6;
                    }
                    while (v6 < *(unsigned int*)(v3 + 0x10));
                }
                v3 = *(u64_140100b60*)(a1 + 0x18);
                ++v4;
                v5 = *(unsigned int*)(v3 + 0x10);
            }
            while (v4 < v5);
        }
    }
}
}   // namespace f4m_140100b60

// @f4 0x140100cc0
namespace f4m_140100cc0 {
extern "C" {
void** FUN_1401d2d00(void* owner, void* context, void* argument);
void* FUN_1403b1530(void* object);
unsigned char* FUN_1403a4710(void* collection, int index);
void FUN_1427bc3e0(void* object, int flag, bool value);
}

// src: reasoned name
void UpdateFlagAcrossFourEntries(unsigned char* self, void* context, void* argument, uint8_t enabled)
{
    void** handle = FUN_1401d2d00(*reinterpret_cast<void**>(self + 0x18), context, argument);
    if (handle && *handle) {
        for (int index = 0; index < 4; ++index) {
            unsigned char* entry = FUN_1403a4710(FUN_1403b1530(*handle), index);
            if (entry) {
                FUN_1427bc3e0(*reinterpret_cast<void**>(entry + 0x138), 0x2e, enabled == 0);
            }
        }
    }
}
}   // namespace f4m_140100cc0

// @f4 0x140100d40
namespace f4m_140100d40 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_140100d40(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140100d40

// @f4 0x140100d70
namespace f4m_140100d70 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140100d70(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140100d70

// @f4 0x140100da0
namespace f4m_140100da0 {
struct Object;
struct Owner;
Owner* FUN_14010b740(Object* object);
void FUN_14010bdf0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140100da0(Object* object)
{
    FUN_14010bdf0(FUN_14010b740(object), object);
}
}   // namespace f4m_140100da0

// @f4 0x140100dd0
namespace f4m_140100dd0 {
struct Object;
struct Owner;
Owner* FUN_14010b740(Object* object);
void FUN_14010d9d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140100dd0(Object* object)
{
    FUN_14010d9d0(FUN_14010b740(object), object);
}
}   // namespace f4m_140100dd0

// @f4 0x140100e00
namespace f4m_140100e00 {
struct Object;
struct Owner;
Owner* FUN_14010b740(Object* object);
void FUN_14010ac40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140100e00(Object* object)
{
    FUN_14010ac40(FUN_14010b740(object), object);
}
}   // namespace f4m_140100e00

// @f4 0x140100e40
namespace f4m_140100e40 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140100e40(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140100e40

// @f4 0x140100e70
namespace f4m_140100e70 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140100e70(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140100e70

// @f4 0x140100e90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140100e90 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458d0970;
extern uint32_t DAT_1458d09c8;
extern void FUN_142b566c0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140100e90()
{
    const uint32_t initialized = 1;
    if ((DAT_1458d09c8 & initialized) == 0) {
        DAT_1458d09c8 |= initialized;
        DAT_1458d0970.Initialize();
        FUN_142936bcc(&FUN_142b566c0);
    }
    return &DAT_1458d0970;
}
}   // namespace f4m_140100e90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140100f30
namespace f4m_140100f30 {
uint64_t FUN_140100e90();
uint64_t FUN_14010af40(uint64_t, uint64_t);

uint64_t FUN_140100f30(uint64_t arg1)
{
    uint8_t outputValue1;
    outputValue1 = static_cast<uint8_t>(arg1);
    const uint64_t callResult1 = FUN_140100e90();
    const uint64_t callResult2 = FUN_14010af40(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140100f30

// @f4 0x140100f60
namespace f4m_140100f60 {
namespace {
struct OptimizationData
{
    OptimizationData* pNext;
    void* pData;
    int iMin;
    int iMax;
    OptimizationData() : pNext(0), pData(0), iMin(0x7fffffff), iMax(0x7fffffff) {}
};
}

// Runtime-initialized globals: per-thread entry, its storage, and the list head.
extern __declspec(thread) OptimizationData* DAT_146a8c6f0;
extern __declspec(thread) char DAT_146a8c6d8[sizeof(OptimizationData)];
extern OptimizationData* DAT_1458d08b8;

namespace {
inline OptimizationData* CompareExchange(OptimizationData** apDest, OptimizationData* apNew, OptimizationData* apComparand)
{
    return (OptimizationData*)_InterlockedCompareExchange64((__int64*)apDest, (__int64)apNew, (__int64)apComparand);
}

// src: PC_PDB_2019 0x140100f60
OptimizationData* GetOptimizationData()
{
    if (!DAT_146a8c6f0) {
        DAT_146a8c6f0 = new (DAT_146a8c6d8) OptimizationData;
        DAT_146a8c6f0->pNext = DAT_1458d08b8;
        OptimizationData* prev;
        while ((prev = CompareExchange(&DAT_1458d08b8, DAT_146a8c6f0, DAT_146a8c6f0->pNext)) != DAT_146a8c6f0->pNext)
            DAT_146a8c6f0->pNext = prev;
    }
    return DAT_146a8c6f0;
}
}
OptimizationData* (*keep)() = GetOptimizationData;
}   // namespace f4m_140100f60
