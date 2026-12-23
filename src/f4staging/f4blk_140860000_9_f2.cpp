// src/f4staging/f4blk_140860000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140869090
namespace f4m_140869090 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct ChargeCostPolicy {};
struct ChargeSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x208 - 0x178];
  ChargeCostPolicy policy;
};
extern bool FUN_14086c350(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && FUN_14086c350(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float FUN_140852fa0(const ChargeCostPolicy &, const PathNodeLocation &,
                           const PathNodeLocation &, const SearchEdge &, float);
extern void *FUN_14087aef0(void *);
extern void FUN_140869810(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the Charge goal and Charge search policy.
SearchNode *FUN_140869090(ChargeSearch *search, SearchNode *source,
                          const PathPoint &position, unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;
    SearchEdge segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment = FUN_140852fa0(search->policy, parent->location, location,
                                  segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (FUN_14087aef0(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      FUN_140869810(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_140869090

// @f4 0x140869310
namespace f4m_140869310 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct WithdrawTunnelCostPolicy {
  char state[0x20];
  float fallback;
  float price(const PathNodeLocation &parent, const PathNodeLocation &location,
              const SearchEdge &edge, float length) const;
};
struct WithdrawTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1f8 - 0x178];
  WithdrawTunnelCostPolicy policy;
};
extern bool FUN_14086c350(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && FUN_14086c350(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float FUN_1408535e0(const WithdrawTunnelCostPolicy &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const SearchEdge &, float);
inline float WithdrawTunnelCostPolicy::price(const PathNodeLocation &parent,
                                             const PathNodeLocation &location,
                                             const SearchEdge &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return FUN_1408535e0(*this, parent, location, edge, length);
}
extern void *FUN_14087aef0(void *);
extern void FUN_140869810(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the Withdraw goal and Withdraw tunnel policy.
SearchNode *FUN_140869310(WithdrawTunnelSearch *search, SearchNode *source,
                          const PathPoint &position, unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    SearchEdge segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, location, segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (FUN_14087aef0(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      FUN_140869810(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_140869310

// @f4 0x140869590
namespace f4m_140869590 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct CombatNavmeshSearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  CombatNavmeshSearchNode *parent;
  CombatNavmeshSearchNode **previous;
  CombatNavmeshSearchNode *next;
  CombatNavmeshSearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
extern bool FUN_14086c350(CoverSet *, const PathPoint &, float);
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
  Coverage coverageAt(const PathPoint &point) const {
    if (cover && FUN_14086c350(cover, point, radius))
      return Coverage(true);
    return Coverage(false);
  }
};
struct CombatPathingGoalPolicyStandard {
  char state[0x28];
};
struct CombatPathingSearchPolicyStandard {
  const struct CombatSearchRequest *request;
  const struct CombatPathingState *state;
  bool reverse;
};
struct CombatNavmeshSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char searchState[0x58];
};
template <class GoalPolicy, class SearchPolicy>
struct CombatNavmeshSearchT : CombatNavmeshSearch, GoalPolicy, SearchPolicy {};
typedef CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,
                             CombatPathingSearchPolicyStandard>
    StandardNavmeshSearch;
extern float FUN_1408535e0(const CombatPathingSearchPolicyStandard &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const BSFastNavmeshEdgeHandle &, float);
extern void *FUN_14087aef0(void *);
extern void FUN_140869810(void *, CombatNavmeshSearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the Standard goal and Standard search policy.
CombatNavmeshSearchNode *FUN_140869590(StandardNavmeshSearch *search,
                                       CombatNavmeshSearchNode *source,
                                       const PathPoint &position,
                                       unsigned short edge) {
  CombatNavmeshSearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = search->settings->coverageAt(source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    CombatNavmeshSearchNode *parent = source->parent ? source->parent : source;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        FUN_1408535e0(*search, parent->location, location, segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      CombatNavmeshSearchNode *node =
          ::new (FUN_14087aef0(search->pool)) CombatNavmeshSearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      FUN_140869810(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_140869590

// @f4 0x140869a20
namespace f4m_140869a20 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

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
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &rhs)
    {
        triangle.pNavmesh = rhs.triangle.pNavmesh;
        triangle.usTriangle = rhs.triangle.usTriangle;
        edge = rhs.edge;
        return *this;
    }
};

template <class Node, class Link>
class AStarNode {
public:
    float fCost;
    Node NodeData;
    Link LinkData;
    unsigned __int64 uiKey;
    AStarNode *pParent;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;


template <class Node, class Link, int N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<Node, Link> *AddNode(unsigned __int64 aiKey, const Node &aNodeData, float afCost, float afHeuristic) throw();
    char heapAndQueue[0x110];
    AStarNode<Node, Link> *pLastSearchedNode;
    bool InProgress() const { return pLastSearchedNode != 0; }
    AStarNode<Node, Link> *GetLastSearchedNode() const { return pLastSearchedNode; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult) = 0;
    char searchData[0x1d0 - 0x120];
};

class CombatPathingGoalPolicyCharge {
public:
    char goalData[0x18];
    NiPoint3 GoalLocation;
    char goalPad[0x38 - 0x24];
};

struct CombatPathingLayerData {
    char pad[0x58];
    unsigned uiLayer;
};

class CombatPathingSearchPolicyCharge {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance) throw();
    CombatNavmeshSearch *pSearch;
    char policyPad[0x20 - 8];
    CombatPathingLayerData *pLayerData;
    char policyPad2[0x58 - 0x28];
    float fTunnelCost;
};

template <class Policy>
class CombatPathingSearchPolicyTunnel : public Policy {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance)
    {
        if (arConnection.triangle.usTriangle == 0xffff)
            return fTunnelCost;
        return Policy::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
    }
    unsigned GetLayer() const
    {
        if (pSearch->InProgress())
            return (unsigned)pSearch->GetLastSearchedNode()->uiKey & 0xf;
        return pLayerData->uiLayer;
    }
};

template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult);
};

static inline unsigned MakeKey(const CombatNavmeshSearchNode &arNode, unsigned auiLayer)
{
    return auiLayer | (((int)arNode.position.y & 0x3fff) << 4) | (((int)arNode.position.x << 18) & 0xfffc0000);
}

static inline float GetDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// src: PC_PDB_2019 0x140869a20
template <>
CombatAStarNode *CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >::AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode &kParent = apParentNode->NodeData;
    float fCost = CalculateCost(kParent, arNode, arLink, GetDistance(kParent.position, arNode.position));
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    fCost = fCost * afCostMult + apParentNode->fCost;
    unsigned uiKey = MakeKey(arNode, GetLayer());
    CombatAStarNode *pNode = AStarSearch::AddNode(uiKey, arNode, fCost, GetDistance(arNode.position, GoalLocation));
    if (pNode) {
        pNode->pParent = apParentNode;
        pNode->LinkData = arLink;
    }
    return pNode;
}
}   // namespace f4m_140869a20

// @f4 0x140869bb0
namespace f4m_140869bb0 {
class NiPoint3 {
public:
    float x, y, z;

    float Distance(const NiPoint3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex, Flags;
};

template<class Node, class Link>
class AStarNode {
public:
    float fCost, fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;

template<class Node, class Link, int Dimensions>
class AStarSearch {
    // The first five virtual slots are not used here.
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
public:
    AStarNode<Node, Link>* AddNode(unsigned __int64 key, const Node& node, float cost, float heuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
    // Size 0x1D0 is from the PDB (offset of the CombatPathingGoalPolicyCharge base); the members are unknown.
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    unsigned __int64 uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    unsigned __int64 uiUnknown1B8, uiUnknown1C0, uiUnknown1C8;  // +08..+1CF meaning unknown
};

// Size 0x38 is from the PDB. Only +0x18 is used here: the point the heuristic measures to (name inferred).
class CombatPathingGoalPolicyCharge {
protected:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;  // +00..+17 meaning unknown
    NiPoint3 goalPosition;
    float fUnknown24;                  // +24 meaning unknown
    unsigned __int64 uiUnknown28, uiUnknown30;  // +28..+37 meaning unknown
};

// Layouts unknown. Only the members this function reads are declared, at the offsets it reads.
struct UnknownLayerSource {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40;  // +00..+47 meaning unknown
    unsigned uiFlags;                  // +48, the low 4 bits are used as the key layer
    unsigned Layer() const { return uiFlags & 15; }
};
struct UnknownSearchContext {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    unsigned __int64 uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    unsigned __int64 uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    unsigned __int64 uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;  // +00..+117 meaning unknown
    UnknownLayerSource* pLayerSource;  // +118
    UnknownLayerSource* Source() const { return pLayerSource; }
};
struct UnknownDefaultLayer {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;  // +00..+57 meaning unknown
    unsigned uiLayer;                  // +58
};

class CombatPathingSearchPolicyCharge {
protected:
    unsigned GetLayer() const {
        return pContext->pLayerSource ? pContext->Source()->Layer() : pDefault->uiLayer;
    }
    UnknownSearchContext* pContext;    // +00
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18;  // +08..+1F meaning unknown
    UnknownDefaultLayer* pDefault;     // +20
public:
    float CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                        const BSFastNavmeshEdgeHandle&, float);
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&,
                                SearchNode*, float);
};

// src: PC_PDB_2019 0x140869bb0
template<>
SearchNode* CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
    SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parent = apParentNode->NodeData;
    float distance = parent.Location.Distance(arNode.Location);
    float cost = CalculateCost(parent, arNode, arLink, distance);
    const float maxCost = 1073741824.0f;
    cost = cost > maxCost ? maxCost : (cost >= 0.0f ? cost : 0.0f);
    float totalCost = apParentNode->fCost + cost * afCostMult;

    unsigned layer = GetLayer();
    int x = static_cast<int>(arNode.Location.x);
    int y = static_cast<int>(arNode.Location.y);
    unsigned key = layer | (((x & 0x3fff) << 18) | ((y & 0x3fff) << 4));

    SearchNode* result = CombatNavmeshSearch::AddNode(key, arNode, totalCost,
                                                       arNode.Location.Distance(goalPosition));
    if (result) {
        result->pParentAStarNode = apParentNode;
        result->ParentLink.pNavmesh = arLink.pNavmesh;
        result->ParentLink.usTriangle = arLink.usTriangle;
        result->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return result;
}
}   // namespace f4m_140869bb0

// @f4 0x140869d30
namespace f4m_140869d30 {
// AddNode of CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> >. // src: PC_PDB_2019 0x140869d30

struct BSNavmesh {
	virtual ~BSNavmesh();
	virtual uint32_t QNavmeshID(); // slot 1 // src: PDB 1.10.155
};

struct BSFastNavmeshEdgeHandle { // src: PDB 1.10.155
	BSNavmesh* pNavMesh;   // 0x00
	uint16_t usTriangle;   // 0x08
	char pad0A[6];
	int32_t iEdgeIndex;    // 0x10
};

struct CombatNavmeshSearchNode { // src: PDB 1.10.155
	BSNavmesh* pNavMesh;   // 0x00
	uint16_t usTriangle;   // 0x08
	char pad0A[6];
	NiPoint3 Location;     // 0x10
	char pad01C[0x0C];
};

struct AStarNode { // AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> // src: PDB 1.10.155
	float fCost;                        // 0x00
	uint32_t uiPad04;
	CombatNavmeshSearchNode NodeData;   // 0x08
	BSFastNavmeshEdgeHandle ParentLink; // 0x30
	char pad044[0x08];
	AStarNode* pParentAStarNode;        // 0x50
};

struct CombatPathingSearchPolicyWithdraw { // src: PDB 1.10.155
	char pad0[0x20];
	float fTunnelCost; // +0x20 in the policy subobject
};

struct CombatNavmeshSearchT { // CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
                              // CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> > // src: PDB 1.10.155
	char pad0000[0x1F8];
	CombatPathingSearchPolicyWithdraw Policy; // 0x1F8
};

extern float DAT_143724110; // fCombatPathingAddNodeMaxCost // src: PDB 1.10.155

float FUN_1408535e0(CombatPathingSearchPolicyWithdraw* pPolicy, const CombatNavmeshSearchNode* apPrevNode,
                    const CombatNavmeshSearchNode* arNode, const BSFastNavmeshEdgeHandle* arLink,
                    float afStraightDist); // CombatPathingSearchPolicyWithdraw::CalculateCost // src: PDB 1.10.155

AStarNode* FUN_140869890(CombatNavmeshSearchT* pSearch, uint32_t uiKey, const CombatNavmeshSearchNode* arNode,
                         float afCost, float afHeuristic); // AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode // src: PDB 1.10.155

AStarNode* FUN_140869d30(CombatNavmeshSearchT* pSearch, const CombatNavmeshSearchNode* arNode,
                         const BSFastNavmeshEdgeHandle* arLink, AStarNode* apParentNode, float afCostMult)
{
	CombatNavmeshSearchNode* pPrevNode = &apParentNode->NodeData;
	CombatPathingSearchPolicyWithdraw* pPolicy = &pSearch->Policy;
	float dx = pPrevNode->Location.x - arNode->Location.x;
	float dy = pPrevNode->Location.y - arNode->Location.y;
	float dz = pPrevNode->Location.z - arNode->Location.z;

	float fStepCost;
	if (arLink->usTriangle == 0xFFFF)
		fStepCost = pPolicy->fTunnelCost;
	else
		fStepCost = FUN_1408535e0(pPolicy, pPrevNode, arNode, arLink,
		                          sqrtf(dx * dx + dy * dy + dz * dz));

	if (fStepCost > DAT_143724110)
		fStepCost = DAT_143724110;
	else if (fStepCost < 0.0f)
		fStepCost = 0.0f;

	float fCost = apParentNode->fCost;
	uint32_t uiNavmeshID = arNode->pNavMesh->QNavmeshID();
	uint32_t uiKey = (uint32_t)arNode->usTriangle | (uiNavmeshID << 16);

	AStarNode* result = FUN_140869890(pSearch, uiKey, arNode, fStepCost * afCostMult + fCost,
	                                  0.0f);
	if (result != nullptr) {
		result->pParentAStarNode = apParentNode;
		result->ParentLink.pNavMesh = arLink->pNavMesh;
		result->ParentLink.usTriangle = arLink->usTriangle;
		result->ParentLink.iEdgeIndex = arLink->iEdgeIndex;
	}
	return result;
}
}   // namespace f4m_140869d30

// @f4 0x140869e70
namespace f4m_140869e70 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Length() const { return sqrtf(SqrLength()); }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetFormID() const;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arHandle)
    {
        pNavmesh = arHandle.pNavmesh;
        usTriangle = arHandle.usTriangle;
        return *this;
    }
    uint32_t GetKey() const { return (pNavmesh->GetFormID() << 16) | usTriangle; }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& arHandle)
    {
        BSFastNavmeshTriHandle::operator=(arHandle);
        iEdgeIndex = arHandle.iEdgeIndex;
        return *this;
    }
};

class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
public:
    NiPoint3 Location;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    char Flags;
};

template <class NodeT, class LinkT> class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

template <class NodeT, class LinkT, int N> class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<NodeT, LinkT>* AddNode(unsigned __int64 aiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                     CombatAStarNode* apParentNode, float afCostMult) = 0;

    uint64_t uiUnk008;
    uint64_t uiUnk010;
    uint64_t uiUnk018;
    uint64_t uiUnk020;
    uint64_t uiUnk028;
    uint64_t uiUnk030;
    uint64_t uiUnk038;
    uint64_t uiUnk040;
    uint64_t uiUnk048;
    uint64_t uiUnk050;
    uint64_t uiUnk058;
    uint64_t uiUnk060;
    uint64_t uiUnk068;
    uint64_t uiUnk070;
    uint64_t uiUnk078;
    uint64_t uiUnk080;
    uint64_t uiUnk088;
    uint64_t uiUnk090;
    uint64_t uiUnk098;
    uint64_t uiUnk0A0;
    uint64_t uiUnk0A8;
    uint64_t uiUnk0B0;
    uint64_t uiUnk0B8;
    uint64_t uiUnk0C0;
    uint64_t uiUnk0C8;
    uint64_t uiUnk0D0;
    uint64_t uiUnk0D8;
    uint64_t uiUnk0E0;
    uint64_t uiUnk0E8;
    uint64_t uiUnk0F0;
    uint64_t uiUnk0F8;
    uint64_t uiUnk100;
    uint64_t uiUnk108;
    uint64_t uiUnk110;
    uint64_t uiUnk118;
    uint64_t uiUnk120;
    uint64_t uiUnk128;
    uint64_t uiUnk130;
    uint64_t uiUnk138;
    uint64_t uiUnk140;
    uint64_t uiUnk148;
    uint64_t uiUnk150;
    uint64_t uiUnk158;
    uint64_t uiUnk160;
    uint64_t uiUnk168;
    uint64_t uiUnk170;
    uint64_t uiUnk178;
    uint64_t uiUnk180;
    uint64_t uiUnk188;
    uint64_t uiUnk190;
    uint64_t uiUnk198;
    uint64_t uiUnk1A0;
    uint64_t uiUnk1A8;
    uint64_t uiUnk1B0;
    uint64_t uiUnk1B8;
    uint64_t uiUnk1C0;
    uint64_t uiUnk1C8;
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
    uint64_t uiUnk18;
    uint64_t uiUnk20;
};

class CombatPathingSearchPolicyWithdraw {
public:
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance);

    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
    uint64_t uiUnk18;
};

extern float DAT_143724110;   // the largest cost a single step may add

template <class GoalPolicy, class SearchPolicy> class CombatNavmeshSearchT;

template <>
class CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>
    : public CombatNavmeshSearch, public CombatPathingGoalPolicyWithdraw, public CombatPathingSearchPolicyWithdraw {
public:
    virtual CombatAStarNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                     CombatAStarNode* apParentNode, float afCostMult);
};

// src: PC_PDB_2019 0x140869e70
CombatAStarNode* CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, CombatAStarNode* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& kParentData = apParentNode->NodeData;
    const float fDistance = (kParentData.Location - arNode.Location).Length();
    float fCost = CalculateCost(kParentData, arNode, arLink, fDistance);
    if (fCost > DAT_143724110)
        fCost = DAT_143724110;
    else if (!(fCost >= 0.0f))
        fCost = 0.0f;
    const float fParentCost = apParentNode->fCost;
    CombatAStarNode* pNode = AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
        arNode.GetKey(), arNode, fParentCost + fCost * afCostMult, 0.0f);
    if (pNode) {
        pNode->pParentAStarNode = apParentNode;
        pNode->ParentLink = arLink;
    }
    return pNode;
}
}   // namespace f4m_140869e70
