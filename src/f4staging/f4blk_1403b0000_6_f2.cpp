// src/f4staging/f4blk_1403b0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x1403b6a10
namespace f4m_1403b6a10 {
// A point in world space.
class NiPoint3 {
public:
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap heap block of a BSScrapArray.
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayFunctor {
    const void* const* pVtable;
    BSScrapArrayAllocator* pAllocator;
};

// A dynamic array on the thread's scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& arItem) {
        ScrapArrayFunctor kFunctor;
        kFunctor.pVtable = DAT_142c49db8;
        kFunctor.pAllocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), capacity, sizeof(T));
        kFunctor.pVtable = DAT_142c496c8;
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
        }
    }
};

// The highest point of each 128-unit square of an exterior cell.
struct OBJ_CELL_MAXHEIGHT {
    float fOffset;
    uint8_t cHeights[32 * 32];
};

// The grid position and max height data of an exterior cell.
struct EXTERIOR_DATA {
    int32_t iCellX;
    int32_t iCellY;
    OBJ_CELL_MAXHEIGHT* pMaxHeightData;
};

// A cell: an interior space or one square of a worldspace grid.
class TESObjectCELL {
public:
    int32_t GetDataX() const;
    int32_t GetDataY() const;

    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    EXTERIOR_DATA* GetExteriorData() const { return IsInterior() ? nullptr : pCellDataExterior; }
    bool HasMaxHeightData() const { return !IsInterior() && GetExteriorData()->pMaxHeightData; }
    const uint8_t* GetMaxHeights() const { return HasMaxHeightData() ? GetExteriorData()->pMaxHeightData->cHeights : nullptr; }
    float GetMaxHeightOffset() const { return HasMaxHeightData() ? GetExteriorData()->pMaxHeightData->fOffset : 0.0f; }

    void FindQualifyingMaxHeightLocationsFromPoint(const NiPoint3& arPointC, float afRadiusMinC, float afRadiusMaxC,
                                                   float afHeightMaxC, BSScrapArray<NiPoint3>& arLocationsA) const;

    uint8_t pad00[0x40];
    uint8_t cCellFlags;                    // +0x40, bit 0: interior
    uint8_t pad41[0x50 - 0x41];
    EXTERIOR_DATA* pCellDataExterior;      // +0x50
};

// Collects the centres of the cell's 128-unit squares whose max height is at most afHeightMaxC and that lie
// between afRadiusMinC and afRadiusMaxC of the point (in the XY plane).
// src: PC_PDB_2019 0x1403b6a10
void TESObjectCELL::FindQualifyingMaxHeightLocationsFromPoint(const NiPoint3& arPointC, float afRadiusMinC,
                                                              float afRadiusMaxC, float afHeightMaxC,
                                                              BSScrapArray<NiPoint3>& arLocationsA) const {
    const uint8_t* pHeights = GetMaxHeights();
    if (pHeights) {
        const float fOffset = GetMaxHeightOffset();
        for (uint32_t i = 0; i < 32; ++i) {
            const float fX = (float)(GetDataX() << 12) + 64.0f + (float)(i * 128);
            for (uint32_t j = 0; j < 32; ++j) {
                const float fY = (float)(GetDataY() << 12) + 64.0f + (float)(j * 128);
                const float fZ = (float)(uint32_t)(pHeights[i * 32 + j] << 7) + fOffset;
                if (fZ <= afHeightMaxC) {
                    const float fDX = fX - arPointC.x;
                    const float fDY = fY - arPointC.y;
                    float fDistSq = fDX * fDX;
                    fDistSq += fDY * fDY;
                    const float fDistance = sqrtf(fDistSq);
                    if (fDistance >= afRadiusMinC && fDistance <= afRadiusMaxC) {
                        arLocationsA.Add(NiPoint3(fX, fY, fZ));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1403b6a10
