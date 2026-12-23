// src/f4staging/f4blk_1401d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1401d30c0
namespace f4m_1401d30c0 {
// Clears a cell slot of the grid (no bounds: a null slot) and the flag at +0x64.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESObjectCELL;

// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();

    unsigned char unknown008[0x8];
};

// src: RTTI (GridCellArray); its fields are named by their offset
class GridCellArray : public GridArray
{
public:
    // The slot of a cell, or null outside the grid.
    TESObjectCELL** GetCellSlot(uint32_t x, uint32_t y)
    {
        if (x < unknown010 && y < unknown010)
            return &unknown018[x * unknown010 + y];
        return NULL;
    }

    void FUN_1401d30c0(uint32_t x, uint32_t y);

    uint32_t unknown010;          // 010
    TESObjectCELL** unknown018;   // 018
    unsigned char unknown020[0x44];
    bool unknown064;              // 064
};

void GridCellArray::FUN_1401d30c0(uint32_t x, uint32_t y)
{
    *GetCellSlot(x, y) = NULL;
    unknown064 = false;
}
}   // namespace f4m_1401d30c0

// @f4 0x1401d3100
namespace f4m_1401d3100 {
// GridCell holds the loaded cell bound to one slot of the world grid.
struct GridCell {
    void* pLoadedCell;
};

// GridArray owns the grid dimensions and the virtual interface of the grid.
class GridArray {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual void Virtual2() = 0;
    virtual void Virtual3() = 0;
    virtual void Virtual4() = 0;
    virtual void Virtual5() = 0;
    virtual void AttachCell(unsigned aiX, unsigned aiY) = 0;

    uint64_t pCellData;
    uint32_t uiGridSize;
};

class GridCellArray : public GridArray {
public:
    virtual void MoveItem(unsigned aiX1, unsigned aiY1, unsigned aiX2, unsigned aiY2);

    GridCell* pGridCellA;
    uint32_t CellAttachDetachQueueDisabled;
};

// src: PC_PDB_2019 0x1401d3100
void GridCellArray::MoveItem(unsigned aiX1, unsigned aiY1, unsigned aiX2, unsigned aiY2)
{
    const unsigned size = uiGridSize;
    GridCell* pSource;
    if (aiX1 < size && aiY1 < size)
        pSource = &pGridCellA[aiX1 * size + aiY1];
    else
        pSource = 0;

    if (aiX2 >= size || aiY2 >= size)
        return;

    if (pSource)
        pGridCellA[aiX2 * size + aiY2] = *pSource;
    else
        AttachCell(aiX2, aiY2);
}
}   // namespace f4m_1401d3100

// @f4 0x1401d3160
namespace f4m_1401d3160 {
class TESObjectCELL;

// src: PC_PDB_2019, cell entry in GridCellArray
struct GridCell
{
    TESObjectCELL* pCell; // src: reasoned, cell stored in the grid entry
};

// src: RTTI, base of GridCellArray
class GridArray
{
public:
    virtual ~GridArray();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Detach(unsigned int x, unsigned int y); // src: PC_PDB_2019 0x1401d2f40
    virtual void MoveItem(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2); // src: PC_PDB_2019 0x1401d3100
    virtual void SwapItem(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2);

protected:
    int centerX; // src: reasoned, grid center coordinates
    int centerY;
    unsigned int gridLength; // src: reasoned, coordinate bound and row stride
};

// src: PC_PDB_2019, GridCellArray layout and Get declaration
class GridCellArray : public GridArray
{
public:
    void Detach(unsigned int x, unsigned int y) override; // src: PC_PDB_2019 0x1401d2f40
    void SwapItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2) override;

private:
    GridCell* Get(unsigned int x, unsigned int y) const
    {
        if (x < gridLength && y < gridLength)
            return &pGridCellA[gridLength * x + y];
        return nullptr;
    }

    void Set(unsigned int x, unsigned int y, const GridCell* item) // src: reasoned, assigns or detaches the cell at a grid coordinate
    {
        if (x < gridLength && y < gridLength)
        {
            if (item)
                pGridCellA[gridLength * x + y] = *item;
            else
                Detach(x, y);
        }
    }

    GridCell* pGridCellA;
};

// src: PC_PDB_2019 0x1401d3160
void GridCellArray::SwapItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2)
{
    const GridCell first = *Get(aiX1, aiY1);
    // Q14: Guard the second lookup with the column bound.
    const GridCell* second = aiX2 < gridLength ? Get(aiX2, aiY2) : nullptr;
    Set(aiX1, aiY1, second);
    Set(aiX2, aiY2, &first);
}
}   // namespace f4m_1401d3160

// @f4 0x1401d3320
namespace f4m_1401d3320 {
struct Grid_1401d3320 {
    uint8_t unk00[0x10];
    uint32_t size;
    uint8_t unk14[4];
    void** cells;
};

void* FUN_1403b1530(void* object);
void FUN_1403a63a0(void* object);

void FUN_1401d3320(Grid_1401d3320* grid)
{
    uint32_t size = grid->size;
    for (uint32_t row = 0; row < size; ++row)
    {
        for (uint32_t col = 0; col < size; ++col)
        {
            uint32_t count = grid->size;
            if (row >= count || col >= count)
                continue;
            void** cell = &grid->cells[row * count + col];
            if (cell == 0)
                continue;
            void* object = *cell;
            if (object == 0)
                continue;
            FUN_1403a63a0(FUN_1403b1530(object));
        }
    }
}
}   // namespace f4m_1401d3320

// @f4 0x1401d33a0
namespace f4m_1401d33a0 {
// One grid slot.  src: reasoned name
struct GridNode;

// The square grid: the edge count at +0x10 and the row-major cell array at
// +0x18.  src: reasoned name
struct Grid
{
    char pad00[0x10];
    uint32_t m_uiCount;   // +0x10
    char pad14[4];
    GridNode** m_apCells; // +0x18

    // Returns the addressed cell slot, or NULL when either index is out of
    // range.  src: reasoned name
    GridNode** Get(uint32_t iRow, uint32_t iColumn)
    {
        if (iRow >= m_uiCount || iColumn >= m_uiCount)
            return NULL;
        return &m_apCells[iRow * m_uiCount + iColumn];
    }
};

// Applies the grid node to the argument.  src: reasoned name
extern "C" void FUN_1403aef00(GridNode* pNode, void* pArg);

// Visits every populated cell of the square grid.  src: reasoned name
void FUN_1401d33a0(Grid* pGrid, void* pArg)
{
    for (uint32_t iRow = 0; iRow < pGrid->m_uiCount; ++iRow)
    {
        for (uint32_t iColumn = 0; iColumn < pGrid->m_uiCount; ++iColumn)
        {
            GridNode** ppCell = pGrid->Get(iRow, iColumn);
            if (ppCell != NULL && *ppCell != NULL)
                FUN_1403aef00(*ppCell, pArg);
        }
    }
}
}   // namespace f4m_1401d33a0

// @f4 0x1401d35d0
namespace f4m_1401d35d0 {
struct GridCell;
struct TaskQueue;

void FUN_1403ae880(GridCell* cell, float delta);
void FUN_141b503d0(TaskQueue* queue, void (*task)(GridCell*), GridCell* cell, void* extra);
void DAT_1401d3cf0(GridCell* cell);

// Square grid of cell pointers.
struct CellGrid
{
    uint8_t pad00[0x10];
    uint32_t dimension;  // 0x10
    uint32_t pad14;
    GridCell** cells;    // 0x18

    GridCell** GetCell(uint32_t row, uint32_t column) const
    {
        return (row < dimension && column < dimension) ? &cells[row * dimension + column] : 0;
    }

    void FUN_1401d35d0(float delta, TaskQueue* queue);
};

// Updates every cell, either directly or by queueing the update task.
void CellGrid::FUN_1401d35d0(float delta, TaskQueue* queue)
{
    uint32_t count = dimension;
    for (uint32_t row = 0; row < count; ++row)
    {
        for (uint32_t column = 0; column < count; ++column)
        {
            GridCell* cell = *GetCell(row, column);
            if (cell)
            {
                if (queue)
                    FUN_141b503d0(queue, DAT_1401d3cf0, cell, 0);
                else
                    FUN_1403ae880(cell, delta);
            }
        }
    }
}
}   // namespace f4m_1401d35d0

// @f4 0x1401d3690
namespace f4m_1401d3690 {
// src: PC_PDB_2019 0x1401d3690

struct RunAnimationsParams;

class TESObjectCELL
{
public:
	void RunAnimations(const RunAnimationsParams& arParams) const;
};

struct GridCell
{
	TESObjectCELL* pCell;
};

class GridArray
{
public:
	void* pUnknown0;
	void* pUnknown8;
	unsigned int iGridSize;
	unsigned int iUnknown14;
};

class GridCellArray : public GridArray
{
public:
	void RunAnimations(const RunAnimationsParams& arParams) const;

	const GridCell* Get(unsigned int aiX, unsigned int aiY) const
	{
		if (aiX >= iGridSize || aiY >= iGridSize) {
			return 0;
		}
		return &pGridCellA[aiX * iGridSize + aiY];
	}

	GridCell* pGridCellA;
};

void GridCellArray::RunAnimations(const RunAnimationsParams& arParams) const
{
	for (unsigned int uiX = 0; uiX < iGridSize; uiX++) {
		for (unsigned int uiY = 0; uiY < iGridSize; uiY++) {
			TESObjectCELL* pCell = Get(uiX, uiY)->pCell;
			if (pCell) {
				pCell->RunAnimations(arParams);
			}
		}
	}
}
}   // namespace f4m_1401d3690

// @f4 0x1401d3720
namespace f4m_1401d3720 {
// src: PC_PDB_2019 0x1401d3720
class TESObjectLAND
{
public:
    void DrawLandBorder(bool abShow, unsigned int auiColor);
};

class TESObjectCELL
{
public:
    char pad[0x44];
    unsigned char cCellState; // +0x44
    TESObjectLAND* GetLand();
};

class GridArray
{
public:
    void* vtbl;
    char pad08[8];
    unsigned int uiDimension; // +0x10
};

class GridCellArray : public GridArray
{
public:
    TESObjectCELL** ppCells;  // +0x18

    TESObjectCELL** GetCellPtr(unsigned int x, unsigned int y)
    {
        if (x < uiDimension && y < uiDimension)
            return &ppCells[x * uiDimension + y];
        return 0;
    }
    void ShowLandBorders(bool abShow);
};

void GridCellArray::ShowLandBorders(bool abShow)
{
    for (unsigned int x = 0; x < uiDimension; ++x)
    {
        for (unsigned int y = 0; y < uiDimension; ++y)
        {
            TESObjectCELL* pCell = *GetCellPtr(x, y);
            if (pCell && pCell->cCellState == 8)
            {
                TESObjectLAND* pLand = pCell->GetLand();
                if (pLand)
                    pLand->DrawLandBorder(abShow, 0);
            }
        }
    }
}
}   // namespace f4m_1401d3720

// @f4 0x1401d38a0
namespace f4m_1401d38a0 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
};

void FUN_1401d38e0(Object*, unsigned char);

void FUN_1401d38a0(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	--apThis->u20;
	return;
	}
	if (!apThis->u20)
	{
	FUN_1401d38e0(apThis, 1);
	}
	++apThis->u20;
}
}   // namespace f4m_1401d38a0

// @f4 0x1401d3b90
namespace f4m_1401d3b90 {
class TESObjectCELL;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }

    template <class K>
    uint32_t Find(const K& item)
    {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (begin()[i] == item) {
                found = i;
            }
        }
        return found;
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator, class K>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const K& arValue);

// src: PC_PDB_2019 (class name)
struct GridCell {
    TESObjectCELL* pCell;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class GridArray {
public:
    virtual ~GridArray();
    virtual void KillAll();
    virtual bool SetCenter(int32_t x, int32_t y);
    virtual void Shift(int32_t x, int32_t y);  // src: reasoned name
    virtual void MoveItem(uint32_t fromX, uint32_t fromY, uint32_t toX, uint32_t toY);  // src: reasoned name
    virtual void SwapItem(uint32_t aX, uint32_t aY, uint32_t bX, uint32_t bY);  // src: reasoned name
    virtual void ClearItem(uint32_t x, uint32_t y);  // src: reasoned name

    int32_t iWorldX;  // src: reasoned name
    int32_t iWorldY;  // src: reasoned name
    uint32_t uiDimension;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class GridCellArray : public GridArray {
public:
    class QueuedAttach {
    public:
        TESObjectCELL* pCell;  // src: reasoned name
        uint64_t unk08;
        bool operator==(TESObjectCELL* apCell) const { return pCell == apCell; }
    };
    class QueuedDetach {
    public:
        TESObjectCELL* pCell;  // src: reasoned name
        uint64_t unk08;
        bool operator==(TESObjectCELL* apCell) const { return pCell == apCell; }
    };

    GridCell* GetCell(uint32_t x, uint32_t y)
    {
        if (x < uiDimension && y < uiDimension) {
            return &pGridCellA[x * uiDimension + y];
        }
        return 0;
    }

    void ReleaseCell(TESObjectCELL* apCell);

    GridCell* pGridCellA;
    uint32_t CellAttachDetachQueueDisabled;
    BSTArray<QueuedAttach, BSTArrayHeapAllocator> QueuedAttachA;
    BSTArray<QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;
};

extern BSSpinLock DAT_1458d5560;  // AttachDetachQueueLock

// src: PC_PDB_2019 0x1401d3b90
void GridCellArray::ReleaseCell(TESObjectCELL* apCell)
{
    // The queues and the grid are searched with a copy; the parameter itself is handed to RemoveFirstEqual.
    TESObjectCELL* pCell = apCell;
    DAT_1458d5560.Lock();
    if (QueuedAttachA.size) {
        RemoveFirstEqual(QueuedAttachA, apCell);
    }
    if (QueuedDetachA.size) {
        uint32_t found = QueuedDetachA.Find(pCell);
        if (found != 0xFFFFFFFF) {
            QueuedDetachA.RemoveAt(found);
        }
    }
    for (uint32_t x = 0; x < uiDimension; ++x) {
        for (uint32_t y = 0; y < uiDimension; ++y) {
            if (GetCell(x, y)->pCell == pCell) {
                ClearItem(x, y);
            }
        }
    }
    DAT_1458d5560.Unlock();
}
}   // namespace f4m_1401d3b90

// @f4 0x1401d3cf0
namespace f4m_1401d3cf0 {
class TESObjectCELL { public: void UpdateManagedNodes(float); };
extern const float DAT_1458d08b4;

void FUN_1401d3cf0(TESObjectCELL* cell)
{
    if (cell)
        cell->UpdateManagedNodes(DAT_1458d08b4);
}
}   // namespace f4m_1401d3cf0

// @f4 0x1401d3d10
namespace f4m_1401d3d10 {
uint64_t FUN_1403b1af0(uint64_t, uint64_t);
uint64_t FUN_1403b99d0(uint64_t, uint8_t);
uint64_t FUN_1403b46b0(uint64_t);

extern uint64_t DAT_145aa4288;

uint64_t FUN_1401d3d10(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145aa4288;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    FUN_1403b1af0(arg2, value2);
    FUN_1403b99d0(arg2, 1);
    return FUN_1403b46b0(arg2);
}
}   // namespace f4m_1401d3d10

// @f4 0x1401d3d50
namespace f4m_1401d3d50 {
uint64_t FUN_1403b1af0(uint64_t, uint64_t);
uint64_t FUN_1403b99d0(uint64_t, uint8_t);
uint64_t FUN_1403b46b0(uint64_t);

extern uint64_t DAT_145aa4288;

uint64_t FUN_1401d3d50(uint64_t arg1)
{
    const uint64_t value1 = DAT_145aa4288;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    FUN_1403b1af0(arg1, value2);
    FUN_1403b99d0(arg1, 1);
    return FUN_1403b46b0(arg1);
}
}   // namespace f4m_1401d3d50

// @f4 0x1401d3db0
namespace f4m_1401d3db0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401d3db0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d3db0

// @f4 0x1401d3e30
namespace f4m_1401d3e30 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401d3e30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d3e30

// @f4 0x1401d3f00
namespace f4m_1401d3f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401d3f00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d3f00

// @f4 0x1401d3f50
namespace f4m_1401d3f50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401d3f50(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d3f50

// @f4 0x1401d3fd0
namespace f4m_1401d3fd0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401d3fd0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401d3fd0

// @f4 0x1401d3ff0
namespace f4m_1401d3ff0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401d3ff0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401d3ff0
