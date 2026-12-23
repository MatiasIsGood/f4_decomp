// src/f4staging/f4blk_142480000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14248de30
namespace f4m_14248de30 {
// src: PC_PDB_2019 0x14248de30
// bool BSPathing::CheckLineOfSight(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
//     BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter)
// Walks the navmesh triangles along the straight line from the start location towards the goal and reports whether
// the goal is reachable; the point where the walk stopped is returned through apReturnIntersectionLocation.

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class BSNavmesh {
public:
    virtual void DeleteThis(uint32_t flags);  // slot 0: deleting destructor

    long refCount;  // 08
};

class BSNavmeshInfo;

template <class T>
struct NavmeshPointer {
    T* object;

    NavmeshPointer() : object(0) {}

    ~NavmeshPointer() {
        if (object) {
            Release(object);
        }
    }

    static void Release(T* pointer) {
        if (_InterlockedDecrement(&pointer->refCount) == 0) {
            pointer->DeleteThis(1);
        }
    }
};

class BSPathingLocation {
public:
    NiPoint3 Location;     // 00
    uint8_t unknown0c[0x24];
};

BSPathingLocation* FUN_1424890c0(BSPathingLocation* location, const NiPoint3& position, const BSNavmeshInfo* info, uint16_t triangle);  // BSPathingLocation::BSPathingLocation
void FUN_1424891c0(BSPathingLocation* location);                                                     // BSPathingLocation::~BSPathingLocation
BSPathingLocation* FUN_1424891f0(BSPathingLocation* location, const BSPathingLocation* other);        // BSPathingLocation::operator=
bool FUN_1424898f0(BSPathingLocation* location, NavmeshPointer<BSNavmesh>& navmesh, uint16_t& triangle);  // GetNavMeshAndTriangle
bool FUN_142489a90(BSPathingLocation* location);                                                     // ResolveNavMeshInfo
const BSNavmeshInfo* FUN_1424acdf0(BSNavmesh* navmesh);

// A point on one triangle of a navmesh.
struct NavmeshTriangleLocation {
    BSNavmesh* navmesh;    // 00
    uint16_t triangle;     // 08
    uint16_t padding0a;
    uint32_t padding0c;
    int32_t edge;          // 10
    uint32_t padding14;
    NiPoint3 position;     // 18
    uint32_t padding24;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;       // 00
    void* data;            // 08
    uint32_t capacity;     // 10
};

void FUN_141b10d00(BSTArrayBase* base);                                                              // BSTArrayBase::BSTArrayBase
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);  // InitialReserve
void FUN_141b10fc0(BSTArrayBase* base);                                                              // BSTArrayBase::~BSTArrayBase
void FUN_141b114b0(BSScrapArrayAllocator* allocator);                                                // BSScrapArrayAllocator::Deallocate

struct NavmeshKeepArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    NavmeshKeepArray() {
        allocator.scrapHeap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, 32, sizeof(NavmeshPointer<BSNavmesh>));
    }

    ~NavmeshKeepArray() {
        NavmeshPointer<BSNavmesh>* items = static_cast<NavmeshPointer<BSNavmesh>*>(allocator.data);
        if (items) {
            uint32_t size = base.size;
            for (uint32_t index = 0; index < size; ++index) {
                items->~NavmeshPointer<BSNavmesh>();
                ++items;
            }
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

namespace BSPathing {
class CheckLineOfSightFilter;
}

struct RayCast {
    NavmeshTriangleLocation* start;   // 00
    const NiPoint3* goal;             // 08
};

struct TraverseAdapter {
    NavmeshKeepArray* keepMeshes;     // 00
};

struct FindMatchingEdgeFunctor {
    BSPathing::CheckLineOfSightFilter* filter;  // 00
};

bool FUN_142495f60(RayCast* ray, TraverseAdapter* adapter, FindMatchingEdgeFunctor* functor, NavmeshTriangleLocation* end);

class BSPathingSystem {
public:
    bool FUN_14248de30(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
        BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter);
};

bool BSPathingSystem::FUN_14248de30(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
    BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter) {
    AllocationContextScope context;
    context.Enter(0x47);
    bool clear = false;
    if (apReturnIntersectionLocation) {
        FUN_1424891f0(apReturnIntersectionLocation, &aStartLocation);
    }
    if (FUN_142489a90(&aStartLocation)) {
        NavmeshPointer<BSNavmesh> spmesh;
        uint16_t ustri = 0xffff;
        if (FUN_1424898f0(&aStartLocation, spmesh, ustri)) {
            NavmeshTriangleLocation startLoc;
            startLoc.navmesh = spmesh.object;
            startLoc.triangle = ustri;
            startLoc.edge = -1;
            startLoc.position = aStartLocation.Location;
            RayCast rayCast = { &startLoc, &aGoalLocation };
            NavmeshKeepArray keepMeshes;
            TraverseAdapter traverseAdapter = { &keepMeshes };
            FindMatchingEdgeFunctor findMatchingEdgeFunctor = { apFilter };
            NavmeshTriangleLocation hitLoc;
            clear = FUN_142495f60(&rayCast, &traverseAdapter, &findMatchingEdgeFunctor, &hitLoc);
            if (apReturnIntersectionLocation) {
                BSPathingLocation endLoc;
                FUN_1424891f0(apReturnIntersectionLocation, FUN_1424890c0(&endLoc, hitLoc.position, FUN_1424acdf0(hitLoc.navmesh), hitLoc.triangle));
                FUN_1424891c0(&endLoc);
            }
        }
    }
    context.Leave();
    return clear;
}
}   // namespace f4m_14248de30
