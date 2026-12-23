// src/f4staging/f4blk_140490000_7_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x1404974f0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1404974f0 {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T, class HandleType>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int N, int M>
class BSUntypedPointerHandle {};

class TESObjectREFR;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(Allocator::data);
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(Allocator::data) + size;
    }

    template <class F>
    void ForEach(F& functor)
    {
        for (T* it = begin(), *itEnd = end(); it != itEnd; ++it) {
            if (functor(*it) != BSContainer::kContinue)
                return;
        }
    }
};

struct LOADED_CELL_DATA;

class TESObjectCELL : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    LOADED_CELL_DATA* pCellLoaded;
};

class TESWorldSpace : public TESForm {
public:
    bool GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const;
    bool GetFlightMaxHeightAtPoint(const NiPoint3& aPoint, float afRadius, float& afOutMaxHeight) const;

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    TESObjectCELL* pSkyCell;
};

struct FlightAvoidAreaCheckFunctor {
    FlightAvoidAreaCheckFunctor(const NiPoint3& aPos, float afRadius, float& afMaxHeight)
        : pos(aPos), fRadius(afRadius), fMaxHeight(afMaxHeight)
    {
    }

    BSContainer::ForEachResult FUN_14049bc10(const ObjectRefHandle& aHandle) const;
    BSContainer::ForEachResult operator()(const ObjectRefHandle& aHandle) const { return FUN_14049bc10(aHandle); }

    const NiPoint3& pos;
    float fRadius;
    float& fMaxHeight;
};

struct LOADED_CELL_DATA {
    uint64_t unk00[45];
    BSTArray<ObjectRefHandle> FlightAvoidAreas;
};

// src: PC_PDB_2019 0x1404974f0
bool TESWorldSpace::GetFlightMaxHeightAtPoint(const NiPoint3& aPoint, float afRadius, float& afOutMaxHeight) const
{
    bool bResult = true;
    int iRadius = ((unsigned int)afRadius + 127) & ~127;
    int iX = (int)aPoint.x;
    int iMinX = iX - iRadius;
    int iMaxX = iX + iRadius;
    int iY = (int)aPoint.y;
    int iMinY = iY - iRadius;
    int iMaxY = iY + iRadius;
    NiPoint3 pos((float)iMinX, (float)iMinY, aPoint.z);
    while (!(pos.y > (float)iMaxY)) {
        while (!(pos.x > (float)iMaxX)) {
            float fheight;
            if (GetMaxHeightAtPoint(pos, fheight)) {
                if (fheight > afOutMaxHeight)
                    afOutMaxHeight = fheight;
            } else {
                bResult = false;
            }
            if (pSkyCell) {
                LOADED_CELL_DATA* pLoaded = pSkyCell->pCellLoaded;
                FlightAvoidAreaCheckFunctor flightAvoidAreaCheckFunctor(pos, afRadius, afOutMaxHeight);
                if (pLoaded)
                    pLoaded->FlightAvoidAreas.ForEach(flightAvoidAreaCheckFunctor);
            }
            pos.x += 128.0f;
        }
        pos.x = (float)iMinX;
        pos.y += 128.0f;
    }
    return bResult;
}
}   // namespace f4m_1404974f0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
