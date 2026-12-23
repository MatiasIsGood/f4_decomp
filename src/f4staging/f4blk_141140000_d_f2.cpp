// src/f4staging/f4blk_141140000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14114d070
namespace f4m_14114d070 {
inline const float& FUN_14114d070_Max(const float& a, const float& b)
{
    return a < b ? b : a;
}

struct FUN_14114d070_Value
{
    uint64_t unk00;
    float    value; // 0x08
};

// Reasoned: raises a value to at least another one (the owner is not used).
struct FUN_14114d070_Owner
{
    void FUN_14114d070(FUN_14114d070_Value* target, const FUN_14114d070_Value* other) const;
};

void FUN_14114d070_Owner::FUN_14114d070(FUN_14114d070_Value* target, const FUN_14114d070_Value* other) const
{
    target->value = FUN_14114d070_Max(target->value, other->value);
}
}   // namespace f4m_14114d070

// @f4 0x14114df00
namespace f4m_14114df00 {
// src: RTTI - CombatNavmeshSearchTunnel, Flee goal policy.
struct NavPoint {
  float x, y, z;

  void operator+=(const NavPoint &other) {
    x += other.x;
    y += other.y;
    z += other.z;
  }
  NavPoint operator*(float scale) const {
    NavPoint scaled = {x * scale, y * scale, z * scale};
    return scaled;
  }
  bool operator!=(const NavPoint &other) const {
    return x != other.x || y != other.y || z != other.z;
  }
};

struct TunnelTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned int triangleFlags;
  signed char traversalFlags;
};
template <class T> struct TunnelArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(data)[i];
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

struct TunnelMesh {
  void *meshHeader[2];
  TunnelArray<NavPoint> vertices;
  TunnelArray<TunnelTriangle> triangles;
};

struct TunnelTriangleRef {
  TunnelTriangleRef() {}
  TunnelTriangleRef(const TunnelTriangleRef &r)
      : mesh(r.mesh), triangle(r.triangle) {}

  TunnelMesh *mesh;
  unsigned short triangle;
};
struct TunnelLocation {
  TunnelTriangleRef ref;
  NavPoint position;
};
struct TunnelNode {
  TunnelLocation location;
  float cost;
  unsigned short edge;
  unsigned char flags, state;
};
struct TunnelEdge {
  TunnelTriangleRef ref;
  unsigned int edge;
};
struct FleeTunnelSearch {
  char searchState[0x178];
  TunnelArray<TunnelNode> path;
  TunnelArray<TunnelEdge> edges;
  TunnelArray<TunnelNode> updates;
  char policyState[0x204 - 0x1c0];
  bool centerPath;
};

extern int FUN_14114dc20(FleeTunnelSearch *);
extern bool FUN_1408769a0(TunnelArray<TunnelNode> *, unsigned int, TunnelNode);
extern bool FUN_140876910(TunnelArray<TunnelEdge> *, unsigned int, TunnelEdge);
extern unsigned FUN_140868d40(TunnelArray<TunnelNode> *, const TunnelNode &);

inline unsigned findBoundary(const TunnelArray<TunnelEdge> &edges) {
  unsigned int index = ~0u;
  for (unsigned int i = 0; i < edges.size && index == ~0u; ++i) {
    if (edges[i].ref.triangle == 0xffff)
      index = i;
  }
  return index;
}
int FUN_14114df00(FleeTunnelSearch *search) {
  int result = FUN_14114dc20(search);
  if (search->centerPath) {
    TunnelArray<TunnelNode> &path = search->path;
    TunnelArray<TunnelEdge> &edges = search->edges;
    TunnelArray<TunnelNode> &updates = search->updates;
    unsigned index = findBoundary(edges);
    if (index < ~0u) {
      const TunnelNode &node = path[index];
      const TunnelMesh *mesh = node.location.ref.mesh;
      const TunnelTriangle &tri = mesh->triangles[node.location.ref.triangle];
      const NavPoint *verts =
          static_cast<const NavPoint *>(mesh->vertices.data);
      NavPoint center = verts[tri.vertices[0]];
      center += verts[tri.vertices[1]];
      center += verts[tri.vertices[2]];
      center = center * 0.333333f;
      if (index == 0 && center != path[0].location.position) {
        const TunnelNode &first = path[0];
        FUN_1408769a0(&path, 0, first);
        TunnelEdge boundary;
        boundary.ref.mesh = path[0].location.ref.mesh;
        boundary.ref.triangle = 0xffff;
        boundary.edge = 0xffff;
        FUN_140876910(&edges, 0, boundary);
        FUN_140868d40(&updates, path[0]);
        index = 1;
      }
      TunnelNode &end = path[index];
      end.location.position = center;
      FUN_140868d40(&updates, end);
    }
  }
  return result;
}
}   // namespace f4m_14114df00
