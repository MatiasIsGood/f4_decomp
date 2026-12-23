// src/f4staging/f4blk_142510000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x14251a600
namespace f4m_14251a600 {
struct BSFastNavmeshEdgeHandle;
struct INavmeshSearchFilterSet;
class BSNavmesh {
  public:
    virtual ~BSNavmesh();
    virtual unsigned GetID() const;
};
struct NiPoint3 {
    float x, y, z;
    void Copy(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
    float DistanceTo(const NiPoint3 &p) const {
        float dx = x - p.x, dy = y - p.y, dz = z - p.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};
struct BSFastNavmeshTriHandle {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 position;
    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs) {
        mesh = rhs.mesh;
        triangle = rhs.triangle;
        position.Copy(rhs.position);
        return *this;
    }
    unsigned __int64 Key() const { return static_cast<unsigned __int64>(mesh->GetID() << 16) | triangle; }
};
class BSScrapArrayAllocator {
  public:
    void *heap;
    void *data;
    unsigned capacity;
    void *GetData() const { return data; }
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    const T *Entries() const { return static_cast<const T *>(GetData()); }
    const T &operator[](unsigned i) const { return Entries()[i]; }
    unsigned GetSize() const { return size; }
    void Clear() {
        if (data)
            size = 0;
    }
};
class SearchNode {
  public:
    char searchData[80];
    SearchNode **previousLink;
    SearchNode *next;
};
class BSNavmeshSearch;
void FUN_14078cca0(BSNavmeshSearch *);
SearchNode *FUN_140783ea0(BSNavmeshSearch *, unsigned __int64, const BSFastNavmeshTriLocation &, float,
                          float);
bool FUN_1424a4370();
__int64 FUN_141b158f0();
bool FUN_140784410(BSNavmeshSearch *);
void FUN_1407820f0(BSNavmeshSearch *, SearchNode *, BSScrapArray<BSFastNavmeshTriLocation> &,
                   BSScrapArray<BSFastNavmeshEdgeHandle> &);
extern float DAT_1438a6b28;

class BSNavmeshSearch {
    char nodeHeapAndMap[104];
    float fMaxFitness;
    SearchNode *Buckets[20];
    SearchNode *pBestNodeSoFar;
    SearchNode *pLastSearchedNode;
    SearchNode *pStartAStarNode;
    __int64 startTime, timeLimit;
    char connectedNodes[40];
    bool bIsRunningInTasklet;
    BSFastNavmeshTriLocation StartNode, GoalNode;
    INavmeshSearchFilterSet *pFilters;
    float fPreferredTriangleMultiplier;

    void AddStartNode(unsigned __int64 key, const BSFastNavmeshTriLocation &location, float cost) {
        SearchNode *node = FUN_140783ea0(this, key, location, 0.0f, cost);
        if (!pStartAStarNode)
            pStartAStarNode = node;
    }
    bool FinishSearch(SearchNode *&best) {
        while (pLastSearchedNode && (!timeLimit || FUN_141b158f0() - startTime <= timeLimit)) {
            if (!FUN_140784410(this))
                continue;
            best = pBestNodeSoFar;
            if (!best)
                break;
            return true;
        }
        best = pBestNodeSoFar;
        return false;
    }
    SearchNode *PopBest() {
        SearchNode *first = 0;
        for (unsigned i = 0; i < 20; ++i) {
            SearchNode *&head = Buckets[i];
            if (head) {
                first = head;
                if (first->next) {
                    first->next->previousLink = &head;
                    head = head->next;
                } else {
                    head = 0;
                }
                first->previousLink = 0;
                first->next = 0;
                break;
            }
        }
        return first;
    }

  public:
    bool BuildNodePath(const BSFastNavmeshTriLocation &arStartNode,
                       const BSFastNavmeshTriLocation &arGoalNode,
                       BSScrapArray<BSFastNavmeshTriLocation> &arReturnNodeArray,
                       BSScrapArray<BSFastNavmeshEdgeHandle> &arReturnLinkArray,
                       INavmeshSearchFilterSet &arFilters,
                       const BSScrapArray<BSFastNavmeshTriLocation> *apOptionalStartsArray);
};

// src: PC_PDB_2019 0x14251a600
bool BSNavmeshSearch::BuildNodePath(const BSFastNavmeshTriLocation &arStartNode,
                                    const BSFastNavmeshTriLocation &arGoalNode,
                                    BSScrapArray<BSFastNavmeshTriLocation> &arReturnNodeArray,
                                    BSScrapArray<BSFastNavmeshEdgeHandle> &arReturnLinkArray,
                                    INavmeshSearchFilterSet &arFilters,
                                    const BSScrapArray<BSFastNavmeshTriLocation> *apOptionalStartsArray) {
    arReturnNodeArray.Clear();
    arReturnLinkArray.Clear();
    FUN_14078cca0(this);
    StartNode = arStartNode;
    GoalNode = arGoalNode;
    float maxDistance = 0.0f;
    const float dx = StartNode.position.x - GoalNode.position.x;
    const float dy = StartNode.position.y - GoalNode.position.y;
    const float dz = StartNode.position.z - GoalNode.position.z;
    float squared = dx * dx;
    squared += dy * dy;
    squared += dz * dz;
    float distance = sqrtf(squared);
    if (distance > maxDistance)
        maxDistance = distance;
    AddStartNode(StartNode.Key(), StartNode, distance);
    if (apOptionalStartsArray) {
        for (unsigned i = 0; i < apOptionalStartsArray->GetSize(); ++i) {
            const BSFastNavmeshTriLocation &start = (*apOptionalStartsArray)[i];
            distance = start.position.DistanceTo(GoalNode.position);
            AddStartNode(start.Key(), (*apOptionalStartsArray)[i], distance);
            if (distance > maxDistance)
                maxDistance = distance;
        }
    }
    float fitness = maxDistance * DAT_1438a6b28;
    pFilters = &arFilters;
    fMaxFitness = fitness;
    bIsRunningInTasklet = FUN_1424a4370();
    if (!pLastSearchedNode)
        pBestNodeSoFar = pLastSearchedNode = PopBest();
    SearchNode *best;
    bool complete = FinishSearch(best);
    if (best && !pLastSearchedNode)
        FUN_1407820f0(this, best, arReturnNodeArray, arReturnLinkArray);
    pFilters = 0;
    return complete;
}
}   // namespace f4m_14251a600
