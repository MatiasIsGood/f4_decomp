// src/f4staging/f4blk_140790000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <float.h>

// @f4 0x140794940
namespace f4m_140794940 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140794940Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BSNavmeshInfo;
class BSPathingCell;

// A point.  src: PC_PDB_2019 (layout)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A place on the navmeshes.  src: PC_PDB_2019 BSPathingLocation (layout), f4decomp_symbols.json (copy constructor)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path search should end.  src: PC_PDB_2019 BSPathingGoal (layout)
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// A BSTArray<BSPathingGoal, BSTArrayHeapAllocator>.
class Unknown140794940Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::Add  src: PC_PDB_2019 0x140794940
    uint32_t FUN_140794940(const BSPathingGoal& aValue);
};

// Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
uint32_t Unknown140794940Array::FUN_140794940(const BSPathingGoal& aValue)
{
    Unknown140794940Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingGoal));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSPathingGoal*>(data) + index) BSPathingGoal(aValue);
    }
    return index;
}

}   // namespace f4m_140794940

// @f4 0x140794ac0
namespace f4m_140794ac0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 DAT_145c08da0;

class BSPathingLocation;
extern void FUN_142488da0(BSPathingLocation*);
class BSPathingLocation {
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
public:
    unsigned char uiClientData;
};
class BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
public:
    BSPathingGoal() : TargetPoint(DAT_145c08da0), fTargetAngleTolerance(FLT_MAX) {
        FUN_142488da0(&Location);
        fZDelta = FLT_MAX;
        fGoalRadius = FLT_MAX;
        fNormalizedSpeedAtGoal = 0.0f;
        Location.uiClientData = 0;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};
template<>
// src: PC_PDB_2019 0x140794ac0
void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    BSPathingGoal* next = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingGoal;
}
}   // namespace f4m_140794ac0
