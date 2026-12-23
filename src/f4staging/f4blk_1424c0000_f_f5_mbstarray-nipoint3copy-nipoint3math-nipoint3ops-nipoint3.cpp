// src/f4staging/f4blk_1424c0000_f_f5_mbstarray-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <math.h>
#include <new>

// @f4 0x1424cf7a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424cf7a0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmesh;

extern bool FUN_1424b3360(const BSNavmesh *self, unsigned short ausTriangleIndex, const NiPoint3 &arLocation,
                          float &arfRetZCoord);

struct BSFastNavmeshTriHandle {
    BSNavmesh *pNavmesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &arOther) {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        iEdge = arOther.iEdge;
    }
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &arOther) {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        iEdge = arOther.iEdge;
        return *this;
    }
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation &arOther)
        : BSFastNavmeshEdgeHandle(arOther), Location(arOther.Location) {}
    BSFastNavmeshEdgeLocation &operator=(const BSFastNavmeshEdgeLocation &arOther) {
        BSFastNavmeshEdgeHandle::operator=(arOther);
        Location = arOther.Location;
        return *this;
    }
    void Set(const BSFastNavmeshTriLocation &arLocation) {
        iEdge = -1;
        pNavmesh = arLocation.pNavmesh;
        usTriangle = arLocation.usTriangle;
        const NiPoint3 &rLocation = arLocation.Location;
        Location = rLocation;
        FUN_1424b3360(pNavmesh, usTriangle, rLocation, Location.z);
    }
    NiPoint3 Location;
};

extern float DAT_1438a3e40;

struct AngleSinCos {
    AngleSinCos() {}
    AngleSinCos(const AngleSinCos &arOther) : fCos(arOther.fCos), fSin(arOther.fSin) {}
    AngleSinCos &operator=(const AngleSinCos &arOther) {
        fCos = arOther.fCos;
        fSin = arOther.fSin;
        return *this;
    }
    AngleSinCos operator-(const AngleSinCos &arOther) const {
        AngleSinCos Result;
        Result.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        Result.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return Result;
    }
    float GetAngle() const { return atan2f(fSin, fCos); }
    float fCos;
    float fSin;
};

extern AngleSinCos DAT_1438ad390;

struct AngleSinCosArc {
    AngleSinCosArc(const AngleSinCos &arStart, const AngleSinCos &arEnd, int aeDirection)
        : Start(arStart), End(arEnd), eDirection(aeDirection) {}
    __forceinline float GetAngle() const {
        float fAngle = (End - Start).GetAngle();
        if (eDirection == 0) {
            if (fAngle < 0.0f)
                fAngle += DAT_1438a3e40;
        } else if (fAngle < 0.0f) {
            fAngle = -fAngle;
        } else {
            fAngle = DAT_1438a3e40 - fAngle;
        }
        return fAngle;
    }
    AngleSinCos Start;
    AngleSinCos End;
    int eDirection;
};

struct Sphere {
    NiPoint3 Center;
    float fRadius;
};

struct BSPathSmootherPOV {
    int eType;
    Sphere Bound;
    char traversalData[0x1c];
    float fCost;
    BSPathSmootherPOV *pParent;
};

struct BSPathSmootherPOVTangent {
    AngleSinCos ExitAngle;
    AngleSinCos EntryAngle;
    int eSide;
};

struct BSPathSmootherPOVNode {
    BSPathSmootherPOVNode(const BSPathSmootherPOV *apPOV, int aeSide) : pPOV(apPOV), eSide(aeSide) {}
    unsigned __int64 GetKey() const { return reinterpret_cast<unsigned __int64>(pPOV) + eSide; }
    const BSPathSmootherPOV *pPOV;
    int eSide;
};

struct BSPathSmootherPOVLink {
    AngleSinCos ExitAngle;
    AngleSinCos EntryAngle;
    BSFastNavmeshEdgeLocation ExitLocation;
    BSFastNavmeshEdgeLocation EntryLocation;
};

template <class Node, class Link> class AStarNode {
public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link LinkData;
};

typedef AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> POVAStarNode;

template <class Node, class Link> struct CopyConstructNodeHelper {
    CopyConstructNodeHelper(void *apPool, const Node &arNode) : pPool(apPool), pNode(&arNode) {}
    void *pPool;
    const Node *pNode;
};

struct PathFilter {
    virtual ~PathFilter();
    volatile long uiRefCount;
};

struct BSPathSmootherRayCastParams {
    BSPathSmootherRayCastParams() : pFilter(0) {}
    BSPathSmootherRayCastParams(const BSPathSmootherRayCastParams &arOther)
        : fWeight(arOther.fWeight), pFilter(arOther.pFilter) {
        if (pFilter)
            _InterlockedIncrement(&pFilter->uiRefCount);
        bMode = arOther.bMode;
        bPolicy = arOther.bPolicy;
    }
    ~BSPathSmootherRayCastParams() {
        PathFilter *pOld = pFilter;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    float fWeight;
    PathFilter *pFilter;
    bool bMode;
    bool bPolicy;
};

class IPathSmootherRayCast;

class PathSmootherActorWidthCast {
public:
    PathSmootherActorWidthCast(const BSPathSmootherRayCastParams &arParams, IPathSmootherRayCast &arRayCast,
                               float afRadius)
        : SmoothingParams(arParams), rCostComputingRaycast(arRayCast), fRadius(afRadius) {}
    BSPathSmootherRayCastParams SmoothingParams;
    IPathSmootherRayCast &rCostComputingRaycast;
    float fRadius;
};

class ISmoothingRayValidator {
public:
    virtual ~ISmoothingRayValidator();
    virtual bool IsValidConnection(const BSPathSmootherPOV &arFrom, const BSPathSmootherPOV &arTo);
    virtual bool IsValidLocation(const BSPathSmootherPOV &arPOV, const BSFastNavmeshEdgeLocation &arLocation);
};

class IPathSmootherTracker {
public:
    virtual ~IPathSmootherTracker();
    virtual void Reserved01();
    virtual void AddSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd, bool abValid);
    virtual void AddArc(const Sphere &arSphere, const AngleSinCosArc &arArc, bool abValid);
};

class BSPathingRequest {
public:
    bool IgnoreValidator() const { return QIgnoreValidatorA() || QIgnoreValidatorB(); }
    bool QIgnoreValidatorA() const { return (uiFlags & 4) != 0; }
    bool QIgnoreValidatorB() const { return (uiFlags & 8) != 0; }
    char requestData[0xc0];
    float fRadius;
    char castSettings[0x18];
    unsigned char uiFlags;
};

class BSPathSmootherPOVSearch;
class IPathingNodeGenerator;
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

extern void FUN_1424c29d0(const BSPathingRequest *self, BSPathSmootherRayCastParams &arOutParams);
extern unsigned int FUN_1424d1540(const BSPathSmootherPOVNode &arParentPOVNode,
                                  const BSPathSmootherPOVLink &arParentPOVLink, const BSPathSmootherPOV &arThisPOV,
                                  BSPathSmootherPOVTangent *apOutTraversals);
extern bool FUN_14252a4c0(const PathSmootherActorWidthCast *self, const BSFastNavmeshEdgeLocation &arEntryLocation,
                          const Sphere &arSphere, const AngleSinCosArc &arArc,
                          BSFastNavmeshEdgeLocation &arReturnLocation);
extern bool FUN_1424c2ad0(const BSPathingRequest *self);
extern bool FUN_14252a7b0(const PathSmootherActorWidthCast *self, const BSFastNavmeshEdgeLocation &arStartLocation,
                          const NiPoint3 &arEndLocation, BSFastNavmeshEdgeLocation &arReturnLocation,
                          bool abStartNode, bool abGoalNode, bool abIgnoreLeft, bool abIgnoreRight,
                          bool abAllowExtraRaycasts, float &arfRetCost);
extern bool FUN_14252a4f0(const PathSmootherActorWidthCast *self, const BSFastNavmeshEdgeLocation &arEntryLocation,
                          const Sphere &arSphere, const AngleSinCosArc &arArc);
extern bool FUN_1424cffd0(BSPathSmootherPOVSearch *self, const BSPathSmootherPOV &arPrevPOV,
                          const BSPathSmootherPOV &arNextPOV, const NiPoint3 &arStart, const NiPoint3 &arGoal,
                          float &arfRetCost);
enum CREATE_ASTARNODE_RESULT { created, found, failed };
template <class Node, class Link, int Count> class AStarSearch {
protected:
    char searchState[16];
    char NodePool[0x58];
    char queueAndNodes[0x148];
};
extern CREATE_ASTARNODE_RESULT
FUN_1424d2560(AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> *self, unsigned __int64 aiKey,
              float afCost, const CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink> &arHelper,
              POVAStarNode *&arpRetNode);

class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void *pHeap;
        unsigned char Local[sizeof(void *)];
    } Buffer;
    void *GetBuffer() { return uiUsingInternalBuffer ? Buffer.Local : Buffer.pHeap; }
};

template <int N> class BSTSmallArrayHeapAllocator {
public:
    union {
        BSTSmallArrayHeapAllocatorCore Allocator;
        unsigned char Storage[N + sizeof(void *)];
    } ExtendedBuffer;
};

template <class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {
public:
    T *GetData() { return static_cast<T *>(this->ExtendedBuffer.Allocator.GetBuffer()); }
    __forceinline void Add(const T &arItem) {
        unsigned uiIndex;
        {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N * sizeof(T)>> functor(this);
            uiIndex = this->AddUninitialized(functor, this->ExtendedBuffer.Allocator.uiAllocSize, sizeof(T));
        }
        if (uiIndex != 0xffffffff)
            new (&GetData()[uiIndex]) T(arItem);
    }
};

class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
public:
    BSPathingRequest &rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    IPathSmootherRayCast &rPreferredRayCast;
    ISmoothingRayValidator &rRayValidator;
    IPathingNodeGenerator &rNodeGenerator;
    const BSScrapArray<BSFastNavmeshTriLocation> &rTriangles;
    const BSScrapArray<BSFastNavmeshEdgeHandle> &rEdges;
    BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
    BSScrapArray<BSPathSmootherPOV *> LeftPOVs;
    BSScrapArray<BSPathSmootherPOV *> RightPOVs;
    BSScrapArray<BSPathSmootherPOV *> AvoidNodePOVs;
    BSScrapArray<BSPathSmootherPOV *> StartEdgeHelperPOVs;
    BSScrapArray<BSPathSmootherPOV *> GoalEdgeHelperPOVs;
    BSScrapArray<BSPathSmootherPOV *> AvoidNodeHelpers;
    BSPathSmootherPOV *pStartPov;
    BSPathSmootherPOV *pGoalPov;
    IPathSmootherTracker *pTracker;

private:
    bool CheckAndAddNodeConnection(const POVAStarNode *apNode, const BSPathSmootherPOV &arPOV,
                                   BSTSmallArray<POVAStarNode *, 12> &arRetNodes);
};

// src: PC_PDB_2019 0x1424cf7a0
bool BSPathSmootherPOVSearch::CheckAndAddNodeConnection(const POVAStarNode *apNode, const BSPathSmootherPOV &arPOV,
                                                        BSTSmallArray<POVAStarNode *, 12> &arRetNodes) {
    const BSPathSmootherPOVNode &parent = apNode->NodeData;
    const BSPathSmootherPOVLink &parentLink = apNode->LinkData;
    const BSPathSmootherPOV *pParentPOV = parent.pPOV;
    bool bStartNode = pParentPOV->eType == 2;
    bool bGoalNode = arPOV.eType == 3;
    bool bIgnoreValidator = rRequest.IgnoreValidator();
    bool bRet = true;
    if (&arPOV != pParentPOV && (bIgnoreValidator || rRayValidator.IsValidConnection(*pParentPOV, arPOV))) {
        BSPathSmootherRayCastParams rayCastParams;
        FUN_1424c29d0(&rRequest, rayCastParams);
        PathSmootherActorWidthCast actorCast(rayCastParams, rPreferredRayCast, rRequest.fRadius);
        BSPathSmootherPOVTangent nodeTraversals[2];
        unsigned uiCount = FUN_1424d1540(parent, parentLink, arPOV, nodeTraversals);
        bRet = uiCount == 0;
        for (unsigned i = 0; i < uiCount; ++i) {
            const BSPathSmootherPOVTangent &tangent = nodeTraversals[i];
            AngleSinCosArc arcToTangent(bStartNode ? DAT_1438ad390 : parentLink.EntryAngle, tangent.ExitAngle,
                                        parent.eSide);
            // Q14: Copy the arc before taking the exit angle to preserve the order of the angle products.
            AngleSinCos exitAngle = AngleSinCosArc(arcToTangent).End;
            BSFastNavmeshEdgeLocation parentEntryLocation(parentLink.EntryLocation);
            bool bValid = true;
            if (bStartNode) {
                parentEntryLocation.Set(StartTriLocation);
            }
            BSFastNavmeshEdgeLocation exitLocation(parentEntryLocation);
            if (!bStartNode) {
                bValid =
                    FUN_14252a4c0(&actorCast, parentEntryLocation, pParentPOV->Bound, arcToTangent, exitLocation);
                if (pTracker)
                    pTracker->AddArc(pParentPOV->Bound, arcToTangent, bValid);
                bValid = bValid && rRayValidator.IsValidLocation(*pParentPOV, exitLocation);
            }
            BSFastNavmeshEdgeLocation entryLocation;
            float fsegmentCost = 0.0f;
            float favoidNodeCost = 0.0f;
            if (bValid) {
                const NiPoint3 &center = arPOV.Bound.Center;
                NiPoint3 entryLoc(center);
                AngleSinCos entryAngle(tangent.EntryAngle);
                entryLoc +=
                    NiPoint3(arPOV.Bound.fRadius * entryAngle.fCos, arPOV.Bound.fRadius * entryAngle.fSin, 0.0f);
                bool bHelper =
                    (pParentPOV->eType == 2 && arPOV.eType == 6) || (pParentPOV->eType == 7 && arPOV.eType == 3);
                bool bIgnoreLeft = bHelper && tangent.eSide == 0;
                bool bIgnoreRight = bHelper && tangent.eSide == 1;
                bValid = FUN_14252a7b0(&actorCast, exitLocation, entryLoc, entryLocation, bStartNode, bGoalNode,
                                       bIgnoreLeft, bIgnoreRight, FUN_1424c2ad0(&rRequest), fsegmentCost);
                if (pTracker)
                    pTracker->AddSegment(exitLocation.Location, entryLoc, bValid);
                if (bValid && rRayValidator.IsValidLocation(arPOV, entryLocation)) {
                    bValid = bStartNode ||
                             FUN_14252a4f0(&actorCast, parentEntryLocation, pParentPOV->Bound, arcToTangent);
                    if (pTracker)
                        pTracker->AddArc(pParentPOV->Bound, arcToTangent, bValid);
                    if (bValid && FUN_1424cffd0(this, *apNode->NodeData.pPOV, arPOV, exitLocation.Location,
                                                entryLocation.Location, favoidNodeCost)) {
                        float fCost = apNode->fCost +
                                      arcToTangent.GetAngle() * pParentPOV->Bound.fRadius * pParentPOV->fCost +
                                      (fsegmentCost + favoidNodeCost) * arPOV.fCost;
                        POVAStarNode *pnode = 0;
                        BSPathSmootherPOVNode newNode(&arPOV, tangent.eSide);
                        switch (FUN_1424d2560(this, newNode.GetKey(), fCost,
                                              CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>(
                                                  NodePool, newNode),
                                              pnode)) {
                            case created: {
                                const NiPoint3 goal = pGoalPov->Bound.Center;
                                pnode->fHeuristic = (arPOV.Bound.Center - goal).Length() * 0.1f;
                            }
                            // Fall through to update the link for either result.
                            case found:
                                pnode->LinkData.ExitLocation = exitLocation;
                                pnode->LinkData.EntryLocation = entryLocation;
                                pnode->LinkData.ExitAngle = exitAngle;
                                pnode->LinkData.EntryAngle = entryAngle;
                                arRetNodes.Add(pnode);
                                break;
                        }
                        bRet = true;
                    }
                }
            }
        }
    }
    return bRet;
}
}   // namespace f4m_1424cf7a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
