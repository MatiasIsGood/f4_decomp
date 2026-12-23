// src/f4staging/f4blk_1424c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1424cc940
namespace f4m_1424cc940 {
class ScrapHeap;

extern "C" void FUN_141b10fc0(BSTArrayBase* array); // BSTArrayBase destructor.

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;
struct BSPathSmootherPOV;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshVertHandle;

template <class Node, class Link> class AStarNode;
template <class T, unsigned int Count> class BSTSmallArray;

template <class Node, class Link, unsigned int Count>
class AStarSearch {
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* node,
                                    BSTSmallArray<AStarNode<Node, Link>*, Count>& connections) = 0;

protected:
    uint64_t searchState[0x210 / sizeof(uint64_t)];
};

class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
public:
    virtual ~BSPathSmootherPOVSearch();
    virtual bool GetNodeConnections(
        const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* node,
        BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& connections);

private:
    uint64_t smootherState[2];
    BSScrapArray<BSPathSmootherPOV> pointsOfView;
    BSScrapArray<BSPathSmootherPOV*> pointLinks;
    BSScrapArray<BSFastNavmeshEdgeHandle> crossedEdges;
    BSScrapArray<BSFastNavmeshVertHandle> edgeVertices;
    BSScrapArray<BSPathSmootherPOV*> avoidPoints;
    BSScrapArray<BSPathSmootherPOV*> goalPoints;
};

// src: PC_PDB_2019 0x1424cc940
BSPathSmootherPOVSearch::~BSPathSmootherPOVSearch()
{
}
}   // namespace f4m_1424cc940
