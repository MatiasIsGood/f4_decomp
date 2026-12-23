// src/f4staging/f4blk_141120000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <new>
#include <type_traits>

// @f4 0x14112c7e0
namespace f4m_14112c7e0 {


// Layouts used here follow the PC development symbols and the 1.10.163 code.
class NavMeshInfo;

// src: PC_PDB_2019 0x14112c7e0 (node and edge types)
struct BSFastNavmeshTriHandle
{
    NavMeshInfo *pNavMeshInfo;
    unsigned short usTriangleIndex;

    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &rhs)
    {
        pNavMeshInfo = rhs.pNavMeshInfo;
        usTriangleIndex = rhs.usTriangleIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;

    void SetPosition(const NiPoint3 &position)
    {
        Position.x = position.x;
        Position.y = position.y;
        Position.z = position.z;
    }

    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs)
    {
        BSFastNavmeshTriHandle::operator=(rhs);
        SetPosition(rhs.Position);
        return *this;
    }
};

template <class T> class CombatFlagsT
{
    T flags;

  public:
    CombatFlagsT() : flags(0)
    {
    }
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
  public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags()
    {
    }
};

template <class Node, class Link> class AStarNode
{
  public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
    AStarNode **ppPrevNode;
    AStarNode *pNextNode;

    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
typedef unsigned __int64 NodeKey;

struct BSTObjectArenaHeapAlloc
{
};

// src: PC_PDB_2019 0x14087aef0
template <class T, class Allocator, unsigned BlockSize> class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaState;

    void *Reserve();

  public:
    void Create(T *&out)
    {
        void *storage = Reserve();
        if (storage)
            out = ::new (storage) T;
        else
            out = 0;
    }
};

// src: PC_PDB_2019 0x14087d640
template <class Key, class Value, class Entry, class Allocator, unsigned PageSize, unsigned Options>
class BSTBTreePolicy
{
    struct Node
    {
        // A page reserves room for its child pointers, entry count, and alignment.
        enum
        {
            kEntryCapacity =
                (PageSize - sizeof(void *) - sizeof(unsigned)) / (sizeof(Entry) + sizeof(void *))
        };
        Entry entries[kEntryCapacity];
        Node *children[kEntryCapacity + 1];
        unsigned count;
    };

    uint64_t treeState;
    Node *root;

  public:
    bool SetAtImpl(const Key &key, const Value &value);

    // src: PC_PDB_2019 0x14085ae10 (Search<ExtractValueFunctor>)
  private:
    struct ExtractValueFunctor
    {
        Value &output;
        void operator()(const Entry &entry) const
        {
            output = entry.value;
        }
    };
    template <class Functor> static bool Search(const Node *node, const Key &key, Functor &visit)
    {
        do
        {
            unsigned lo = 0;
            const unsigned count = node->count;
            unsigned hi = count;
            if (hi)
            {
                do
                {
                    unsigned mid = (lo + hi) / 2;
                    if (key <= node->entries[mid].key)
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->entries[hi].key == key)
                {
                    const Entry &entry = node->entries[hi];
                    visit(entry);
                    return true;
                }
            }
            node = node->children[hi];
        } while (node);
        return false;
    }

  public:
    bool Find(const Key &key, Value &value) const
    {
        ExtractValueFunctor extract = {value};
        return root && Search(root, key, extract);
    }
};

// src: PC_PDB_2019 0x14087d640 (AStarSearch and its map entry)
template <class Node, class Link, unsigned Flags> class AStarSearch
{
  protected:
    typedef AStarNode<Node, Link> SearchNode;
    struct MapEntry
    {
        NodeKey key;
        SearchNode *value;
    };

    std::aligned_storage<0x10, 8>::type searchHeader;
    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodeArena;
    BSTBTreePolicy<NodeKey, SearchNode *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> nodeMap;

    enum NodeUpdate
    {
        Created,
        Improved,
        Unchanged
    };
    static NodeUpdate UpdateNode(CombatAStarNode *&pnode, float cost)
    {
        if (cost >= pnode->fCost)
            return Unchanged;
        else
        {
            CombatAStarNode *existing = pnode;
            if (existing->ppPrevNode)
                *existing->ppPrevNode = existing->pNextNode;
            if (existing->pNextNode)
                existing->pNextNode->ppPrevNode = existing->ppPrevNode;
            existing->ppPrevNode = 0;
            existing->pNextNode = 0;
            pnode->fCost = cost;
            return Improved;
        }
    }
};

// src: reasoned name for the search bounds and distance limits
struct CombatNavmeshSearchLimits
{
    std::aligned_storage<0x10, 8>::type requestState;
    NiPoint3 center;
    std::aligned_storage<0x130, 4>::type filterState;
    float radius;
    float distanceLimit;
};

// src: PC_PDB_2019 0x14112c7e0 (search and policy base types)
// The state spans cover portions of the base layouts unused by node creation.
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
    std::aligned_storage<0x110, 8>::type navmeshSearchState;

  protected:
    const CombatNavmeshSearchLimits *pSearchLimits;

  private:
    std::aligned_storage<0x58, 8>::type navmeshSearchContext;
};

class CombatPathingGoalPolicyDistract
{
    std::aligned_storage<0x18, 8>::type goalState;

  protected:
    NiPoint3 GoalPosition;

  private:
    std::aligned_storage<0xc, 4>::type goalOptions;
};

// src: PC_PDB_2019 0x14111af30
class CombatPathingSearchPolicyFlank
{
  public:
    unsigned GetNodeKey(const CombatNavmeshSearchNode &node);
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance);
};

class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank
{
    std::aligned_storage<0x58, 8>::type pathingCostState;

  protected:
    float fTunnelCost;
};

template <class Policy> class CombatPathingSearchPolicyTunnel : public Policy
{
  protected:
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance)
    {
        if (link.usTriangleIndex == 0xffff)
            return this->fTunnelCost;
        return Policy::CalculateCost(parent, node, link, distance);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
  protected:
    CombatAStarNode *CreateNode(const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
                                const BSFastNavmeshEdgeHandle &arLink);
};

extern const float DAT_142c48d68;

// src: reasoned names for position and distance calculations
inline float SquaredDistance(const NiPoint3 &position, const NiPoint3 &origin)
{
    const float x = position.x - origin.x;
    const float y = position.y - origin.y;
    const float z = position.z - origin.z;
    return x * x + y * y + z * z;
}

inline float Distance(const NiPoint3 &position, const NiPoint3 &origin)
{
    return sqrtf(SquaredDistance(position, origin));
}

// src: PC_PDB_2019 0x14112c7e0
template <class GoalPolicy, class SearchPolicy>
CombatAStarNode *CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CreateNode(
    const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
    const BSFastNavmeshEdgeHandle &arLink)
{
    CombatAStarNode *pnode = 0;
    if (apParentNode)
    {
        const CombatNavmeshSearchLimits *limits = pSearchLimits;
        const float radius = limits->radius;
        if (radius >= DAT_142c48d68 ||
            !(SquaredDistance(arNode.Position, limits->center) > radius * radius))
        {
            const float length = Distance(arNode.Position, apParentNode->NodeData.Position);
            const float distance = length + apParentNode->NodeData.fDistance;
            if (!(distance > limits->distanceLimit))
            {
                float cost = CalculateCost(apParentNode->NodeData, arNode, arLink, length);
                if (!(cost >= DAT_142c48d68))
                {
                    cost += apParentNode->fCost;
                    const NodeKey key = GetNodeKey(arNode);
                    NodeUpdate update;
                    bool found = nodeMap.Find(key, pnode);
                    if (found)
                    {
                        update = UpdateNode(pnode, cost);
                    }
                    else
                    {
                        nodeArena.Create(pnode);
                        pnode->iKey = key;
                        pnode->fCost = cost;
                        nodeMap.SetAtImpl(key, pnode);
                        update = Created;
                    }

                    switch (update)
                    {
                    case Created:
                        pnode->NodeData = arNode;
                        pnode->NodeData.fDistance = distance;
                        pnode->fHeuristic = Distance(arNode.Position, GoalPosition);
                        pnode->ParentLink = arLink;
                        break;
                    case Improved:
                        pnode->ParentLink = arLink;
                        pnode->NodeData.SetPosition(arNode.Position);
                        pnode->NodeData.fDistance = distance;
                        break;
                    default:
                        pnode = 0;
                        break;
                    }
                }
            }
        }
    }
    return pnode;
}

template CombatAStarNode *CombatNavmeshSearchT<
    CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::
    CreateNode(const CombatAStarNode *, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &);
}   // namespace f4m_14112c7e0

// @f4 0x14112cbb0
namespace f4m_14112cbb0 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float FUN_14111c190(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
extern unsigned FUN_14111af30(CostPolicy &, const PathLocation &);
struct CostPolicy { unsigned char state; };
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct NavmeshSearchDistract {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  char goalOptions[12];
  CostPolicy policy;
};
extern const float DAT_142c48d68;
extern void *FUN_14087aef0(void *);
extern bool FUN_14087d640(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
SearchNode *FUN_14112cbb0(NavmeshSearchDistract *search, SearchNode *source,
                          const PathLocation &dest, const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost = FUN_14111c190(search->policy, source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          cost += source->cost;
          PathKey key = FUN_14111af30(search->policy, dest);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = FUN_14087aef0(search->frontierState.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            FUN_14087d640(&search->frontierState.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic =
                sqrtf(dest.position.squaredDistance(search->goal));
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_14112cbb0

// @f4 0x14112cf60
namespace f4m_14112cf60 {


// Layouts used here follow the PC development symbols and the 1.10.163 code.
class NavMeshInfo;

// src: PC_PDB_2019 0x14112cf60 (node and edge types)
struct BSFastNavmeshTriHandle
{
    NavMeshInfo *pNavMeshInfo;
    unsigned short usTriangleIndex;

    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &rhs)
    {
        pNavMeshInfo = rhs.pNavMeshInfo;
        usTriangleIndex = rhs.usTriangleIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;

    void SetPosition(const NiPoint3 &position)
    {
        Position.x = position.x;
        Position.y = position.y;
        Position.z = position.z;
    }

    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs)
    {
        BSFastNavmeshTriHandle::operator=(rhs);
        SetPosition(rhs.Position);
        return *this;
    }
};

template <class T> class CombatFlagsT
{
    T flags;

  public:
    CombatFlagsT() : flags(0)
    {
    }
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
  public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags()
    {
    }
};

template <class Node, class Link> class AStarNode
{
  public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
    AStarNode **ppPrevNode;
    AStarNode *pNextNode;

    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
typedef unsigned __int64 NodeKey;

struct BSTObjectArenaHeapAlloc
{
};

// src: PC_PDB_2019 0x14087aef0
template <class T, class Allocator, unsigned BlockSize> class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaState;

    void *Reserve();

  public:
    void Create(T *&out)
    {
        void *storage = Reserve();
        if (storage)
            out = ::new (storage) T;
        else
            out = 0;
    }
};

// src: PC_PDB_2019 0x14087d640
template <class Key, class Value, class Entry, class Allocator, unsigned PageSize, unsigned Options>
class BSTBTreePolicy
{
    struct Node
    {
        // A page reserves room for its child pointers, entry count, and alignment.
        enum
        {
            kEntryCapacity =
                (PageSize - sizeof(void *) - sizeof(unsigned)) / (sizeof(Entry) + sizeof(void *))
        };
        Entry entries[kEntryCapacity];
        Node *children[kEntryCapacity + 1];
        unsigned count;
    };

    uint64_t treeState;
    Node *root;

  public:
    bool SetAtImpl(const Key &key, const Value &value);

    // src: PC_PDB_2019 0x14085ae10 (Search<ExtractValueFunctor>)
  private:
    struct ExtractValueFunctor
    {
        Value &output;
        void operator()(const Entry &entry) const
        {
            output = entry.value;
        }
    };
    template <class Functor> static bool Search(const Node *node, const Key &key, Functor &visit)
    {
        do
        {
            unsigned lo = 0;
            const unsigned count = node->count;
            unsigned hi = count;
            if (hi)
            {
                do
                {
                    unsigned mid = (lo + hi) / 2;
                    if (key <= node->entries[mid].key)
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->entries[hi].key == key)
                {
                    const Entry &entry = node->entries[hi];
                    visit(entry);
                    return true;
                }
            }
            node = node->children[hi];
        } while (node);
        return false;
    }

  public:
    bool Find(const Key &key, Value &value) const
    {
        ExtractValueFunctor extract = {value};
        return root && Search(root, key, extract);
    }
};

// src: PC_PDB_2019 0x14087d640 (AStarSearch and its map entry)
template <class Node, class Link, unsigned Flags> class AStarSearch
{
  protected:
    typedef AStarNode<Node, Link> SearchNode;
    struct MapEntry
    {
        NodeKey key;
        SearchNode *value;
    };

    std::aligned_storage<0x10, 8>::type searchHeader;
    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodeArena;
    BSTBTreePolicy<NodeKey, SearchNode *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> nodeMap;

    enum NodeUpdate
    {
        Created,
        Improved,
        Unchanged
    };
    static NodeUpdate UpdateNode(CombatAStarNode *&pnode, float cost)
    {
        if (cost >= pnode->fCost)
            return Unchanged;
        else
        {
            CombatAStarNode *existing = pnode;
            if (existing->ppPrevNode)
                *existing->ppPrevNode = existing->pNextNode;
            if (existing->pNextNode)
                existing->pNextNode->ppPrevNode = existing->ppPrevNode;
            existing->ppPrevNode = 0;
            existing->pNextNode = 0;
            pnode->fCost = cost;
            return Improved;
        }
    }
};

// src: reasoned name for the search bounds and distance limits
struct CombatNavmeshSearchLimits
{
    std::aligned_storage<0x10, 8>::type requestState;
    NiPoint3 center;
    std::aligned_storage<0x130, 4>::type filterState;
    float radius;
    float distanceLimit;
};

// src: PC_PDB_2019 0x14112cf60 (search and policy base types)
// The state spans cover portions of the base layouts unused by node creation.
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
    std::aligned_storage<0x110, 8>::type navmeshSearchState;

  protected:
    const CombatNavmeshSearchLimits *pSearchLimits;

  private:
    std::aligned_storage<0x58, 8>::type navmeshSearchContext;
};

class CombatPathingGoalPolicyFlank
{
    std::aligned_storage<0x18, 8>::type goalState;

  protected:
    NiPoint3 GoalPosition;

  private:
    std::aligned_storage<0x14, 4>::type goalOptions;
};

// src: PC_PDB_2019 0x14111af30
class CombatPathingSearchPolicyFlank
{
  public:
    unsigned GetNodeKey(const CombatNavmeshSearchNode &node);
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance);

  private:
    std::aligned_storage<0x58, 8>::type pathingCostState;

  protected:
    float fTunnelCost;
};

template <class Policy> class CombatPathingSearchPolicyTunnel : public Policy
{
  protected:
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance)
    {
        if (link.usTriangleIndex == 0xffff)
            return this->fTunnelCost;
        return Policy::CalculateCost(parent, node, link, distance);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
  protected:
    CombatAStarNode *CreateNode(const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
                                const BSFastNavmeshEdgeHandle &arLink);
};

extern const float DAT_142c48d68;

// src: reasoned names for position and distance calculations
inline float SquaredDistance(const NiPoint3 &position, const NiPoint3 &origin)
{
    const float x = position.x - origin.x;
    const float y = position.y - origin.y;
    const float z = position.z - origin.z;
    return x * x + y * y + z * z;
}

inline float Distance(const NiPoint3 &position, const NiPoint3 &origin)
{
    return sqrtf(SquaredDistance(position, origin));
}

// src: PC_PDB_2019 0x14112cf60
template <class GoalPolicy, class SearchPolicy>
CombatAStarNode *CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CreateNode(
    const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
    const BSFastNavmeshEdgeHandle &arLink)
{
    CombatAStarNode *pnode = 0;
    if (apParentNode)
    {
        const CombatNavmeshSearchLimits *limits = pSearchLimits;
        const float radius = limits->radius;
        if (radius >= DAT_142c48d68 ||
            !(SquaredDistance(arNode.Position, limits->center) > radius * radius))
        {
            const float length = Distance(arNode.Position, apParentNode->NodeData.Position);
            const float distance = length + apParentNode->NodeData.fDistance;
            if (!(distance > limits->distanceLimit))
            {
                float cost = CalculateCost(apParentNode->NodeData, arNode, arLink, length);
                if (!(cost >= DAT_142c48d68))
                {
                    cost += apParentNode->fCost;
                    const NodeKey key = GetNodeKey(arNode);
                    NodeUpdate update;
                    bool found = nodeMap.Find(key, pnode);
                    if (found)
                    {
                        update = UpdateNode(pnode, cost);
                    }
                    else
                    {
                        nodeArena.Create(pnode);
                        pnode->iKey = key;
                        pnode->fCost = cost;
                        nodeMap.SetAtImpl(key, pnode);
                        update = Created;
                    }

                    switch (update)
                    {
                    case Created:
                        pnode->NodeData = arNode;
                        pnode->NodeData.fDistance = distance;
                        pnode->fHeuristic = Distance(arNode.Position, GoalPosition);
                        pnode->ParentLink = arLink;
                        break;
                    case Improved:
                        pnode->ParentLink = arLink;
                        pnode->NodeData.SetPosition(arNode.Position);
                        pnode->NodeData.fDistance = distance;
                        break;
                    default:
                        pnode = 0;
                        break;
                    }
                }
            }
        }
    }
    return pnode;
}

template CombatAStarNode *CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::
    CreateNode(const CombatAStarNode *, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &);
}   // namespace f4m_14112cf60
