// src/f4staging/f4blk_1403b0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <math.h>
#include <atomic>

// @f4 0x1403bc730
namespace f4m_1403bc730 {
// Integer bounds of a cell in world units.
struct CellRect {
    int left;
    int top;
    int right;
    int bottom;
};

// The grid position of an exterior cell.
struct ExteriorData {
    int cellX;
    int cellY;
};

bool FUN_1400f75a0(const CellRect& rect, const NiPoint3& start, const NiPoint3& end, NiPoint3& hit);

extern const float DAT_142c48d60;

// Rounds down and converts to a cell index (4096 units per cell).
inline int ToCellIndex(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    return static_cast<int>(value - whole >= 0.0f ? whole : whole - DAT_142c48d60) >> 12;
}

// Tests whether value lies between the two bounds, in either order.
inline bool IsBetween(float value, float to, float from)
{
    if (from < to) {
        return value >= from && value <= to;
    }
    return value <= from && value >= to;
}

struct Cell {
    uint8_t unk00[0x40];
    uint16_t cellFlags;
    uint8_t unk42[0x0e];
    ExteriorData* exterior;

    bool FUN_1403bc730(const NiPoint3& start, const NiPoint3& end);
};

bool Cell::FUN_1403bc730(const NiPoint3& start, const NiPoint3& end)
{
    int cellX;
    int cellY;
    if (!(cellFlags & 1) && exterior) {
        cellX = exterior->cellX;
        cellY = exterior->cellY;
    } else {
        cellX = 0;
        cellY = 0;
    }
    if (ToCellIndex(start.x) == cellX && ToCellIndex(start.y) == cellY) {
        return true;
    }
    if (ToCellIndex(end.x) == cellX && ToCellIndex(end.y) == cellY) {
        return true;
    }
    NiPoint3 hit;
    CellRect rect;
    rect.left = cellX << 12;
    rect.bottom = cellY << 12;
    rect.right = rect.left + 0x1000;
    rect.top = rect.bottom + 0x1000;
    if (!FUN_1400f75a0(rect, start, end, hit)) {
        return false;
    }
    if (!IsBetween(hit.x, end.x, start.x)) {
        return false;
    }
    if (!IsBetween(hit.y, end.y, start.y)) {
        return false;
    }
    return true;
}
}   // namespace f4m_1403bc730

// @f4 0x1403bc8e0
namespace f4m_1403bc8e0 {
// src: PC_PDB_2019 0x1403bc8e0

class ExtraDataList;
class TESObjectLAND;
class TESObjectREFR;
class NavMeshArray;
class TESWorldSpace;
class LOADED_CELL_DATA;
class BGSLightingTemplate;

namespace BGSWaterCollisionManager {
    class AutoWater;
    class BGSWaterUpdateI;
}

class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();

    BSFixedString fullName;
};

struct EXTERIOR_DATA {
    int32_t iCellX;
    int32_t iCellY;
    uint32_t uiLandHideFlags;
    void* pAttachPoints;
    uint32_t uiExteriorFlags;
    float fWorldX;
    float fWorldY;
};

struct INTERIOR_DATA;

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t m_allocState;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    uint32_t m_size;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIdx;
    typename Traits::entry_type* m_sentinel;
    uint64_t m_allocator;
    typename Traits::entry_type* m_entries;
};

template <class K, class HashPolicy>
class BSTSet : public BSTScatterTableBase<
    BSTScatterTableTraits<
        K,
        void*,
        BSTScatterTableDefaultKVStorage,
        HashPolicy,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, void*, BSTScatterTableDefaultKVStorage> >,
        8
    >
> {
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }
    float GetDistanceFromPoint(const NiPoint3& aPos);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    union {
        void* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTSet<
        BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultHashPolicy<
            BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>
        >
    > WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        uint32_t iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

// src: PC_PDB_2019 0x1403bc8e0
float TESObjectCELL::GetDistanceFromPoint(const NiPoint3& aPos) {
    float fMinX;
    float fMinY;
    if (!IsInteriorCell() && pCellDataExterior) {
        fMinX = pCellDataExterior->fWorldX;
        fMinY = pCellDataExterior->fWorldY;
    } else {
        fMinX = 0.0f;
        fMinY = 0.0f;
    }

    float fMaxX = fMinX + 4096.0f;
    float fMaxY = fMinY + 4096.0f;
    if (aPos.x < fMinX) {
        if (aPos.y > fMaxY) {
            float dx = aPos.x - fMinX;
            float dy = aPos.y - fMaxY;
            return sqrtf(dx * dx + dy * dy);
        } else if (aPos.y < fMinY) {
            float dx = aPos.x - fMinX;
            float dy = aPos.y - fMinY;
            return sqrtf(dx * dx + dy * dy);
        } else {
            return fMinX - aPos.x;
        }
    } else if (aPos.x > fMaxX) {
        if (aPos.y > fMaxY) {
            float dx = aPos.x - fMaxX;
            float dy = aPos.y - fMaxY;
            return sqrtf(dx * dx + dy * dy);
        } else if (aPos.y < fMinY) {
            float dx = aPos.x - fMaxX;
            float dy = aPos.y - fMinY;
            return sqrtf(dx * dx + dy * dy);
        } else {
            return fMinX - aPos.x;
        }
    } else {
        if (aPos.y > fMaxY) {
            return aPos.y - fMaxY;
        } else if (aPos.y < fMinY) {
            return fMinY - aPos.y;
        } else {
            return 0.0f;
        }
    }
}
}   // namespace f4m_1403bc8e0

// @f4 0x1403bcd10
namespace f4m_1403bcd10 {
// addr: 0x1403bcd10
// src: PC_PDB_2019 0x1403bcd10
// src: public symbol name, PC_PDB_2019 0x1403bcd10

class SubObj_1403bcd10 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int GetValue();
};

bool ByteAt28HasMaskBitsWith27(const unsigned char* p);
bool FUN_140493160(void* world);
bool FUN_1404931a0(void* world);
void* FUN_1400436a0(void* extraList, unsigned char type);

union CellFlags_1403bcd10 {
    unsigned char raw;
    struct {
        unsigned char interior : 1;
        unsigned char unknown1 : 1;
        unsigned char unknown2 : 1;
        unsigned char rest : 5;
    } bits;
};

class TESObjectCELL_1403bcd10 {
public:
    bool FUN_1403bcd10();
    char pad0[0x10];
    unsigned int formFlags;
    char pad1[0x20 - 0x14];
    SubObj_1403bcd10 sub;
    char pad2[0x40 - 0x28];
    CellFlags_1403bcd10 cellFlags;
    char pad3[0x48 - 0x41];
    void* extraList;
    char pad4[0x58 - 0x50];
    const unsigned char* pLoaded;
    float fWait;
    char pad5[0x80 - 0x64];
    int loadState;
    char pad6[0xc8 - 0x84];
    void* worldSpace;
};

bool TESObjectCELL_1403bcd10::FUN_1403bcd10()
{
    if (loadState != 0)
        goto fail;
    if (pLoaded) {
        if (ByteAt28HasMaskBitsWith27(pLoaded))
            goto fail;
    }
    bool b = false;
    if (cellFlags.raw & 4)
        b = true;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    bool interior = cellFlags.bits.interior;
    if (interior)
        b = !b;
    if (b)
        goto fail;
    if (!interior) {
        if (worldSpace) {
            if (FUN_140493160(worldSpace))
                goto fail;
        }
    }
    if (cellFlags.bits.interior) {
        if (formFlags & 0x80000)
            goto fail;
    } else if (worldSpace && FUN_1404931a0(worldSpace)) {
        goto fail;
    }
    if (cellFlags.bits.interior) {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        unsigned char f = cellFlags.raw;
        unsigned char g = f >> 1;
        if ((g & 1) && (g & 1))
            goto fail;
    }
    if (sub.GetValue())
        goto fail;
    if (FUN_1400436a0(extraList, 8))
        goto fail;
    if (FUN_1400436a0(extraList, 0x56))
        goto fail;
    if (FUN_1400436a0(extraList, 3))
        goto fail;
    if (FUN_1400436a0(extraList, 7))
        goto fail;
    return 2147483648.0f <= fWait;
fail:
    return false;
}
}   // namespace f4m_1403bcd10
