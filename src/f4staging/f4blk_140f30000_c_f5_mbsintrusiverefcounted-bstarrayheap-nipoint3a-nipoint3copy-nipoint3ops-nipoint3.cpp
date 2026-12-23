// src/f4staging/f4blk_140f30000_c_f5_mbsintrusiverefcounted-bstarrayheap-nipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "BSPathingLocation.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <float.h>

// @f4 0x140f3cf00
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140f3cf00 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class __declspec(align(16)) NiBound {
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
};
template <int N, int Tag>
struct VPad : VPad<N - 1, Tag> {
    virtual void Pad(char (*)[N], char (*)[Tag + 1]);
};
template <int Tag>
struct VPad<0, Tag> {};

class NiCamera;
class BSNavmeshInfo;
struct FindTriangleForLocationFilter {
    const void* const* vtable;
};
extern const void* DAT_142c49158[];
extern const void* DAT_142c49170[];
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    float fHeight, fDelta;
    unsigned char uiTraversalFlags;
    ~FindTriangleForLocationTraversableFilter() { vtable = DAT_142c49158; }
};
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float fZ;
    float fDelta;
};
extern void FUN_14248c5c0(FindTriangleForLocationTraversableFilter* self, unsigned char aFlags, float a, float b);

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    char adjacencyAndFlags[0x12];
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};
class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
    virtual unsigned GetMessageType() const;
    virtual unsigned GetType() const;
};
template <class T>
class RefPtr {
public:
    T* ptr;
    RefPtr() : ptr(0) {}
    ~RefPtr()
    {
        T* p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* operator->() const { return ptr; }
};

extern void FUN_142488da0(BSPathingLocation* self);
extern BSPathingLocation* FUN_142489110(BSPathingLocation* self, const NiPoint3& arLoc, const BSPathingLocation& arOther);
extern void FUN_1424891c0(BSPathingLocation* self);
extern BSPathingLocation& FUN_1424891f0(BSPathingLocation* self, const BSPathingLocation& arLoc);
extern bool FUN_142489ab0(BSPathingLocation* self, FindTriangleForLocationFilter& arFilter);
extern bool FUN_142489a60(const BSPathingLocation* self);
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> PathingCellPtr;
extern const PathingCellPtr& FUN_142489a50(const BSPathingLocation* self);
extern void FUN_1424893d0(BSPathingLocation* self, const NiPoint3& arLocation, const PathingCellPtr& aspCell);
// The mesh calls write an intrusive pointer through a single pointer-sized output.
extern bool FUN_1424898f0(const BSPathingLocation* self, RefPtr<BSNavmesh>& arRetNavMesh, unsigned short& arRetTriangle);
extern const BSNavmeshInfo* FUN_142489760(const BSPathingLocation* self);
extern bool FUN_14250edb0(const BSNavmeshInfo* self, RefPtr<BSNavmesh>& aReturnNavMeshPtr);
extern bool FUN_1424b3360(const BSNavmesh* self, unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord);

struct PathLoc : BSPathingLocation {
    PathLoc() { FUN_142488da0(this); }
    ~PathLoc() { FUN_1424891c0(this); }
};

class BSPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};
// The node supplies a single intrusive action pointer through the second argument.
extern bool FUN_1424cb170(const BSPathingNode* self, RefPtr<MovementMessage>& aspRetAction);
extern unsigned FUN_142538b10();

class BSVirtualPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};

struct VirtualNodeStorage {
    unsigned int capacityAndFlags;
    union {
        BSVirtualPathingNode* heap;
        unsigned char local[2 * sizeof(BSVirtualPathingNode)];
    };

    const BSVirtualPathingNode* data() const {
        return capacityAndFlags & 0x80000000u ? reinterpret_cast<const BSVirtualPathingNode*>(local) : heap;
    }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};
// This destructor receives the solution before its storage is released.
extern void FUN_14249c4f0(BSPathingSolution* self);

// The node lookup reads the first loaded index and takes only the solution as input.
// @f4-second-body 0x140f3ed40
const BSVirtualPathingNode* FUN_140f3ed40(const BSPathingSolution* self)
{
    int index = self->iFirstLoadedVirtualNodeIndex;
    if (index >= 0) {
        const VirtualNodeStorage& nodes =
            *reinterpret_cast<const VirtualNodeStorage*>(self->VirtualPathingNodes.ExtendedBuffer);
        return nodes.data() + static_cast<unsigned>(index);
    }
    return 0;
}
extern bool FUN_14249df60(const BSPathingSolution* self, float afCurrentParameter, float afDist, bool abForward, float& arfNewSplineT, NiPoint3A& arNewPoint, float afTolerance);

inline void ReleaseSolution(BSPathingSolution* p)
{
    if (p && p->DecRef() == 0) {
        FUN_14249c4f0(p);
        MemoryManager::Instance().Deallocate(p, false);
    }
}
struct SolutionPtr {
    BSPathingSolution* ptr;
    explicit SolutionPtr(BSPathingSolution* solution) : ptr(solution)
    {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
    }
    ~SolutionPtr() { ReleaseSolution(ptr); }
    __forceinline SolutionPtr& operator=(BSPathingSolution* p)
    {
        if (p != ptr) {
            BSPathingSolution* old = ptr;
            ptr = p;
            if (ptr)
                _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
            ReleaseSolution(old);
        }
        return *this;
    }
    BSPathingSolution* operator->() const { return ptr; }
};

class BSActorPathingMessage;
extern void FUN_1424a4430(BSActorPathingMessage* self);
extern void FUN_14000d610(BSActorPathingMessage* self);
class BSActorPathingMessage {
public:
    int eType;
    void* requestData;
    BSPathingSolution* pSolution;
    BSActorPathingMessage() { FUN_1424a4430(this); }
    ~BSActorPathingMessage() { FUN_14000d610(this); }
};
class BSActorPathingMessageQueue;
extern bool FUN_1424a4760(BSActorPathingMessageQueue* self, BSActorPathingMessage& arMessage);
extern bool FUN_1424a4540(BSActorPathingMessageQueue* self, const BSActorPathingMessage& arMessage);

struct MovementStateQueries : VPad<2, 0> {
    virtual void GetPathingLocation(BSPathingLocation* arLoc);
    virtual void v3();
    virtual void GetAngle(NiPoint3* arAngle);
};
// Slots two and four on the movement state take path and angle outputs.
// The calls access this base directly after the reference and magic target.
struct ActorStateDispatch {
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState state;
};

static inline MovementStateQueries& StateQueries(Actor& actor)
{
    return reinterpret_cast<MovementStateQueries&>(reinterpret_cast<ActorStateDispatch&>(actor).state);
}

static inline bool TestFlag(const Actor& actor, unsigned bit)
{
    return (actor.uiMoreFlags >> bit) & 1;
}

extern unsigned char FUN_140d71b70(const Actor* self);
extern const NiPoint3& FUN_140d704e0(const Actor* self);
extern NiCamera* FUN_140d3c6b0();
extern void FUN_141bad300(const NiCamera* self, const NiBound& kSBound, NiPoint3& kMinBound, NiPoint3& kMaxBound, float fZeroTolerance);

struct IMovementWarpTarget : VPad<1, 1> {
    virtual void Warp(const BSPathingLocation& arLoc, const NiPoint3& arAngle);
};
extern char DAT_1465946a0;
struct IMovementControllerRegisterInterface : VPad<3, 2> {
    virtual IMovementWarpTarget* GetInterface(const char* apId);
};
struct MovementAgentOwner : VPad<11, 3> {
    virtual float GetHeight();
};

extern bool DAT_143799ea0;
extern float DAT_143799ee8, DAT_143799f00;

struct MovementPlannerUpdateDataSmallDelta {
    float fDelta;
};
class MovementPlannerAgentReturnDataSmallDelta;

struct MovementPlannerAgentBase {
    virtual ~MovementPlannerAgentBase();
    void* agentState;
    MovementAgentOwner* pOwner;
};
struct IMovementPlannerAgentSmall {
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData, MovementPlannerAgentReturnDataSmallDelta& arReturn);
};
struct IMovementSetWarp : VPad<6, 4> {
    virtual void ClearWarp();
};
class MovementPlannerAgentWarp : public MovementPlannerAgentBase, public IMovementPlannerAgentSmall, public IMovementSetWarp {
public:
    BSPathingLocation LastFailureLocation;
    BSPathingLocation WarpLocation;
    float fWarpTimer;
    Actor* pActor;
    BSActorPathingMessageQueue* spBackwardPathQueue;
    BSActorPathingMessageQueue* spForwardPathQueue;
    IMovementControllerRegisterInterface* pRegisterInterface;
    enum STATE { Idle, Waiting, CheckPaths, WaitForWarp, Cooldown };
    STATE eState;
    unsigned uiPathFailureCount;
    BSSpinLock Lock;
    bool ForceWarpBehavior;
    bool DisableWarping;

    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData, MovementPlannerAgentReturnDataSmallDelta&);
};

// src: PC_PDB_2019 0x140f3cf00
void MovementPlannerAgentWarp::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData, MovementPlannerAgentReturnDataSmallDelta&)
{
    BSAutoLock<BSSpinLock> locker(Lock);
    if (!pActor || !DAT_143799ea0 || DisableWarping)
        return;
    if (eState != Idle && !ForceWarpBehavior && TestFlag(*pActor, 3))
        ClearWarp();
    switch (eState) {
    case Idle:
        return;
    case Waiting:
        return;
    case CheckPaths: {
        BSActorPathingMessage backwardMsg;
        BSActorPathingMessage forwardMsg;
        bool bbackward = FUN_1424a4760(spBackwardPathQueue, backwardMsg);
        bool bforward = FUN_1424a4760(spForwardPathQueue, forwardMsg);
        if (bbackward) {
            if (bforward) {
                eState = Idle;
                PathLoc actorLoc;
                StateQueries(*pActor).GetPathingLocation(&actorLoc);
                FindTriangleForLocationTraversableFilter filter;
                FUN_14248c5c0(&filter, FUN_140d71b70(pActor), 0.0f, 64.0f);
                bool bwarp = forwardMsg.eType == 0;
                bool bcentered = false;
                if (!bwarp && !(FUN_142489ab0(&actorLoc, filter) && FUN_142489a60(&actorLoc))) {
                    bwarp = true;
                    FUN_1424893d0(&actorLoc, FUN_140d704e0(pActor), FUN_142489a50(&actorLoc));
                    FindTriangleForLocationFilterCheckDeltaZ ignoreZFilter;
                    ignoreZFilter.vtable = DAT_142c49170;
                    ignoreZFilter.fZ = 0.0f;
                    ignoreZFilter.fDelta = FLT_MAX;
                    if (FUN_142489ab0(&actorLoc, ignoreZFilter) && FUN_142489a60(&actorLoc)) {
                        unsigned short tri;
                        RefPtr<BSNavmesh> navmesh;
                        if (FUN_1424898f0(&actorLoc, navmesh, tri) && tri < navmesh->Triangles.size) {
                            bcentered = bwarp;
                            const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(navmesh->Triangles.QBuffer())[tri];
                            const NiPoint3* vertices = static_cast<const NiPoint3*>(navmesh->Vertices.QBuffer());
                            NiPoint3 sum = vertices[triangle.vertices[0]];
                            sum += vertices[triangle.vertices[1]];
                            sum += vertices[triangle.vertices[2]];
                            actorLoc.Location = sum * 0.333333f;
                        }
                    }
                }
                SolutionPtr spSolution(backwardMsg.pSolution);
                if (bwarp) {
                    if (backwardMsg.eType != 0 && spSolution->CurrentPathingNodes.size < 2) {
                        if (FUN_140f3ed40(forwardMsg.pSolution) && forwardMsg.eType == 0 && forwardMsg.pSolution->CurrentPathingNodes.size > 1)
                            spSolution = forwardMsg.pSolution;
                    }
                    BSPathingSolution* forwardSolution = forwardMsg.pSolution;
                    BSPathingLocation* warpLoc;
                    bool bvalid = true;
                    if (bcentered) {
                        warpLoc = &WarpLocation;
                        FUN_1424891f0(warpLoc, actorLoc);
                    } else if (FUN_140f3ed40(spSolution.ptr)) {
                        __declspec(align(16)) NiPoint3A warpPoint(FUN_140f3ed40(spSolution.ptr)->Location.Location);
                        if (spSolution->CurrentPathingNodes.size > 1) {
                            if (spSolution.ptr != forwardSolution) {
                                float fignore = 0.0f;
                                FUN_14249df60(spSolution.ptr, static_cast<float>(spSolution->CurrentPathingNodes.size - 1), DAT_143799ee8, false, fignore, warpPoint, 1.0f);
                            } else {
                                float resultingfparam = 0.0f;
                                FUN_14249df60(spSolution.ptr, 0.5f, DAT_143799ee8, true, resultingfparam, warpPoint, 1.0f);
                                const BSPathingNode* node = &static_cast<const BSPathingNode*>(spSolution->CurrentPathingNodes.QBuffer())[static_cast<unsigned>(resultingfparam)];
                                RefPtr<MovementMessage> spnodeAction;
                                if (node && FUN_1424cb170(node, spnodeAction) && spnodeAction->GetType() == FUN_142538b10())
                                    FUN_14249df60(spSolution.ptr, 1.5f, DAT_143799ee8, true, resultingfparam, warpPoint, 1.0f);
                            }
                        }
                        warpLoc = &WarpLocation;
                        BSPathingLocation temp;
                        FUN_1424891f0(warpLoc, *FUN_142489110(&temp, warpPoint, actorLoc));
                        FUN_1424891c0(&temp);
                    } else {
                        bvalid = false;
                    }
                    if (bvalid) {
                        RefPtr<BSNavmesh> spmesh;
                        if (FUN_142489ab0(warpLoc, filter) && FUN_142489a60(warpLoc) && FUN_14250edb0(FUN_142489760(warpLoc), spmesh)) {
                            __declspec(align(16)) NiPoint3A point(warpLoc->Location);
                            FUN_1424b3360(spmesh.ptr, WarpLocation.usTriangle, point, point.z);
                            warpLoc->Location = point;
                        }
                        fWarpTimer = DAT_143799f00;
                        eState = WaitForWarp;
                    }
                }
            } else {
                FUN_1424a4540(spBackwardPathQueue, backwardMsg);
            }
        } else if (bforward) {
            FUN_1424a4540(spForwardPathQueue, forwardMsg);
        }
        break;
    }
    case WaitForWarp: {
        NiBound warpToBound;
        NiPoint3 warpPoint(WarpLocation.Location);
        float height = pOwner->GetHeight();
        warpToBound.m_fRadius = height;
        warpToBound.m_kCenter = NiPoint3(warpPoint.x, warpPoint.y, warpPoint.z + height);
        NiPoint3 screenSpaceBoundMax(NiPoint3::ZERO);
        NiPoint3 screenSpaceBoundMin(NiPoint3::ZERO);
        FUN_141bad300(FUN_140d3c6b0(), warpToBound, screenSpaceBoundMax, screenSpaceBoundMin, 0.00001f);
        bool boffscreen = !(screenSpaceBoundMax.x < 1.0f && screenSpaceBoundMax.y < 1.0f && screenSpaceBoundMax.z < 1.0f &&
                            screenSpaceBoundMin.x > -1.0f && screenSpaceBoundMin.y > -1.0f && screenSpaceBoundMin.y > 0.0f);
        fWarpTimer -= arUpdateData.fDelta;
        if (((pActor->nVisFlags & 7) != 7 && boffscreen) || !(fWarpTimer > 0.0f)) {
            NiPoint3 actorEuler;
            StateQueries(*pActor).GetAngle(&actorEuler);
            if (pRegisterInterface) {
                IMovementWarpTarget* target = pRegisterInterface->GetInterface(&DAT_1465946a0);
                if (target) {
                    ForceWarpBehavior = false;
                    target->Warp(WarpLocation, actorEuler);
                }
            }
            eState = Idle;
        }
        break;
    }
    case Cooldown:
        if (fWarpTimer > 0.0f)
            fWarpTimer -= arUpdateData.fDelta;
        break;
    }
}
}   // namespace f4m_140f3cf00
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
