// src/f4staging/f4blk_141940000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194ab40
namespace f4m_14194ab40 {
extern void *FUN_1419661e0(void *);
extern void *FUN_1419657d0(void *, void *);
namespace hkgpMeshBase {
struct VertexPool;
struct MeshVertex;
struct BaseVertex {
  hkVector4f m_source, m_position, m_normal, m_data;
  int m_refs, m_tag;
  BaseVertex &operator=(const BaseVertex &v) {
    v.m_source.store<4, HK_IO_BYTE_ALIGNED>(&m_source(0));
    v.m_position.store<4, HK_IO_BYTE_ALIGNED>(&m_position(0));
    v.m_normal.store<4, HK_IO_BYTE_ALIGNED>(&m_normal(0));
    v.m_data.store<4, HK_IO_BYTE_ALIGNED>(&m_data(0));
    m_refs = v.m_refs;
    m_tag = v.m_tag;
    return *this;
  }
};
struct ListNode {
  MeshVertex *next, *previous;
};
struct MeshVertex : ListNode {
  BaseVertex payload;
  VertexPool *owner;
};
struct VertexPool {
  char storage[0xe00];
  MeshVertex *freeList;
  void *next, *previous;
  int count;
};
struct VertexList {
  VertexPool *pool;
  MeshVertex *head;
  int size;
  __forceinline MeshVertex *allocate(const MeshVertex &v) {
    VertexPool *p = pool;
    if (!p || !p->freeList)
      p = static_cast<VertexPool *>(FUN_1419661e0(this));
    if (p) {
      MeshVertex *n = p->freeList;
      p->freeList = n->next;
      n->owner = p;
      ++p->count;
      n->payload = v.payload;
      n->previous = 0;
      n->next = head;
      if (head)
        head->previous = n;
      ++size;
      head = n;
      return n;
    }
    return 0;
  }
};
struct Triangle {
  Triangle *next, *previous;
  MeshVertex *vertices[3];
  hkUlong links[3];
};
struct Edge {
  Triangle *triangle;
  unsigned index;

  Edge(Triangle *t = 0, int i = 0) : triangle(t), index(i) {}
  explicit Edge(hkUlong tag) {
    index = unsigned(tag) & 3;
    triangle = reinterpret_cast<Triangle *>(tag & ~hkUlong(3));
  }
  bool isBound() const {
    return (triangle->links[int(index)] & ~hkUlong(3)) != 0;
  }
  hkUlong tag() const { return hkUlong(triangle) + unsigned(index); }
  void bind(const Edge &other) const {
    triangle->links[int(index)] = other.tag();
    if (other.triangle)
      other.triangle->links[int(other.index)] = tag();
  }
};
struct TriangleList {
  void *pool;
  Triangle *head;
  int size;
};
} // namespace hkgpMeshBase
using namespace hkgpMeshBase;
extern unsigned DAT_145b07e70;
extern Edge DAT_145b07e60;
class hkgpMesh : public hkReferencedObject {
  VertexList m_vertices;
  TriangleList m_triangles;
  void *m_iconvexoverlap;
  char meshData[0x50];

public:
  static void *operator new(size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  hkgpMesh();
  hkgpMesh *clone() const;
};
// src: PC_PDB_2019 0x14194ab40
hkgpMesh *hkgpMesh::clone() const {
  hkgpMesh *copy = new hkgpMesh;
  hkPointerMap<MeshVertex *, MeshVertex *> vertices;
  copy->m_iconvexoverlap = m_iconvexoverlap;
  for (MeshVertex *v = m_vertices.head; v; v = v->next) {
    vertices.insert(v, copy->m_vertices.allocate(*v));
  }
  hkPointerMap<hkUlong, hkUlong> edges;
  for (Triangle *t = m_triangles.head; t; t = t->next) {
    Triangle *n = static_cast<Triangle *>(FUN_1419657d0(&copy->m_triangles, t));
    for (int i = 0; i < 3; ++i)
      n->vertices[i] = vertices.getWithDefault(t->vertices[i], 0);
    for (int i = 0; i < 3; ++i) {
      Edge src(t, i), dst(n, i);
      if (!(t->links[int(src.index)] & ~hkUlong(3))) {
        if (!(DAT_145b07e70 & 1)) {
          DAT_145b07e70 |= 1;
          DAT_145b07e60.triangle = 0;
          DAT_145b07e60.index = 0;
        }
        dst.bind(DAT_145b07e60);
      } else {
        Edge other(t->links[int(src.index)]);
        Edge match(edges.getWithDefault(other.tag(), 0));
        if (match.triangle) {
          dst.bind(match);
          edges.remove(src.tag());
        } else
          edges.insert(src.tag(), dst.tag());
      }
    }
  }
  return copy;
}
}   // namespace f4m_14194ab40
