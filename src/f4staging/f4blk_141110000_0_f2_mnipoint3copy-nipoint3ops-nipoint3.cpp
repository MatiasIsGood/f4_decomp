// src/f4staging/f4blk_141110000_0_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>

// @f4 0x141110020
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141110020 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 CombatNavmeshSearchT::AddGoalNode, and the project's
// verified Follow/Standard instantiation for its shared node and flag operations.


struct TraversalFlags;
struct PreferredLocationResult {
  TraversalFlags flag() const;
  unsigned value;
  PreferredLocationResult(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Preferred = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags PreferredLocationResult::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Preferred;
}
inline float distanceSquared(const NiPoint3& a, const NiPoint3& b) {
  NiPoint3 delta = a - b;
  return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}
struct BSFastNavmeshTriHandle {
  const struct BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshTriHandle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  BSFastNavmeshTriHandle surface;
  NiPoint3 position;
  unsigned char padding1C[4];
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct CombatAStarNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  CombatAStarNode *parent;
  CombatAStarNode **previous;
  CombatAStarNode *next;
  CombatAStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CombatPathingSearchArea;
struct CombatPathingRequest {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CombatPathingSearchArea *searchArea;
};
struct CombatPathingSearchPolicyStandard { char policyState[0x18]; };
struct AttackTunnelPolicy : CombatPathingSearchPolicyStandard {
  float fallback;
  float calculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                      const BSFastNavmeshEdgeHandle&, float) const;
};
struct CombatNavmeshSearch {
  char searchState[0x118];
  CombatAStarNode *lastSearchedNode;
};
struct CombatAttackLocationSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  CombatPathingRequest *settings;
  char goalState[0x1d0 - 0x178];
  CombatNavmeshSearch *goalSearch;
  char attackState[0x268 - 0x1d8];
  AttackTunnelPolicy policy;
};
extern bool FUN_14086c350(CombatPathingSearchArea *, const NiPoint3 &, float);
inline PreferredLocationResult checkPreferredLocation(const CombatPathingRequest &settings,
                         const NiPoint3 &point) {
  if (settings.searchArea && FUN_14086c350(settings.searchArea, point, settings.radius))
    return PreferredLocationResult(true);
  return PreferredLocationResult(false);
}
extern float FUN_1411ec8d0(const CombatPathingSearchPolicyStandard &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
inline float AttackTunnelPolicy::calculateCost(const CombatNavmeshSearchNode& from,
    const CombatNavmeshSearchNode& to, const BSFastNavmeshEdgeHandle& edge, float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return FUN_1411ec8d0(*this, from, to, edge, length);
}
extern void *FUN_14087aef0(void *);
extern void FUN_140869810(void *, CombatAStarNode *);
extern float DAT_143724398; // preferred-area cost multiplier
extern float DAT_1437227c0; // attack heuristic scale
extern float DAT_1437227d8; // attack heuristic offset
extern const float DAT_142c48d68; // Maximum path cost (FLT_MAX)
inline float getAttackHeuristic(const CombatAttackLocationSearch* search) {
  float previous = search->goalSearch->lastSearchedNode->heuristic;
  if (previous > 0.0f)
    return previous * DAT_1437227c0 + DAT_1437227d8;
  return 0.0f;
}
// src: RTTI identifies the FindAttackLocation goal and Tunnel<Standard> search policy.
CombatAStarNode *FUN_141110020(CombatAttackLocationSearch *search, CombatAStarNode *source,
                          const NiPoint3 &position, unsigned short edge) {
  CombatAStarNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  PreferredLocationResult preferred = checkPreferredLocation(*search->settings, source->location.position);
  CombatNavmeshSearchNode location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = preferred.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const NiPoint3& candidatePoint = location.position;
  const float areaCost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  float cost = getAttackHeuristic(search);
  cost *= areaCost;
  if (!(cost >= DAT_142c48d68)) {
    CombatAStarNode *parent = source->parent ? source->parent : source;
    // The game default-constructs the edge handle for this synthetic goal link.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(distanceSquared(candidatePoint, parent->location.position));
    float segment = search->policy.calculateCost(parent->location, location,
                                  segmentKey, length);
    if (!(segment >= DAT_142c48d68)) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      CombatAStarNode *node =
          ::new (FUN_14087aef0(search->pool)) CombatAStarNode(location);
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

}   // namespace f4m_141110020
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411102d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411102d0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 CombatNavmeshSearchT::AddGoalNode, and the project's
// verified Follow/Standard instantiation for its shared node and flag operations.
struct TraversalFlags;
struct PreferredLocationResult {
  TraversalFlags flag() const;
  unsigned value;
  PreferredLocationResult(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Preferred = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags PreferredLocationResult::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Preferred;
}
inline float distanceSquared(const NiPoint3& a, const NiPoint3& b) {
  NiPoint3 delta = a - b;
  return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}
struct BSFastNavmeshTriHandle {
  const struct BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshTriHandle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  BSFastNavmeshTriHandle surface;
  NiPoint3 position;
  unsigned char padding1C[4];
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct CombatAStarNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  CombatAStarNode *parent;
  CombatAStarNode **previous;
  CombatAStarNode *next;
  CombatAStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CombatPathingSearchArea;
struct CombatPathingRequest {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CombatPathingSearchArea *searchArea;
};
struct CombatPathingSearchPolicyStandard { char policyState[0x18]; };
struct CombatNavmeshSearch {
  char searchState[0x118];
  CombatAStarNode *lastSearchedNode;
};
struct CombatAttackLocationSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  CombatPathingRequest *settings;
  char goalState[0x1d0 - 0x178];
  CombatNavmeshSearch *goalSearch;
  char attackState[0x268 - 0x1d8];
  CombatPathingSearchPolicyStandard policy;
};
extern bool FUN_14086c350(CombatPathingSearchArea *, const NiPoint3 &, float);
inline PreferredLocationResult checkPreferredLocation(const CombatPathingRequest &settings,
                         const NiPoint3 &point) {
  if (settings.searchArea && FUN_14086c350(settings.searchArea, point, settings.radius))
    return PreferredLocationResult(true);
  return PreferredLocationResult(false);
}
extern float FUN_1411ec8d0(const CombatPathingSearchPolicyStandard &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern void *FUN_14087aef0(void *);
extern void FUN_140869810(void *, CombatAStarNode *);
extern float DAT_143724398; // preferred-area cost multiplier
extern float DAT_1437227c0; // attack heuristic scale
extern float DAT_1437227d8; // attack heuristic offset
extern const float DAT_142c48d68; // Maximum path cost (FLT_MAX)
inline float getAttackHeuristic(const CombatAttackLocationSearch* search) {
  float previous = search->goalSearch->lastSearchedNode->heuristic;
  if (previous > 0.0f)
    return previous * DAT_1437227c0 + DAT_1437227d8;
  return 0.0f;
}
// src: RTTI identifies the FindAttackLocation goal and Standard search policy.
CombatAStarNode *FUN_1411102d0(CombatAttackLocationSearch *search, CombatAStarNode *source,
                          const NiPoint3 &position, unsigned short edge) {
  CombatAStarNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  PreferredLocationResult preferred = checkPreferredLocation(*search->settings, source->location.position);
  CombatNavmeshSearchNode location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = preferred.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const NiPoint3& candidatePoint = location.position;
  const float areaCost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  float cost = getAttackHeuristic(search);
  cost *= areaCost;
  if (!(cost >= DAT_142c48d68)) {
    CombatAStarNode *parent = source->parent ? source->parent : source;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(distanceSquared(candidatePoint, parent->location.position));
    float segment = FUN_1411ec8d0(search->policy, parent->location, location,
                                  segmentKey, length);
    if (!(segment >= DAT_142c48d68)) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      CombatAStarNode *node =
          ::new (FUN_14087aef0(search->pool)) CombatAStarNode(location);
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
}   // namespace f4m_1411102d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
