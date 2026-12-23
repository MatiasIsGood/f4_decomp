// src/f4staging/f4blk_142490000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142492800
namespace f4m_142492800 {
struct RefCountedObj
{
    virtual ~RefCountedObj();
    volatile long refCount;
};

struct BSPathSmootherRayCastParams
{
    uint64_t field00;
    RefCountedObj* ptr;
    uint64_t field10;

    BSPathSmootherRayCastParams() : ptr(0) {}
    ~BSPathSmootherRayCastParams()
    {
        RefCountedObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            delete p;
        }
    }
};

struct PathSmootherRayCastUsePreferredTris;
void FUN_14252a100(PathSmootherRayCastUsePreferredTris* self, const BSPathSmootherRayCastParams& params);
void FUN_14252a140(PathSmootherRayCastUsePreferredTris* self);

struct PathSmootherRayCastUsePreferredTris
{
    uint8_t data[0x28];

    explicit PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams& params)
    {
        FUN_14252a100(this, params);
    }

    ~PathSmootherRayCastUsePreferredTris()
    {
        FUN_14252a140(this);
    }
};

struct BSPathingRequest;
struct BSPathingSolution;
struct NiPoint3;
struct NodesArray;
struct LinksArray;
struct BSPathing;

void FUN_1424c29d0(const BSPathingRequest* req, BSPathSmootherRayCastParams& outParams);
bool FUN_1424928e0(
    const BSPathing* pathing,
    BSPathingRequest& arRequest,
    BSPathingSolution& arSolution,
    PathSmootherRayCastUsePreferredTris& arSmoother,
    const NiPoint3& arStartLocation,
    const NiPoint3& arGoalLocation,
    const NodesArray& arNodes,
    const LinksArray& arLinks);

struct BSPathing
{
    // src: PC_PDB_2019 0x142492800
    bool PiecewiseSmoothPath(
        BSPathingRequest& arRequest,
        BSPathingSolution& arSolution,
        const NiPoint3& arStartLocation,
        const NiPoint3& arGoalLocation,
        const NodesArray& arNodes,
        const LinksArray& arLinks) const;
};

bool BSPathing::PiecewiseSmoothPath(
    BSPathingRequest& arRequest,
    BSPathingSolution& arSolution,
    const NiPoint3& arStartLocation,
    const NiPoint3& arGoalLocation,
    const NodesArray& arNodes,
    const LinksArray& arLinks) const
{
    BSPathSmootherRayCastParams params;
    FUN_1424c29d0(&arRequest, params);
    PathSmootherRayCastUsePreferredTris smoother(params);
    return FUN_1424928e0(this, arRequest, arSolution, smoother, arStartLocation, arGoalLocation, arNodes, arLinks);
}
}   // namespace f4m_142492800

// @f4 0x1424929c0
namespace f4m_1424929c0 {
class BSPathingNode;
class BSPathingSolution;
class NiPoint3;
class ScrapHeap;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct IPathingNodeGenerator;
struct IPathSmootherRayCast;
struct ISmoothingRayValidator;
struct TrianglePathSegment;
struct TrianglePathSplitData;

class BSPathingRequest {
public:
    float GetActorRadius() const { return actorRadius; }

private:
    unsigned char requestFields[0xc0];
    float actorRadius;
};

class BSScrapArrayAllocator {
protected:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// The shared array-base header does not declare this constructor.
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray();
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct GenerateNodeForArcParameters {
    GenerateNodeForArcParameters();

    float arcSettings[4];
};

struct ITrianglePathSplitter {
    virtual ~ITrianglePathSplitter() {}
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& current, const BSFastNavmeshEdgeHandle& edge,
                             const BSFastNavmeshTriLocation& next, TrianglePathSplitData& split) = 0;
    virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment& segment,
                                                          BSScrapArray<BSPathingNode>& nodes,
                                                          ISmoothingRayValidator*& validator,
                                                          IPathingNodeGenerator*& generator) = 0;
};

struct TrianglePathWaterAndLedgeSplitter : ITrianglePathSplitter {
    TrianglePathWaterAndLedgeSplitter(const BSPathingRequest& request, float radius)
        : request(request), actorRadius(radius)
    {}

    virtual ~TrianglePathWaterAndLedgeSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& current, const BSFastNavmeshEdgeHandle& edge,
                             const BSFastNavmeshTriLocation& next, TrianglePathSplitData& split);
    virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment& segment,
                                                          BSScrapArray<BSPathingNode>& nodes,
                                                          ISmoothingRayValidator*& validator,
                                                          IPathingNodeGenerator*& generator);

    const BSPathingRequest& request;
    float actorRadius;
    GenerateNodeForArcParameters arcParameters;
    BSScrapArray<ISmoothingRayValidator*> rayValidators;
    BSScrapArray<IPathingNodeGenerator*> nodeGenerators;
};

class BSPathing {
public:
    bool PiecewiseSmoothPath(BSPathingRequest& request, BSPathingSolution& solution, IPathSmootherRayCast& rayCast,
                             const NiPoint3& start, const NiPoint3& goal,
                             BSScrapArray<BSFastNavmeshEdgeHandle>& segmentEdges,
                             const BSScrapArray<BSFastNavmeshTriLocation>& triangles,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& edges) const;
    bool PiecewiseSmoothPath(BSPathingRequest& request, BSPathingSolution& solution, IPathSmootherRayCast& rayCast,
                             ITrianglePathSplitter& splitter, const NiPoint3& start, const NiPoint3& goal,
                             BSScrapArray<BSFastNavmeshEdgeHandle>& segmentEdges,
                             const BSScrapArray<BSFastNavmeshTriLocation>& triangles,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& edges) const;
};

// src: PC_PDB_2019 0x1424929c0
bool BSPathing::PiecewiseSmoothPath(BSPathingRequest& request, BSPathingSolution& solution,
                                    IPathSmootherRayCast& rayCast, const NiPoint3& start, const NiPoint3& goal,
                                    BSScrapArray<BSFastNavmeshEdgeHandle>& segmentEdges,
                                    const BSScrapArray<BSFastNavmeshTriLocation>& triangles,
                                    const BSScrapArray<BSFastNavmeshEdgeHandle>& edges) const
{
    TrianglePathWaterAndLedgeSplitter splitter(request, request.GetActorRadius());
    return PiecewiseSmoothPath(request, solution, rayCast, splitter, start, goal, segmentEdges, triangles, edges);
}
}   // namespace f4m_1424929c0
