// src/f4staging/f4blk_140860000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140869810
namespace f4m_140869810 {
struct CombatNavmeshSearchNode
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

struct BSFastNavmeshEdgeHandle
{
    uint64_t unk00, unk08, unk10;
};

template <class TNode, class TEdge>
struct AStarNode
{
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class TNode, class TEdge>
struct AStarQueue
{
    float fMaxFitness;
    AStarNode<TNode, TEdge>* Buckets[20];

    void AddNode(AStarNode<TNode, TEdge>* apNode);
};

extern float DAT_142d00110;

// src: PC_PDB_2019 0x140869810
void AStarQueue<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>::AddNode(AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* apNode)
{
    typedef AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> Node;

    float fitness = apNode->fHeuristic + apNode->fCost;
    uint32_t index;

    if (fitness >= fMaxFitness)
        index = 19;
    else
        index = (uint32_t)(19.0f * fitness / fMaxFitness);

    Node** slot = &Buckets[index];

    if (*slot)
    {
        do
        {
            Node* current = *slot;
            float currentFitness = current->fHeuristic + current->fCost;
            if (currentFitness >= fitness)
                break;
            slot = &current->pNextNode;
        } while (*slot);

        if (*slot)
            (*slot)->ppPrevNode = &apNode->pNextNode;
    }

    Node* nextNode = *slot;
    apNode->ppPrevNode = slot;
    apNode->pNextNode = nextNode;
    *slot = apNode;
}
}   // namespace f4m_140869810

// @f4 0x140869890
namespace f4m_140869890 {
struct BSNavmeshTriangleHandle {
    void *pNavmesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned edge;
};

template <class Location, class Edge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    Location NodeData;
    Edge EdgeData;
    unsigned __int64 uiKey;
    AStarNode *pParent;
    AStarNode **ppPrev;
    AStarNode *pNext;

    void Unlink() {
        if (ppPrev)
            *ppPrev = pNext;
        if (pNext)
            pNext->ppPrev = ppPrev;
        ppPrev = 0;
        pNext = 0;
    }
};

struct BSTObjectArenaHeapAlloc {
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    template <class U> T *Allocate(const U &arU);

    char arenaData[0x38];
};

template <class Location, class Edge, int N>
class AStarNodeHeap : public BSTObjectArena<AStarNode<Location, Edge>, BSTObjectArenaHeapAlloc, N> {
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Flags>
class BSTBTreePolicy {
public:
    struct Node {
        Entry Entries[84];
        Node *pChildren[85];
        unsigned int uiCount;
    };

    bool GetAtImpl(const Key &akKey, Value &arValue) const {
        Node *pNode = pRoot;
        while (pNode) {
            unsigned int uiCount = pNode->uiCount;
            unsigned int uiLow = 0;
            unsigned int uiHigh = uiCount;
            while (uiLow < uiHigh) {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (akKey <= pNode->Entries[uiMid].key)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->Entries[uiHigh].key == akKey) {
                arValue = pNode->Entries[uiHigh].value;
                return true;
            }
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }
    bool SetAtImpl(const Key &akKey, const Value &arValue);

    void *pAllocator;
    Node *pRoot;
    unsigned int uiSize;
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Flags>
class BSTBTree {
public:
    bool Find(const Key &akKey, Value &arValue) const { return Policy.GetAtImpl(akKey, arValue); }

    void *pArena;
    BSTBTreePolicy<Key, Value, Entry, Alloc, NodeSize, Flags> Policy;
};

template <class Location, class Edge>
class AStarQueue {
public:
    void AddNode(AStarNode<Location, Edge> *apNode);

    char queueData[0xa8];
};

class AStarSearchBase {
public:
    void *pSearchBase;
};

template <class Location, class Edge, int N>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry {
        unsigned __int64 key;
        AStarNode<Location, Edge> *value;
    };

    virtual ~AStarSearch();
    AStarNode<Location, Edge> *AddNode(unsigned __int64 aiKey, const Location &aNodeData, float afCost, float afHeuristic);

    enum NodeResult { Added, Improved, Rejected };

    AStarNodeHeap<Location, Edge, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<Location, Edge> *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<Location, Edge> SearchQueue;
};

template <>
// src: PC_PDB_2019 0x140869890
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *
AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(unsigned __int64 aiKey, const CombatNavmeshSearchNode &aNodeData, float afCost, float afHeuristic)
{
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *pastarNode = 0;
    auto &queue = SearchQueue;
    auto &policy = AStarNodeMap.Policy;
    unsigned __int64 key = aiKey;
    NodeResult result;
    if (AStarNodeMap.Find(key, pastarNode)) {
        if (afCost >= pastarNode->fCost) {
            result = Rejected;
        } else {
            pastarNode->Unlink();
            pastarNode->fCost = afCost;
            result = Improved;
        }
    } else {
        pastarNode = NodeHeap.Allocate(aNodeData);
        pastarNode->uiKey = key;
        pastarNode->fCost = afCost;
        policy.SetAtImpl(key, pastarNode);
        result = Added;
    }
    switch (result) {
    case Added:
        pastarNode->fHeuristic = afHeuristic;
        queue.AddNode(pastarNode);
        break;
    case Improved:
        break;
    default:
        pastarNode = 0;
    }
    return pastarNode;
}
}   // namespace f4m_140869890

// @f4 0x140869fa0
namespace f4m_140869fa0 {
// src: reasoned name. An object that remembers the first result it built, at +0x120.
struct FirstResultKeeper {
    char unk000[0x120];
    void* firstResult;  // 120
};

void* FUN_140869890(FirstResultKeeper* keeper, void* a, void* b, void* c, float d);  // builds a result

// src: reasoned name (a forwarder). Builds a result and keeps it when it is the first.
void FUN_140869fa0(FirstResultKeeper* keeper, void* a, void* b, void* c, float d)
{
    void* result = FUN_140869890(keeper, a, b, c, d);
    if (!keeper->firstResult) {
        keeper->firstResult = result;
    }
}
}   // namespace f4m_140869fa0
