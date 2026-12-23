// src/f4staging/f4blk_141150000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141159590
namespace f4m_141159590 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A position on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);

    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path should end.  src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown141159590Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown141159590Functor {
    const void* const* vtable;
    Unknown141159590Allocator* allocator;
};

// A BSTArray<BSPathingGoal, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown141159590Array {
    // Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
    // src: PC_PDB_2019 0x141159590 (BSTArray<BSPathingGoal,BSScrapArrayAllocator>::Add)
    uint32_t FUN_141159590(const BSPathingGoal& aValue);

    Unknown141159590Allocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown141159590Array::FUN_141159590(const BSPathingGoal& aValue)
{
    Unknown141159590Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSPathingGoal));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSPathingGoal*>(allocator.data) + index) BSPathingGoal(aValue);
    }
    return index;
}
}   // namespace f4m_141159590
