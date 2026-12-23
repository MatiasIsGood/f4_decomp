// src/f4staging/f4blk_1411e0000_5_f4_mbstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1411e5170
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411e5170 {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
inline NiPoint3 CopyPosition(const NiPoint3& from) {
    NiPoint3 position;
    position.x = from.x;
    position.y = from.y;
    position.z = from.z;
    return position;
}
inline NiPoint3& AssignPosition(NiPoint3& dst, const NiPoint3& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}
struct FindTriangleForLocationFilter {};
struct FindTriangleForLocationWaterFilter : FindTriangleForLocationFilter {
    char filterParameters[32];
    FindTriangleForLocationWaterFilter(float, unsigned char, float, float) throw();
};
class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short, const NiPoint3&, float&) const throw();
};
struct BSNavmeshInfo {
    char navigationData[64];
    BSNavmesh* pNavMesh;
    BSNavmesh* GetNavMesh() const { return pNavMesh; }
};
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    class BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation() throw();
    BSPathingLocation& operator=(const BSPathingLocation&) throw();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter&) throw();
    bool HasNavMeshData() const throw();
    void ClearTriangleData() throw();
};
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    long refCount;
    char startAndGoal[0x4c];
    BSPathingLocation goalLocation;
    char pathAttributes[0x3c];
    float fHeight;
    char traversalData[0x14];
    unsigned char ucTraversalFlags;
    unsigned char GetTraversalFlags() const { return ucTraversalFlags; }
    BSPathingLocation& GetGoalLocation() { return goalLocation; }
    char movementData[0x6b];
    float goalHeight;
};
class BSPathingSolution {
public:
    char pathData[0xad];
    bool bRequestGoalUnused;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pObject;
        T* old = pObject;
        if (next != old) {
            if (next) _InterlockedIncrement(&next->refCount);
            pObject = next;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
        return *this;
    }
};
struct PathNodeArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct CombatRayCastPath {
    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSPathingLocation StartLocation, EndLocation;
    unsigned eResult;
    PathNodeArray PathNodeArrayData;
    CombatRayCastPath() throw() : eResult(1) {}
};
class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void Update();
    virtual void Build();
    virtual float GetGoalRadius() const;
    float QueryGoalRadius() const { return GetGoalRadius(); }
    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    char builderState[0x68];
    CombatPathBuilder(const BSTSmartPointer<CombatPathingRequest>&, const BSTSmartPointer<BSPathingSolution>&) throw();
};
class CombatPathBuilderStandard : public CombatPathBuilder {
public:
    BSPathingLocation GoalLocation;
    NiPoint3 GoalRadiusLocation;
    float fGoalRadiusOverride;
    CombatRayCastPath RayCastPathArray[2];
    CombatPathBuilderStandard(const BSTSmartPointer<CombatPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution) throw();
};
class WaterQuery {
public:
    virtual void PathingSlot0();
    virtual void PathingSlot1();
    virtual void PathingSlot2();
    virtual void PathingSlot3();
    virtual void PathingSlot4();
    virtual void PathingSlot5();
    virtual void PathingSlot6();
    virtual void PathingSlot7();
    virtual void PathingSlot8();
    virtual float GetWaterHeight(const BSPathingLocation&) const;
};
struct PathingSystem {
    char state[0x38];
    WaterQuery water;
};
extern PathingSystem* DAT_1458cd038;
extern const float DAT_142c4b1c4, DAT_142c52e94;
extern NiPoint3 DAT_145c08da0;
class CombatUtilities {
public:
    static float CalculatePathingDistanceSquared(const NiPoint3&, const NiPoint3&, float, float) throw();
};
// src: PC_PDB_2019 0x1411e5170
CombatPathBuilderStandard::CombatPathBuilderStandard(const BSTSmartPointer<CombatPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution) throw()
    : CombatPathBuilder(arspRequest, arspSolution), GoalRadiusLocation(CopyPosition(DAT_145c08da0)), fGoalRadiusOverride(-1.0f) {
    RayCastPathArray[0].spRequest = spRequest;
    RayCastPathArray[1].spRequest = spRequest;
    BSPathingLocation& goal = spRequest.pObject->GetGoalLocation();
    WaterQuery& water = DAT_1458cd038->water;
    FindTriangleForLocationWaterFilter filter(water.GetWaterHeight(goal), spRequest.pObject->GetTraversalFlags(), 0, DAT_142c4b1c4);
    goal.ResolveNavMeshInfo(filter);
    GoalLocation = spRequest.pObject->goalLocation;
    AssignPosition(GoalRadiusLocation, GoalLocation.Location);
    NiPoint3 goalNavmeshLocation = CopyPosition(GoalRadiusLocation);
    if (GoalLocation.HasNavMeshData() && GoalLocation.pNavMesh->GetNavMesh()->ComputeTriangleZForLocation(GoalLocation.usTriangle, goalNavmeshLocation, goalNavmeshLocation.z)) {
        float radius = QueryGoalRadius();
        float height = spSolution.pObject->bRequestGoalUnused ? DAT_142c52e94 : spRequest.pObject->goalHeight;
        if (CombatUtilities::CalculatePathingDistanceSquared(goalNavmeshLocation, GoalRadiusLocation, spRequest.pObject->fHeight, height) >= radius * radius) {
            spRequest.pObject->goalLocation.ClearTriangleData();
            GoalLocation.ClearTriangleData();
        }
    }
}
}   // namespace f4m_1411e5170
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
