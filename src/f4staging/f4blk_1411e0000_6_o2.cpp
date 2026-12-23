// src/f4staging/f4blk_1411e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1411e6010
namespace f4m_1411e6010 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class CombatNavmeshSearch;
class MovementMessage;

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019, intrusive smart pointer type in CopyToPath
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }
    T& operator*() const { return *pointer; }

    T* pointer;
};

// src: PC_PDB_2019, pathing array type in Add
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& value);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    bool Empty() const { return this->size == 0; }
};

// src: PC_PDB_2019, location type and named accessors
class BSPathingLocation
{
public:
    virtual ~BSPathingLocation();

    NiPoint3 Position;
    BSTSmartPointer<BSPathingCell> Cell;
    uint16_t TriangleIndex;
    uint8_t Flags;
    const BSNavmeshInfo* NavmeshInfo;
};

// src: PC_PDB_2019, node type in GetLastNode
class BSPathingNode
{
public:
    NiPoint3 Position;
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> ActionAtNode;
};

// src: PC_PDB_2019, GetFirstNode and GetLastNode
class BSPathingSolution
{
public:
    bool HasNodes() const { return !Nodes.Empty(); }

    const BSPathingNode* GetFirstNode() const
    {
        return Nodes.size ? static_cast<const BSPathingNode*>(Nodes.data) : nullptr;
    }

    BSPathingNode* GetLastNode()
    {
        if (Nodes.Empty())
            return nullptr;
        return &Nodes[Nodes.size - 1];
    }

    // src: reasoned names for the solution data preceding its detailed nodes
    std::aligned_storage<0x90, 8>::type SolutionData;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

// src: PC_PDB_2019, RTTI and ConstructPath argument
class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch();

    // src: reasoned from the intrusive release operation
    long ReferenceCount;
};

// src: PC_PDB_2019, CheckGoalLocation and FinishedSearch
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);
    virtual bool UpdateRequest();
    virtual void RequestSlot05();
    virtual void RequestSlot06();
    virtual void RequestSlot07();
    virtual void RequestSlot08();
    virtual void RequestSlot09();
    virtual void RequestSlot10();
    virtual void RequestSlot11();
    virtual void FinishedSearch(CombatNavmeshSearch* search);

    bool CheckGoalLocation(const NiPoint3& position, float radius) const;

    // src: reasoned names for the request data and retry settings
    std::aligned_storage<0xb0, 8>::type RequestData;
    uint16_t MaxSearchRetries;
    uint8_t Flags;
};

// src: PC_PDB_2019, BuildPath and CopyToPath
class CombatRayCastPath
{
public:
    void CopyToPath(const BSTSmartPointer<BSPathingSolution>& solution);

    // src: reasoned names for the raycast state, endpoints and generated nodes
    std::aligned_storage<0x10, 8>::type RayCastState;
    BSPathingLocation Start;
    BSPathingLocation End;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

// src: PC_PDB_2019, builder methods
class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();
    virtual bool BuildPath();

    static bool SetupIncompletePath(BSPathingSolution& solution);

protected:
    virtual void FinishPath();
    virtual float GetGoalRadius() const;

    bool ConstructPath(const CombatNavmeshSearch* search);
    void RetryPathSearch(unsigned int reason);

    // src: reasoned names from the build state transitions and retry check
    enum PathState : uint32_t
    {
        kPathPending = 2,
        kPathReady = 4,
        kPathFailed = 5
    };

    BSTSmartPointer<CombatPathingRequest> Request;
    BSTSmartPointer<BSPathingSolution> Solution;
    BSPathingLocation StartLocation;
    PathState State;
    PathState NextState;
    BSTSmartPointer<CombatNavmeshSearch> Search;
    std::aligned_storage<0x18, 8>::type SearchData;
    uint32_t SearchRevision;
    uint32_t SearchStatus;
    uint32_t SearchRetryCount;
};

// src: PC_PDB_2019, class layout and member declarations
class CombatPathBuilderStandard : public CombatPathBuilder
{
protected:
    void ConstructDetailedPath();
    bool CheckGoalRadius(const NiPoint3& position) const;

    BSPathingLocation GoalLocation;
    NiPoint3 GoalRadiusLocation;
    float fGoalRadiusOverride;
    CombatRayCastPath RayCastPathArray[2];
};

// src: PC_PDB_2019, game setting
extern SettingT<GameSettingCollection> fCombatPathingIncompletePathMinDistance;

// src: PC_PDB_2019 0x1411e6010
void CombatPathBuilderStandard::ConstructDetailedPath()
{
    // src: reasoned names for the endpoints, path results and retry state
    enum : unsigned int { kTrimEndpoint = 2, kAllowIncompletePath = 1, kRetryDetailedSearch = 4 };
    const uint32_t searchRevision = SearchRevision;
    BSTSmartPointer<BSPathingSolution>& solution = Solution;
    CombatRayCastPath* rayCastPaths = RayCastPathArray;
    if (const int count = static_cast<int>(rayCastPaths[0].Nodes.size))
    {
        if ((rayCastPaths[0].Start.Flags & kTrimEndpoint) <= 0u)
        {
            int endIndex = count;
            if ((rayCastPaths[0].End.Flags & kTrimEndpoint) > 0u)
                --endIndex;
            for (int index = 0; index < endIndex; ++index)
                solution->Nodes.Add(rayCastPaths[0].Nodes[static_cast<uint32_t>(index)]);
        }
        else
        {
            for (int index = count - 2; index >= 0; --index)
                solution->Nodes.Add(rayCastPaths[0].Nodes[static_cast<uint32_t>(index)]);
        }
    }

    bool constructed = ConstructPath(Search.pointer);
    if (constructed)
        rayCastPaths[1].CopyToPath(solution);

    Request->FinishedSearch(Search.pointer);
    CombatNavmeshSearch* search = Search.pointer;
    if (search)
    {
        Search.pointer = nullptr;
        if (_InterlockedDecrement(&search->ReferenceCount) == 0)
            delete search;
    }

    if (!constructed && solution->HasNodes() &&
        CheckGoalRadius(solution->GetLastNode()->Position) &&
        Request->CheckGoalLocation(solution->GetLastNode()->Position, GetGoalRadius()))
    {
        constructed = SetupIncompletePath(*solution);
    }

    if (!constructed)
    {
        if (SearchRevision != searchRevision && ++SearchRetryCount < Request->MaxSearchRetries)
        {
            RetryPathSearch(kRetryDetailedSearch);
        }
        else if (solution->HasNodes() && (Request->Flags & kAllowIncompletePath) != 0)
        {
            const NiPoint3& last = solution->GetLastNode()->Position;
            const NiPoint3& first = solution->GetFirstNode()->Position;
            const float dx = first.x - last.x;
            const float dy = first.y - last.y;
            const float dz = first.z - last.z;
            const float distanceSquared = dy * dy + dx * dx + dz * dz;
            if (distanceSquared > fCombatPathingIncompletePathMinDistance.uValue.f *
                                      fCombatPathingIncompletePathMinDistance.uValue.f)
            {
                constructed = SetupIncompletePath(*solution);
            }
        }
    }

    if (constructed)
        State = kPathReady;
    else
        State = NextState == kPathReady ? kPathPending : kPathFailed;
}
}   // namespace f4m_1411e6010

// @f4 0x1411e62b0
namespace f4m_1411e62b0 {
// src: PC_PDB_2019 0x1411e62b0

// Helper reached through the path builder's query pointer; the two floats are read at +0xc4 and +0x148.
struct PathingQueryData {
    char unk00[0xc4];
    float fDistanceScale;
    char unkc8[0x148 - 0xc8];
    float fGoalRadiusDistance;
};

// Object reached through the path builder's second pointer; the flag lives at +0xad.
struct GoalRadiusState {
    char unk00[0xad];
    bool bUseDefaultRadius;
};

class CombatUtilities {
public:
    static float CalculatePathingDistanceSquared(NiPoint3 const& arFrom, NiPoint3 const& arTo, float aScale, float aRadius);
};

extern "C" float DAT_142c52e94;

class CombatPathBuilder {
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual float GetGoalRadius() const = 0;

    PathingQueryData* m_pkQuery;
    GoalRadiusState* m_pkState;
    char unk18[0x68];
};

class CombatPathBuilderStandard : public CombatPathBuilder {
public:
    char unk80[0x30];
    NiPoint3 GoalRadiusLocation;
    float fGoalRadiusOverride;
    char unkc0[0x110];

protected:
    bool CheckGoalRadius(NiPoint3 const& arLocation) const;
};

bool CombatPathBuilderStandard::CheckGoalRadius(NiPoint3 const& arLocation) const
{
    float goalRadius = GetGoalRadius();
    float radius = m_pkState->bUseDefaultRadius ? DAT_142c52e94 : m_pkQuery->fGoalRadiusDistance;
    float distSquared = CombatUtilities::CalculatePathingDistanceSquared(arLocation, GoalRadiusLocation, m_pkQuery->fDistanceScale, radius);
    return distSquared < goalRadius * goalRadius;
}
}   // namespace f4m_1411e62b0

// @f4 0x1411e6330
namespace f4m_1411e6330 {
void FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
void FUN_141b10d00(BSTArrayBase* base);

struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(int flags);

    void IncRef() {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            DeleteThis(1);
        }
    }

    volatile long uiRefCount;
};

class CombatPathingRequest : public BSIntrusiveRefCounted {
public:
    uint64_t unk10[9];
    NiPoint3 Destination;
};

class BSPathingSolution;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew) {
                pNew->IncRef();
            }
            pPtr = pNew;
            if (pOld) {
                pOld->DecRef();
            }
        }
        return *this;
    }

    T* pPtr;
};

class BSPathingLocation {
public:
    BSPathingLocation();
    uint64_t unk00[6];
};

class PathNodeArray {
public:
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    PathNodeArray() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

class CombatRayCastPath {
public:
    CombatRayCastPath()
        : spRequest()
        , StartLocation()
        , EndLocation()
        , eResult(1)
        , PathNodes()
    {
    }

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    int32_t eResult;
    PathNodeArray PathNodes;
};

class CombatPathBuilder {
public:
    virtual void v0();

    CombatPathBuilder(
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution);

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk10[14];
};

class CombatPathBuilderOpen : public CombatPathBuilder {
public:
    virtual void v0();

    // src: PC_PDB_2019 0x1411e6330
    CombatPathBuilderOpen(
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution);

    CombatRayCastPath RayCastPath;
    NiPoint3 Destination;
};

// src: PC_PDB_2019 0x1411e6330
CombatPathBuilderOpen::CombatPathBuilderOpen(
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution)
    : CombatPathBuilder(arspRequest, arspSolution)
    , RayCastPath()
{
    RayCastPath.spRequest = spRequest;
    Destination = arspRequest.pPtr->Destination;
}
}   // namespace f4m_1411e6330

// @f4 0x1411e6410
namespace f4m_1411e6410 {
struct FUN_1411e6410_Object;
void FUN_1411e6440(FUN_1411e6410_Object* object);
void FUN_1411e6530(FUN_1411e6410_Object* object);
void FUN_1411e66e0(FUN_1411e6410_Object* object);

// Reasoned: dispatches on the state (0x4c).
struct FUN_1411e6410_Object
{
    void FUN_1411e6410();

    uint8_t unk00[0x4c];
    int32_t state; // 0x4c
};

void FUN_1411e6410_Object::FUN_1411e6410()
{
    switch (state)
    {
    case 0:
        FUN_1411e6440(this);
        break;
    case 1:
        FUN_1411e6530(this);
        break;
    case 2:
        FUN_1411e66e0(this);
        break;
    }
}
}   // namespace f4m_1411e6410

// @f4 0x1411e6440
namespace f4m_1411e6440 {
struct BSTArrayBase;

struct SubObject_1411e6440
{
    uint64_t unk00;                     
    uint64_t unk08;                     
};

struct State_1411e6440
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t field18;                   
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    uint32_t status;                    
    uint32_t unk4c;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
    uint64_t unk68;                     
    uint64_t unk70;                     
    uint64_t unk78;                     
    SubObject_1411e6440 sub;            
};

struct Holder_1411e6440
{
    uint32_t value;                     
    uint32_t unk04;                     
};

struct Local_1411e6440
{
    void* data;                         
    uint64_t unk08;                     
    uint32_t unk10;                     
    uint32_t unk14;                     
    Holder_1411e6440 holder;            
};

extern float DAT_1437242d8;

bool FUN_142489a60(void* field, void* arg);
bool FUN_1411e3160(void* sub, void* field);
void* FUN_141b10d00(BSTArrayBase*);
bool FUN_1411e3880(void* state, void* field, float threshold, void* local);
bool FUN_1411e2d20(void* sub, void* field, void* local);
void FUN_141b114b0(void* local);
void FUN_141b10fc0(void* holder);

void FUN_1411e6440(State_1411e6440* state, void* arg)
{
    if (state->status != 1)
    {
        if (FUN_142489a60(&state->field18, arg))
            return;

        Local_1411e6440 local;
        local.data = 0;
        local.unk08 = 0;
        local.unk10 = 0;
        FUN_141b10d00((BSTArrayBase*)&local.holder);

        if (FUN_1411e3880(state, &state->field18, DAT_1437242d8, &local))
        {
            bool ok = FUN_1411e2d20(&state->sub, &state->field18, &local);
            state->status = ok ? 1 : 3;
        }
        else
        {
            state->status = 5;
        }

        if (local.unk08 != 0)
        {
            FUN_141b114b0(&local);
            local.holder.value = 0;
        }
        FUN_141b10fc0(&local.holder);
        return;
    }

    if (!FUN_1411e3160(&state->sub, &state->field18))
        state->status = 5;
}
}   // namespace f4m_1411e6440

// @f4 0x1411e6950
namespace f4m_1411e6950 {
struct CombatNavmeshSearch;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct CombatNavmeshSearch
{
    void* m0; // +0x0
    uint8_t pad8[0x160];
    void* pBuilder; // +0x168
    void* m170; // +0x170
    unsigned char m178; // +0x178
    uint8_t pad179[0x17];
    unsigned char m190; // +0x190
    uint8_t pad191[0x17];
    unsigned char m1a8; // +0x1a8
    uint8_t pad1a9[0xf];
    unsigned char m1b8; // +0x1b8
    uint8_t pad1b9[0x7];
    void* pAlternateGoalNode; // +0x1c0
    int m1c8; // +0x1c8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142d79ea8[];
void FUN_1411ea2b0(void*, void*, void*);
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);

void* FUN_1411e6950(CombatNavmeshSearch* apThis, void* apBuilder, Object2* arspRequest)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    FUN_1411ea2b0(apThis, apBuilder, arspRequest);
    apThis->pBuilder = apBuilder;
    (&apThis->m0)[0] = DAT_142d79ea8;
    apThis->m170 = arspRequest->m0;
    if (arspRequest->m0 != 0)
    {
        _InterlockedIncrement((long*)&arspRequest->m0->m8);
    }
    FUN_141b10fd0(&apThis->m178);
    Object4* sub = (Object4*)&apThis->m178;
    FUN_141b10d00(&sub->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub;
    FUN_141b10d50(&sub->m10, &tmp, 0x28 - 8, 0x28);
    FUN_141b10fd0(&apThis->m190);
    Object5* sub2 = (Object5*)&apThis->m190;
    FUN_141b10d00(&sub2->m10);
    tmp2.m0 = DAT_142c4a948;
    tmp2.m8 = sub2;
    FUN_141b10d50(&sub2->m10, &tmp2, 0x18 + 8, 0x18);
    FUN_141b10fd0(&apThis->m1a8);
    FUN_141b10d00(&apThis->m1b8);
    apThis->pAlternateGoalNode = 0;
    apThis->m1c8 = 0;
    return apThis;
}
}   // namespace f4m_1411e6950

// @f4 0x1411e6a60
namespace f4m_1411e6a60 {
// src: PDB 1.10.155
struct BSNavmesh
{
	virtual ~BSNavmesh();
	virtual unsigned int QNavmeshID();
};

// src: PDB 1.10.155
struct __declspec(align(8)) BSFastNavmeshTriHandle
{
	BSNavmesh* pNavMesh;
	unsigned __int16 usTriangle;
};

// src: PDB 1.10.155
struct __declspec(align(8)) BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155
struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
	float fDistance;
	unsigned __int16 usUserData;
	unsigned __int8 ucGoalIndex;
	unsigned __int8 ucFlags;
};

// src: PDB 1.10.155
template <class T_NodeData, class T_LinkData>
struct AStarNode;

// src: PDB 1.10.155
struct CombatNavmeshSearch
{
	virtual void dtr_AStarSearch();
	virtual bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNode, void* pConnections);
	virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNode);
	virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation* pLocation, float fCost);
	virtual void AddStartNodes(const void* pLocations);
	virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode* pNode, const BSFastNavmeshEdgeHandle* pLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pParentNode, float fCostMult);

	AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* GetOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult);
};

AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* FUN_1411eba60(CombatNavmeshSearch* pSearch, unsigned int uiKey);

AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearch::GetOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult)
{
	AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult = this->AddNode(&arNode, &arLink, apParentNode, afCostMult);
	if (pResult == nullptr)
	{
		unsigned int uiNavmeshID = arNode.pNavMesh->QNavmeshID();
		return FUN_1411eba60(this, (uiNavmeshID << 16) | arNode.usTriangle);
	}
	return pResult;
}
}   // namespace f4m_1411e6a60

// @f4 0x1411e6ac0
namespace f4m_1411e6ac0 {
struct Placement {
    uint64_t target;
    uint16_t flags;
    uint16_t field_0a;
    uint32_t field_0c;
    float x;
    float y;
    float z;
    uint32_t field_1c;
    float scale;
    uint16_t group;
    uint8_t kind;
    uint8_t mode;
};

struct Record {
    char field_00[8];
    uint64_t target;
    uint16_t flags;
    char field_12[6];
    float x;
    float y;
    float z;
    char field_24[4];
    float scale;
    uint16_t group;
    uint8_t kind;
    uint8_t mode;
    uint64_t data;
    uint16_t dataFlags;
    char field_3a[6];
    uint32_t dataValue;
    char field_44[12];
    uint64_t extra;
};

struct PlacementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual Record* Create(Placement* placement, float value);

    char field_08[0x1a0];
    PlacementArray placements;
};

void FUN_1411eb840(Owner* owner);

Record* FUN_1411e6ac0(Owner* owner, Record* source)
{
    FUN_1411eb840(owner);
    Placement placement;
    placement.target = source->target;
    placement.flags = source->flags;
    placement.x = source->x;
    placement.y = source->y;
    placement.z = source->z;
    placement.scale = source->scale;
    placement.group = source->group;
    placement.kind = source->kind;
    placement.mode = source->mode;
    Record* created = owner->Create(&placement, 0.0f);
    created->extra = source->extra;
    created->data = source->data;
    created->dataFlags = source->dataFlags;
    created->dataValue = source->dataValue;
    PlacementArray& array = owner->placements;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array.allocator);
    uint32_t index = array.base.AddUninitialized(functor, array.allocator.capacity, sizeof(Placement));
    if (index != 0xFFFFFFFF) {
        Placement* slot = &static_cast<Placement*>(array.allocator.data)[index];
        if (slot) {
            slot->target = placement.target;
            slot->flags = placement.flags;
            slot->x = placement.x;
            slot->y = placement.y;
            slot->z = placement.z;
            slot->scale = placement.scale;
            slot->group = placement.group;
            slot->kind = placement.kind;
            slot->mode = placement.mode;
        }
    }
    return created;
}
}   // namespace f4m_1411e6ac0
