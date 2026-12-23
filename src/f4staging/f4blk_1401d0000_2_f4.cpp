// src/f4staging/f4blk_1401d0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1401d2f40
namespace f4m_1401d2f40 {
class TESObjectCELL { char cellData[0x44]; public: unsigned char cCellState; };
extern void FUN_1400244d0(BSSpinLock *self, char const * __formal);
extern unsigned int FUN_141b10d80(BSTArrayBase *self, void * arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize);
extern bool FUN_1401d4370(void * arArray, class TESObjectCELL * const & arValue);
extern void FUN_1403bfe60(TESObjectCELL *self, bool abDetachHavok, bool abDetachingDuringCellUnload);

struct GridCell { TESObjectCELL* pCell; };
class GridCellArray;
struct GridMethods {
    void (*operations[6])();
    void (*ClearTileExtraPair)(GridCellArray*, unsigned, unsigned);
};
class GridArray {
protected:
    GridMethods* methods;
    int centerX, centerY;
    unsigned gridSize;
};
template<class T> struct GridQueue {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    unsigned Find(const T& item) const {
        unsigned found = ~0u;
        for (unsigned i = 0; i < array.size && found == ~0u; ++i)
            if (static_cast<T*>(allocator.data)[i].cell == item.cell)
                found = i;
        return found;
    }
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned index = FUN_141b10d80(&array, &functor, allocator.capacity, sizeof(T));
        if (index != ~0u) new (static_cast<T*>(allocator.data) + index) T(item);
    }
};
class GridCellArray : public GridArray {
    struct QueuedAttach { TESObjectCELL* cell; };
    struct QueuedDetach { TESObjectCELL* cell; unsigned flags; };
    GridCell* pGridCellA;
    unsigned CellAttachDetachQueueDisabled;
    GridQueue<QueuedAttach> QueuedAttachA;
    GridQueue<QueuedDetach> QueuedDetachA;
    unsigned GetGridDimension() const { return gridSize; }
    GridCell* Get(unsigned x, unsigned y) const {
        unsigned dimension = GetGridDimension();
        if (x >= dimension || y >= dimension) return nullptr;
        return &pGridCellA[GetGridDimension() * x + y];
    }
public:
    void Detach(unsigned, unsigned);
};
extern bool DAT_1436d9b78;
extern BSSpinLock DAT_1458d5560;

// src: PC_PDB_2019 0x1401d2f40
void GridCellArray::Detach(unsigned aiX, unsigned aiY)
{
    GridCell* gridCell = Get(aiX, aiY);
    if (gridCell->pCell) {
        if (DAT_1436d9b78 && !CellAttachDetachQueueDisabled) {
            BSAutoLock<BSSpinLock> guard(DAT_1458d5560);
            if (gridCell->pCell->cCellState == 8) {
                QueuedDetach item = { gridCell->pCell, 0 };
                if (QueuedDetachA.Find(item) == ~0u)
                    QueuedDetachA.Add(item);
            } else {
                FUN_1401d4370(&QueuedAttachA, gridCell->pCell);
            }
        } else {
            FUN_1403bfe60(gridCell->pCell, true, false);
        }
        methods->ClearTileExtraPair(this, aiX, aiY);
    }
}
}   // namespace f4m_1401d2f40
