// src/f4staging/f4blk_1411f0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>
#include <cstdint>
#include <cmath>

// @f4 0x1411f37e0
namespace f4m_1411f37e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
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
struct StandardTunnelCostPolicy {
  char state[0x18];
  float fallback;
  float price(const PathNodeLocation &parent, const PathNodeLocation &location,
              const SearchEdge &edge, float length) const;
};
struct FlankDistantTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1f8 - 0x178];
  StandardTunnelCostPolicy policy;
};
extern bool FUN_14086c350(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && FUN_14086c350(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float FUN_1411ec8d0(const StandardTunnelCostPolicy &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const SearchEdge &, float);
inline float StandardTunnelCostPolicy::price(const PathNodeLocation &parent,
                                             const PathNodeLocation &location,
                                             const SearchEdge &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return FUN_1411ec8d0(*this, parent, location, edge, length);
}
extern void *FUN_14087aef0(void *);
extern void FUN_140869810(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the FlankDistant goal and Standard tunnel policy.
SearchNode *FUN_1411f37e0(FlankDistantTunnelSearch *search, SearchNode *source,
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
}   // namespace f4m_1411f37e0

// @f4 0x1411f3a60
namespace f4m_1411f3a60 {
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
struct StandardCostPolicy {};
struct MultiGoalStandardSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1f8 - 0x178];
  StandardCostPolicy policy;
};
extern bool FUN_14086c350(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && FUN_14086c350(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float FUN_1411ec8d0(const StandardCostPolicy &, const PathNodeLocation &,
                           const PathNodeLocation &, const SearchEdge &, float);
extern void *FUN_14087aef0(void *);
extern void FUN_140869810(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the MultiGoal goal and Standard search policy.
SearchNode *FUN_1411f3a60(MultiGoalStandardSearch *search, SearchNode *source,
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
    float segment = FUN_1411ec8d0(search->policy, parent->location, location,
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
}   // namespace f4m_1411f3a60

// @f4 0x1411f3ce0
namespace f4m_1411f3ce0 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float DAT_143724110;

struct NavMesh_FUN_1411f3ce0
{
    virtual void Unk00();
    virtual int GetID();
};

struct Location_FUN_1411f3ce0
{
    NavMesh_FUN_1411f3ce0* navmesh;
    unsigned short triangle;
    char pad0a[6];
    float x, y, z;
};

struct Parent_FUN_1411f3ce0
{
    void* navmesh;
    unsigned short triangle;
    char pad0a[6];
    unsigned int edge;
};

struct Node_FUN_1411f3ce0
{
    float cost;
    Location_FUN_1411f3ce0 location;
};

struct OpenNode_FUN_1411f3ce0
{
    char pad00[0x30];
    void* parentNavmesh;
    unsigned short parentTriangle;
    char pad3a[6];
    unsigned int parentEdge;
    char pad44[0xc];
    Node_FUN_1411f3ce0* parent;
};

struct Search_FUN_1411f3ce0;


struct Policy_FUN_1411f3ce0
{
    char pad00[0x18];
    float defaultCost;
};

float FUN_1411ec8d0(Policy_FUN_1411f3ce0* policy, Location_FUN_1411f3ce0* from, Location_FUN_1411f3ce0* to, Parent_FUN_1411f3ce0* edge, float distance);
OpenNode_FUN_1411f3ce0* FUN_140869890(Search_FUN_1411f3ce0* search, unsigned int key, Location_FUN_1411f3ce0* location, float cost, float distance);

struct Search_FUN_1411f3ce0
{
    char pad000[0x1e8];
    float goalX, goalY, goalZ;
    char pad1f4[0x4];
    Policy_FUN_1411f3ce0 policy;
};

void FUN_1411f3ce0(Search_FUN_1411f3ce0* self, Location_FUN_1411f3ce0* location, Parent_FUN_1411f3ce0* edge, Node_FUN_1411f3ce0* node, float scale)
{
    Location_FUN_1411f3ce0* target = &node->location;
    float dx = target->x - location->x;
    float dy = target->y - location->y;
    float dz = target->z - location->z;
    Policy_FUN_1411f3ce0* policy = &self->policy;
    float cost;
    if (edge->triangle == 0xffff)
        cost = policy->defaultCost;
    else
        cost = FUN_1411ec8d0(policy, target, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = node->cost;
    unsigned int id = location->navmesh->GetID();
    unsigned int key = location->triangle | (id << 16);
    float gx = location->x - self->goalX;
    float gy = location->y - self->goalY;
    float gz = location->z - self->goalZ;
    OpenNode_FUN_1411f3ce0* open = FUN_140869890(self, key, location, base + cost * scale, sqrtf(gx * gx + gy * gy + gz * gz));
    if (open)
    {
        open->parent = node;
        open->parentNavmesh = edge->navmesh;
        open->parentTriangle = edge->triangle;
        open->parentEdge = edge->edge;
    }
}
}   // namespace f4m_1411f3ce0

// @f4 0x1411f3e40
namespace f4m_1411f3e40 {
// CombatNavmeshSearchT<goal policy, CombatPathingSearchPolicyStandard>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float DAT_143724110;

struct NavMesh_FUN_1411f3e40
{
    virtual void Unk00();
    virtual int GetID();
};

struct Location_FUN_1411f3e40
{
    NavMesh_FUN_1411f3e40* navmesh;
    unsigned short triangle;
    char pad0a[6];
    float x, y, z;
};

struct Parent_FUN_1411f3e40
{
    void* navmesh;
    unsigned short triangle;
    char pad0a[6];
    unsigned int edge;
};

struct Node_FUN_1411f3e40
{
    float cost;
    Location_FUN_1411f3e40 location;
};

struct OpenNode_FUN_1411f3e40
{
    char pad00[0x30];
    void* parentNavmesh;
    unsigned short parentTriangle;
    char pad3a[6];
    unsigned int parentEdge;
    char pad44[0xc];
    Node_FUN_1411f3e40* parent;
};

struct Search_FUN_1411f3e40;


struct Policy_FUN_1411f3e40
{
    char pad00[0x18];
    float defaultCost;
};

float FUN_1411ec8d0(Policy_FUN_1411f3e40* policy, Location_FUN_1411f3e40* from, Location_FUN_1411f3e40* to, Parent_FUN_1411f3e40* edge, float distance);
OpenNode_FUN_1411f3e40* FUN_140869890(Search_FUN_1411f3e40* search, unsigned int key, Location_FUN_1411f3e40* location, float cost, float distance);

struct Search_FUN_1411f3e40
{
    char pad000[0x1e8];
    float goalX, goalY, goalZ;
    char pad1f4[0x4];
    Policy_FUN_1411f3e40 policy;
};

void FUN_1411f3e40(Search_FUN_1411f3e40* self, Location_FUN_1411f3e40* location, Parent_FUN_1411f3e40* edge, Node_FUN_1411f3e40* node, float scale)
{
    Location_FUN_1411f3e40* target = &node->location;
    float dx = target->x - location->x;
    float dy = target->y - location->y;
    float dz = target->z - location->z;
    Policy_FUN_1411f3e40* policy = &self->policy;
    float cost = FUN_1411ec8d0(policy, target, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = node->cost;
    unsigned int id = location->navmesh->GetID();
    unsigned int key = location->triangle | (id << 16);
    float gx = location->x - self->goalX;
    float gy = location->y - self->goalY;
    float gz = location->z - self->goalZ;
    OpenNode_FUN_1411f3e40* open = FUN_140869890(self, key, location, base + cost * scale, sqrtf(gx * gx + gy * gy + gz * gz));
    if (open)
    {
        open->parent = node;
        open->parentNavmesh = edge->navmesh;
        open->parentTriangle = edge->triangle;
        open->parentEdge = edge->edge;
    }
}
}   // namespace f4m_1411f3e40

// @f4 0x1411f3f90
namespace f4m_1411f3f90 {
struct _1411f3f90_Vec3 { float x, y, z; };
struct _1411f3f90_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _1411f3f90_Obj { _1411f3f90_Vt* vtbl; };
struct _1411f3f90_Src { _1411f3f90_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _1411f3f90_Vec3 pos; };
struct _1411f3f90_State {
    _1411f3f90_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _1411f3f90_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _1411f3f90_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_1411f3f90 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _1411f3f90_Sub* p170;
    uint8_t pad178[0x70];
    _1411f3f90_Vec3 target;
    void InitStartNode_1411f3f90(_1411f3f90_Src* src, float arg3);
};

extern "C" {
bool FUN_14086c350(void* obj, void* pos, float limit);
void* FUN_140869890(CombatNavmeshSearchT_1411f3f90* self, uint32_t packed, _1411f3f90_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_1411f3f90::InitStartNode_1411f3f90(_1411f3f90_Src* src, float arg3)
{
    _1411f3f90_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _1411f3f90_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _1411f3f90_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_1411f3f90
