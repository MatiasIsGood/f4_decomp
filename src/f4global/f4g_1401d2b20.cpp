#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <string.h>

// src: PC_PDB_2019 0x1401d2b20

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* memoryManager, uint32_t* initState);
void* FUN_141b0efd0(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141c91e10(const Setting& setting);

struct GameHeap
{
};

static const GameHeap gameHeap = GameHeap();

inline void* operator new[](size_t size, GameHeap)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline void operator delete[](void*, GameHeap)
{
}

struct GridCell;

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float x;
    float y;
    float z;
};

template <class T>
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

class GridArray
{
public:
    GridArray();
    virtual void Detach(uint32_t x, uint32_t y);

    int32_t iWorldX;
    int32_t iWorldY;
    uint32_t uiLength;
};

class GridCellArray : public GridArray
{
public:
    struct QueuedAttach
    {
        uint32_t x;
        uint32_t y;
    };
    struct QueuedDetach
    {
        uint32_t x;
        uint32_t y;
    };

    GridCellArray();
    virtual void Detach(uint32_t x, uint32_t y);

    GridCell** pGridCellA;
    uint32_t CellAttachDetachQueueDisabled;
    HeapArray<QueuedAttach> QueuedAttachA;
    HeapArray<QueuedDetach> QueuedDetachA;
    NiPoint3 WorldCenter;
    bool bLandAttached;
};

GridCellArray::GridCellArray()
{
    uint32_t& gridsToLoad = uGridsToLoad.uValue.u;
    if (gridsToLoad < 5)
    {
        gridsToLoad = 5;
        FUN_141c91e10(uGridsToLoad);
    }
    else if ((gridsToLoad & 1) == 0)
    {
        ++gridsToLoad;
        FUN_141c91e10(uGridsToLoad);
    }
    uiLength = uGridsToLoad.uValue.u;
    pGridCellA = new (gameHeap) GridCell*[uGridsToLoad.uValue.u * uGridsToLoad.uValue.u];
    memset(pGridCellA, 0, sizeof(GridCell*) * uiLength * uiLength);
    memset(&WorldCenter, 0, sizeof(WorldCenter));
    CellAttachDetachQueueDisabled = 0;
    bLandAttached = false;
}
