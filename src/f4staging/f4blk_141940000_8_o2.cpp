// src/f4staging/f4blk_141940000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141948250
namespace f4m_141948250 {
struct hkMemoryAllocator_141948250 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t DAT_14382a4d0[];
void __fastcall FUN_1414d7200(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle_141948250 {
    Triangle_141948250* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle_141948250* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle_141948250*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge_141948250 {
    Triangle_141948250* m_triangle;
    int32_t m_index;

    __forceinline Edge_141948250() {}
    __forceinline Edge_141948250(Triangle_141948250* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge_141948250 link() const {
        Triangle_141948250* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge_141948250(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle_141948250* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge_141948250 next() const {
        return Edge_141948250(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge_141948250 prev() const {
        return Edge_141948250(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray_141948250 {
    Edge_141948250* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray_141948250()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray_141948250() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141948250*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge_141948250)));
        }
    }

    __forceinline void pushBack(const Edge_141948250& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            FUN_1414d7200(DAT_14382a4d0, this, static_cast<int32_t>(sizeof(Edge_141948250)));
        }
        new (&m_data[m_size]) Edge_141948250(e);
        ++m_size;
    }
};

struct Mesh_141948250 {
    uint8_t pad00[0x30];
    Triangle_141948250* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open or material boundaries.
// src: PC_PDB_2019 0x141948250
int32_t Mesh_141948250::floodFill() {
    int32_t numParts = 0;
    for (Triangle_141948250* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray_141948250 stack;
    for (Triangle_141948250* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge_141948250(t, 0));
            stack.pushBack(Edge_141948250(t, 1));
            stack.pushBack(Edge_141948250(t, 2));
            t->SetPart(numParts++);
            do {
                Edge_141948250 e = stack.m_data[stack.m_size - 1];
                Edge_141948250 l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1 && !e.isMaterialBoundary()) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace f4m_141948250

// @f4 0x141948540
namespace f4m_141948540 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkgpMeshPart
{
    hkgpMeshPart* next;
    uint8_t unknown008[0x48];
    int32_t partCount;
};

struct hkgpMesh
{
    uint8_t unknown000[0x30];
    hkgpMeshPart* part;
};

int FUN_141948540(const hkgpMesh* object)
{
    hkgpMeshPart* part = object->part;
    int32_t count = -1;
    while (part)
    {
        if (part->partCount > count)
            count = part->partCount;
        part = part->next;
    }
    return count + 1;
}
}   // namespace f4m_141948540

// @f4 0x141948f40
namespace f4m_141948f40 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkgpMesh
{
public:
    struct Triangle
    {
        Triangle* m_next;
        uint8_t pad8[0x38];
        __m128 m_plane;
    };

    void updatePlaneEquations();
    uint8_t pad0[0x30];
    Triangle* m_triangles;
};

void FUN_141947e60(hkgpMesh*, hkgpMesh::Triangle*);

// src: PC_PDB_2019 0x141948f40
void hkgpMesh::updatePlaneEquations()
{
    for (Triangle* t = m_triangles; t != 0; t = t->m_next)
    {
        t->m_plane = _mm_setzero_ps();
        FUN_141947e60(this, t);
    }
}
}   // namespace f4m_141948f40

// @f4 0x141948f90
namespace f4m_141948f90 {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};
struct hkgpMeshBase::Triangle {
  Triangle *m_prev, *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}
  Edge(Triangle *t, int index) : m_triangle(t), m_index(index) {}
  Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
  static void decode(hkUlong link, Edge &result) {
    result.m_index = unsigned(link) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
  }
  static Edge decode(hkUlong link) {
    Edge result;
    decode(link, result);
    return result;
  }
  hkUlong &linkSlot() const { return m_triangle->m_links[int(m_index)]; }
  Edge twin() const { return decode(linkSlot()); }
  void setLink(hkUlong &slot, const Edge &other) const {
    slot = other.encoded();
    if (other.m_triangle)
      other.linkSlot() = encoded();
  }
  Vertex *&start() const { return m_triangle->m_vertices[int(m_index)]; }
  Vertex *const &end() const {
    return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
  }
  hkUlong encoded() const {
    return reinterpret_cast<hkUlong>(m_triangle) + unsigned(m_index);
  }
  void bind(const Edge &other) const { setLink(linkSlot(), other); }
  __forceinline void twin(Edge &out) const { decode(linkSlot(), out); }
  Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
  static const Edge &null();
  __forceinline void unbind() const {
    if (m_triangle->m_links[int(m_index)] & ~hkUlong(3)) {
      Edge other = twin();
      other.m_triangle->m_links[int(other.m_index)] = 0;
    }
    m_triangle->m_links[int(m_index)] = 0;
  }
};

extern unsigned DAT_145b07e70;
extern hkgpMeshBase::Edge DAT_145b07e60;
__forceinline const hkgpMeshBase::Edge &hkgpMeshBase::Edge::null() {
  if (!(DAT_145b07e70 & 1)) {
    DAT_145b07e70 |= 1;
    DAT_145b07e60.m_triangle = 0;
    DAT_145b07e60.m_index = 0;
  }
  return DAT_145b07e60;
}
struct TriangleList;
extern void FUN_141974c90(TriangleList *, hkgpMeshBase::Triangle *);
struct TriangleList {
  void *m_allocator;
  hkgpMeshBase::Triangle *m_first;
  int m_size;
};
class hkgpMesh : public hkReferencedObject {
  struct VertexList {
    void *m_allocator;
    hkgpMeshBase::Vertex *m_first;
    int m_size;
  };
  VertexList m_vertices;
  TriangleList m_triangles;

public:
  bool updatePlane(hkgpMeshBase::Triangle *);
  void collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes);
};

// src: PC_PDB_2019 0x141948f90
void hkgpMesh::collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes) {
  typedef hkgpMeshBase::Edge Edge;
  hkgpMeshBase::Vertex *vertex = edge.end();
  Edge start(edge.m_triangle, edge.m_index);
  Edge current = start;
  do {
    current.start() = vertex;
    if (updatePlanes)
      updatePlane(current.m_triangle);
    current = current.prev().twin();
  } while (current.m_triangle && current.encoded() != start.encoded());
  if (!current.m_triangle) {
    current = start.twin().next();
    while (current.m_triangle) {
      current.start() = vertex;
      if (updatePlanes)
        updatePlane(current.m_triangle);
      current = current.twin().next();
    }
  }
  Edge opposite = edge.twin();
  if (opposite.m_triangle) {
    Edge after = opposite.next();
    hkUlong &nextSlot = after.linkSlot();
    Edge first = Edge::decode(nextSlot);
    Edge before = opposite.prev();
    hkUlong &prevSlot = before.linkSlot();
    Edge second = Edge::decode(prevSlot);
    if (second.m_triangle) {
      Edge saved = first;
      first = second;
      second = saved;
    }
    if (first.m_triangle) {
      first.bind(second);
      after.setLink(nextSlot, Edge::null());
      before.setLink(prevSlot, Edge::null());
    }
    opposite.unbind();
    FUN_141974c90(&m_triangles, opposite.m_triangle);
  }
  {
    Edge base(edge.m_triangle, edge.m_index);
    Edge second, first;
    base.next().twin(first);
    base.prev().twin(second);
    if (second.m_triangle) {
      Edge saved = first;
      first = second;
      second = saved;
    }
    if (first.m_triangle) {
      first.bind(second);
      edge.next().bind(Edge::null());
      edge.prev().bind(Edge::null());
    }
  }
  FUN_141974c90(&m_triangles, edge.m_triangle);
}
}   // namespace f4m_141948f90
