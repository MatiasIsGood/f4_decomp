// src/f4staging/f4blk_140d40000_0_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140d40eb0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d40eb0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern uint32_t DAT_14378f020;   // most cells to preload
extern int32_t DAT_14378f008;    // preload grid width
extern float DAT_142c48d60;      // 1.0f

// BSTArrayBase::AddUninitialized (0x141b10d80), called by its address because the shared header does not declare it
// as non-throwing. The array base is passed as the first argument.
uint32_t FUN_141b10d80(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCapacity, uint32_t auiItemSize) throw();   // Q14: throw() so the allocator functor needs no unwinding; the game's function has no exception frame

template <class T>
struct BSTPointDefaultOps {};

template <class T, class Ops = BSTPointDefaultOps<T> >
struct BSTPoint2
{
    BSTPoint2(T aX, T aY) : x(aX), y(aY) {}
    BSTPoint2(const BSTPoint2& arOther) : x(arOther.x), y(arOther.y) {}
    bool operator==(const BSTPoint2& arOther) const { return x == arOther.x && y == arOther.y; }

    T x;
    T y;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = uint32_t(-1);
        for (uint32_t i = 0; i < size && uiIndex == uint32_t(-1); ++i)
        {
            if (static_cast<const T*>(this->data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return FUN_141b10d80(this, functor, this->capacity, sizeof(T));
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESObjectCELL;

class TES
{
public:
    TESObjectCELL* GetGridCellCell(int32_t aiX, int32_t aiY);
};

extern TES* DAT_145aa4288;   // the TES singleton

typedef BSTPoint2<int32_t> CellCoord;

static __forceinline float Floor(float afValue)
{
    float fWhole = static_cast<float>(static_cast<int32_t>(afValue));
    return afValue - fWhole >= 0.0f ? fWhole : fWhole - DAT_142c48d60;
}

namespace {

// src: PC_PDB_2019 0x140d40eb0
void PreloadCellAtLocation(const NiPoint3& arLocation, BSScrapArray<CellCoord>& aOutCoordsA)
{
    const uint32_t uiMaxCells = DAT_14378f020;
    if (aOutCoordsA.size >= uiMaxCells)
        return;

    float fY = Floor(arLocation.y);
    float fX = Floor(arLocation.x);
    int32_t iCellX = static_cast<int32_t>(fX) >> 12;
    int32_t iCellY = static_cast<int32_t>(fY) >> 12;
    if (DAT_145aa4288->GetGridCellCell(iCellX, iCellY) || aOutCoordsA.Find(CellCoord(iCellX, iCellY)) != uint32_t(-1))
        return;

    int32_t iGridWidth = DAT_14378f008;
    if (iGridWidth > 1)
    {
        int32_t iStartX = iCellX - 1;
        int32_t iStartY = iCellY - 1;
        for (int32_t iX = iStartX; iX < iStartX + iGridWidth; ++iX)
        {
            if (aOutCoordsA.size >= uiMaxCells)
                break;
            for (int32_t iY = iStartY; iY < iStartY + iGridWidth; ++iY)
            {
                if (aOutCoordsA.size >= uiMaxCells)
                    break;
                if (!DAT_145aa4288->GetGridCellCell(iX, iY) && aOutCoordsA.Find(CellCoord(iX, iY)) == uint32_t(-1))
                    aOutCoordsA.Add(CellCoord(iX, iY));
            }
        }
    }
    else if (aOutCoordsA.Find(CellCoord(iCellX, iCellY)) == uint32_t(-1))
    {
        aOutCoordsA.Add(CellCoord(iCellX, iCellY));
    }
}

}
}   // namespace f4m_140d40eb0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
