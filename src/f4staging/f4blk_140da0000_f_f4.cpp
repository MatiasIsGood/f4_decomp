// src/f4staging/f4blk_140da0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140daf160
namespace f4m_140daf160 {
// src: PC_PDB_2019 0x140daf160

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope {
    int32_t iPrevious;

    AllocationContextScope(int32_t aiContext) {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }

    ~AllocationContextScope() {
        DAT_146a8c9c0 = iPrevious;
    }
};

class BSPathingRequest;
struct BSTSmartPointerIntrusiveRefCount;
class BSPathingAvoidNodeArray;
class TESWorldSpace;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;
    uint32_t uiPad0C;
};

class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t unk1B;
    uint32_t uiPad1C;
};

class TESObjectCELL : public TESForm {
};

class TESWorldSpace : public TESForm {
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESWorldSpace* GetWorldspace();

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
    TESObjectCELL* pParentCell;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            BSHandleRefObject* pRef = static_cast<BSHandleRefObject*>(m_pObject);
            if ((_InterlockedDecrement(&pRef->uiRefCount) & 0x3ff) == 0) {
                pRef->DeleteThis();
            }
        }
    }

    T* m_pObject;
};

class Actor : public TESObjectREFR {
public:
    bool GetControllingActor(NiPointer<Actor>& arActor);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                      const NiPoint3& aGoalLocation,
                      TESObjectCELL* apCell,
                      TESWorldSpace* apWorldSpace,
                      float afTargetRadius,
                      BSPathingAvoidNodeArray* apAvoidNodes,
                      bool abWalkingExitsOnly);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                      const NiPoint3& aGoalLocation,
                      TESForm* apSpace,
                      float afTargetRadius,
                      BSPathingAvoidNodeArray* apAvoidNodes,
                      bool abWalkingExitsOnly);
};

void Actor::BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                         const NiPoint3& aGoalLocation,
                         TESForm* apSpace,
                         float afTargetRadius,
                         BSPathingAvoidNodeArray* apAvoidNodes,
                         bool abWalkingExitsOnly) {
    AllocationContextScope kScope(0x4a);

    TESObjectCELL* pCell = 0;
    TESWorldSpace* pWorld = 0;
    if (!apSpace) {
        pCell = pParentCell;
        pWorld = GetWorldspace();
    } else if (apSpace->cFormType == 0x3f) {
        pCell = static_cast<TESObjectCELL*>(apSpace);
    } else if (apSpace->cFormType == 0x4a) {
        pWorld = static_cast<TESWorldSpace*>(apSpace);
    }

    NiPointer<Actor> spactor;
    GetControllingActor(spactor);
    spactor.m_pObject->BuildRequest(aspRequest, aGoalLocation, pCell, pWorld, afTargetRadius, apAvoidNodes, abWalkingExitsOnly);
}
}   // namespace f4m_140daf160

// @f4 0x140daf390
namespace f4m_140daf390 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;    // 00
};

class BSPathingRequest;
class BSPathingLocation;
class BSPathingAvoidNodeArray;
class Actor;

// src: PC_PDB_2019 (ActorMover, reduced)
class ActorMover
{
public:
    static void BuildRequest(Actor* apActor, const BSTSmartPointer<BSPathingRequest>& aspRequest,
                             const BSPathingLocation& aGoalLocation, float afTargetRadius,
                             BSPathingAvoidNodeArray* apAvoidNodes, bool abForAnalysisOnly);
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
    bool GetControllingActor(NiPointer<Actor>& arActor);
    void BuildRequestForAnalysisOnly(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                                     BSPathingLocation& aGoalLocation, float afTargetRadius,
                                     BSPathingAvoidNodeArray* apAvoidNodes);
};

// src: PC_PDB_2019 0x140daf390
// Builds a pathing request for the actor in control (the mount when riding) under the AI memory context.
void Actor::BuildRequestForAnalysisOnly(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                                        BSPathingLocation& aGoalLocation, float afTargetRadius,
                                        BSPathingAvoidNodeArray* apAvoidNodes)
{
    MemoryContextScope scope(0x4a);
    NiPointer<Actor> spControllingActor;
    GetControllingActor(spControllingActor);
    ActorMover::BuildRequest(spControllingActor, aspRequest, aGoalLocation, afTargetRadius, apAvoidNodes, false);
}
}   // namespace f4m_140daf390

// @f4 0x140daf8c0
namespace f4m_140daf8c0 {
class Actor;

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t triangles[3];
    char pad0C[0x14 - 0x0c];
    uint8_t flags;  // +0x14
    char pad15[0x18 - 0x15];

    enum { kWater = 0x4 };
};

class BSNavmesh {
public:
    char pad00[0x28];
    BSNavmeshTriangle* pTriangles;  // +0x28
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;
    uint16_t iTriangle;
    char pad0A[0x20 - 0x0a];
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
};

struct FindTriangleForLocationWaterFilter : public FindTriangleForLocationFilter {
    FindTriangleForLocationWaterFilter(float afWaterHeight, uint8_t aTraversalFlags, float afMinHeight, float afMaxHeight);

    char pad08[0x20 - 0x08];
};

class BSPathingLocation {
public:
    ~BSPathingLocation();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arLocation) const;

    char pad00[0x30];
};

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

extern Pathing* DAT_1458cd038;

class TESObjectREFR {
public:
    float GetRelevantWaterHeight() const;

    char pad00[0xd0];
    float fPositionX;  // +0xd0
    float fPositionY;  // +0xd4
    float fPositionZ;  // +0xd8
};

class Actor : public TESObjectREFR {
public:
    uint8_t GetTraversalFlags() const;
    bool IsOnWaterTriangle() const;
};

// src: PC_PDB_2019 0x140daf8c0
bool Actor::IsOnWaterTriangle() const {
    bool bResult = false;
    if (GetRelevantWaterHeight() > fPositionZ) {
        BSPathingLocation pathingLocation = DAT_1458cd038->MakePathingLocation(this);
        FindTriangleForLocationWaterFilter filter(GetRelevantWaterHeight(), GetTraversalFlags(), 0.0f, 64.0f);
        BSFastNavmeshTriLocation navmeshLocation;
        if (pathingLocation.ResolveNavMeshInfo(filter) && pathingLocation.GetFastNavMeshTriLocation(navmeshLocation))
            bResult = (navmeshLocation.pNavmesh->pTriangles[navmeshLocation.iTriangle].flags &
                       BSNavmeshTriangle::kWater) != 0;
    }
    return bResult;
}
}   // namespace f4m_140daf8c0

// @f4 0x140daf9c0
namespace f4m_140daf9c0 {
extern const float DAT_142c4b1c4;   // 64.0f

struct Location_140daf9c0;
void FUN_1424891c0(Location_140daf9c0* location);

// A navmesh location (0x30 bytes); its destructor is out of line.
struct Location_140daf9c0
{
    char pad00[0x28];
    uint16_t triangle;           // 0x28: 0xffff when not on a navmesh
    char pad2a[6];

    ~Location_140daf9c0() { FUN_1424891c0(this); }
};

// Search parameters (0x18 bytes).
struct SearchParams_140daf9c0
{
    char data[0x18];
};

struct NavTriangle_140daf9c0
{
    char pad00[0x14];
    uint8_t flags;               // 0x14
    char pad15[3];
};

struct NavMesh_140daf9c0
{
    char pad00[0x28];
    NavTriangle_140daf9c0* triangles;   // 0x28
};

// A triangle reference: navmesh and triangle index.
struct TriangleRef_140daf9c0
{
    NavMesh_140daf9c0* navMesh;  // 0x00
    uint16_t index;              // 0x08
    char pad0a[0x16];
};

struct Actor_140daf9c0;

struct LocationFinder_140daf9c0
{
    Location_140daf9c0 FUN_140768570(Actor_140daf9c0* actor);
};

extern LocationFinder_140daf9c0* DAT_1458cd038;

uint8_t FUN_140d71b70(Actor_140daf9c0* actor);
void FUN_14248c5c0(SearchParams_140daf9c0* params, uint8_t flags, float minDistance, float maxDistance);
Location_140daf9c0 FUN_142489170(void* position, const Location_140daf9c0& start, const SearchParams_140daf9c0& params);
bool FUN_142489ab0(Location_140daf9c0* location, const SearchParams_140daf9c0& params);
bool FUN_142489990(Location_140daf9c0* location, TriangleRef_140daf9c0* triangle);

struct Process_140daf9c0
{
    char pad000[0x1d8];
    uint32_t flags;              // 0x1d8
};

struct Actor_140daf9c0
{
    char pad000[0xd0];
    char position[0x418 - 0xd0]; // 0xd0
    Process_140daf9c0* process;  // 0x418

    bool FUN_140daf9c0();
};

// True when the actor (flag bit 11 set) is off the navmesh and the nearest navmesh triangle found has flag bit 0.
bool Actor_140daf9c0::FUN_140daf9c0()
{
    bool result = false;
    if ((uint8_t)(process->flags >> 11) & 1)
    {
        Location_140daf9c0 current = DAT_1458cd038->FUN_140768570(this);
        if (current.triangle == 0xffff)
        {
            SearchParams_140daf9c0 params;
            FUN_14248c5c0(&params, FUN_140d71b70(this) & 0xef, 0.0f, DAT_142c4b1c4);
            Location_140daf9c0 nearest = FUN_142489170(position, current, params);
            TriangleRef_140daf9c0 triangle;
            if (FUN_142489ab0(&nearest, params) && FUN_142489990(&nearest, &triangle))
                result = triangle.navMesh->triangles[triangle.index].flags & 1;
        }
    }
    return result;
}
}   // namespace f4m_140daf9c0
