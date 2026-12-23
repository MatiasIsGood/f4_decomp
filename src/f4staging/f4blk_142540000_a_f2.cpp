// src/f4staging/f4blk_142540000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x14254a4b0
namespace f4m_14254a4b0 {
// A point padded to 16 bytes.  src: f4decomp_symbols.json (NiPoint3A)
class NiPoint3A {
public:
    float x;
    float y;
    float z;
    float w;
};

// A path the pathing code found.  src: f4decomp_symbols.json (BSPathingSolution)
class BSPathingSolution {
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
    bool FindPointOnPath(float afStartParameter, float afDistance, bool abForward, float& arParameter, NiPoint3A& arPoint, float afTolerance) const;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14254a4b0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14254a4b0Functor& functor, uint32_t count, uint32_t itemSize);


// A BSScrapArray<NiPoint3A>.
struct Unknown14254a4b0Array {
    explicit Unknown14254a4b0Array(uint32_t count)
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
        Unknown14254a4b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(NiPoint3A));
    }

    NiPoint3A& AddItem()
    {
        Unknown14254a4b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(NiPoint3A));
        functor.vtable = DAT_142c496c8;
        return static_cast<NiPoint3A*>(allocator.data)[index];
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects the points of a path, one every afIterationDistance along afMaxDist from afStartParameter, to test them
// against a polygon.  src: PC_PDB_2019 0x14254a4b0
class CheckPathAgainstPolygonFunctor {
public:
    CheckPathAgainstPolygonFunctor(const BSPathingSolution& arPath, float afStartParameter, float afMaxDist, float afIterationDistance);

    Unknown14254a4b0Array points;
    const BSPathingSolution* path;
    bool unk28;
};

CheckPathAgainstPolygonFunctor::CheckPathAgainstPolygonFunctor(const BSPathingSolution& arPath, float afStartParameter, float afMaxDist, float afIterationDistance)
    : points(static_cast<uint32_t>(fabsf(afMaxDist) / afIterationDistance) + 2), path(&arPath), unk28(false)
{
    uint32_t count = static_cast<uint32_t>(fabsf(afMaxDist) / afIterationDistance);
    path->ComputeLocationFromParameter(afStartParameter, points.AddItem());
    float parameter = afStartParameter;
    for (uint32_t i = 0; i < count + 1; ++i) {
        arPath.FindPointOnPath(parameter, afIterationDistance, afMaxDist > 0.0f, parameter,points.AddItem(), 1.0f);
    }
}
}   // namespace f4m_14254a4b0
