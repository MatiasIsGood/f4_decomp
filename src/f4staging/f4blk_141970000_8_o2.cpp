// src/f4staging/f4blk_141970000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141978040
namespace f4m_141978040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
    int m48; // +0x48
    unsigned int m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    int m60; // +0x60
    uint8_t pad64[0x4];
    void* m68; // +0x68
    int m70; // +0x70
    unsigned int m74; // +0x74
    uint8_t pad78[0x8];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
};

extern unsigned char DAT_142de14c0[];
void FUN_1419780d0(void*);

void* FUN_141978040(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m0)[0] = DAT_142de14c0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    (&apArg1->m4c)[0] = 0xffffffff;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    (&apArg1->m74)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0x80000000;
    FUN_1419780d0(apArg1);
    return apArg1;
}
}   // namespace f4m_141978040

// @f4 0x1419780d0
namespace f4m_1419780d0 {
extern void FUN_141810e30(void *);
extern void FUN_141810da0(void *);
extern void FUN_1416dc6e0(void *);
extern void FUN_1416dcd00(void *, hkMemoryAllocator &, int);
struct EdgeRecord {
  hkUlong key, value;
};
struct EdgeMap {
  hkArray<hkArray<EdgeRecord>> m_buckets;
  int m_numItems;
  __forceinline void clear() {
    m_buckets.clear();
    m_numItems = 0;
  }
  __forceinline void setBucketsCount(int count) {
    clear();
    m_buckets.setSize(count);
    for (int i = 0; i < count; ++i)
      m_buckets[i].clear();
  }
};
class hkgpIndexedMesh {
public:
  virtual void reset();
  char m_header[8];
  char m_vertices[24], m_triangles[24];
  char m_vMap[16];
  EdgeMap m_eMap;
  hkArray<hkUlong> m_invalidTriangles;
  int m_nakedEdges;
  struct SetInfos {
    hkArray<int> m_indices;
  };
  hkArray<SetInfos> m_sets;
};
// src: PC_PDB_2019 0x1419780d0
void hkgpIndexedMesh::reset() {
  FUN_141810e30(m_vertices);
  FUN_141810da0(m_triangles);
  FUN_1416dc6e0(m_vMap);
  m_eMap.clear();
  FUN_1416dcd00(m_vMap, hkContainerHeapAllocator::s_alloc, 1031);
  m_eMap.setBucketsCount(1031);
  m_nakedEdges = 0;
  m_invalidTriangles.clear();
  m_sets.clear();
}
}   // namespace f4m_1419780d0

// @f4 0x1419783a0
namespace f4m_1419783a0 {
struct Inner_1419783a0
{
    uint64_t unk00;
    uint64_t unk08;
    void* pointer;
};

struct Node_1419783a0
{
    Node_1419783a0* __restrict next;
    uint64_t unk08;
    Inner_1419783a0* first;
    Inner_1419783a0* second;
    Inner_1419783a0* third;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* arg3;
    uint32_t unk44;
    uint32_t arg4;
    uint64_t unk48;
};

struct Info_1419783a0
{
    void* first;
    void* second;
    void* third;
};

struct Source_1419783a0
{
    uint64_t unk00;
    int64_t unk08;
    uint32_t unk10;
    uint64_t unk20;
    uint64_t unk18;
    uint64_t unk28;
    Node_1419783a0* head;
};

extern void FUN_1419784e0(void* owner, Info_1419783a0* info, void* arg3, uint64_t arg4, uint32_t arg5) throw();
void FUN_1419783a0(void* __restrict owner, Source_1419783a0* __restrict source)
{
    uint8_t marker;
    Node_1419783a0* __restrict node = (&source->head)[0];
    void* active;
    active = node ? &marker : 0;
    while (active)
    {
        uint32_t arg4;
        arg4 = node->arg4;
        void* arg3;
        arg3 = (&node->arg3)[0];
        Info_1419783a0 info;
        info.first = (((node->first)))->pointer;
        (&info.second)[0] = node->second->pointer;
        info.third = node->third->pointer;
        FUN_1419784e0(owner, &info, arg3, arg4, 0);
        node = node->next;
        active = node ? &marker : 0;
    }
}
}   // namespace f4m_1419783a0

// @f4 0x141978440
namespace f4m_141978440 {
void FUN_1419784a0(void* mesh, const void* triangle, long long index);  // hkgpIndexedMesh::appendTriangle

struct Triangle_141978440 {
    int a;
    int b;
    int c;
    int material;
};

struct Geometry_141978440 {
    char unk00[0x20];
    Triangle_141978440* m_triangles;  // 20 (an hkArray)
    int m_trianglesSize;              // 28
};

// src: PC_PDB_2019 0x141978440 (hkgpIndexedMesh::appendFromGeometry)
// Appends every triangle of the geometry.
void FUN_141978440(void* mesh, const Geometry_141978440* geometry)
{
    for (int i = 0; i < geometry->m_trianglesSize; ++i) {
        FUN_1419784a0(mesh, &geometry->m_triangles[i], i);
    }
}
}   // namespace f4m_141978440

// @f4 0x1419784a0
namespace f4m_1419784a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkGeometry
{
    struct Triangle
    {
        int32_t vertices[3];
        int32_t unknown00c;
    };
}

struct hkgpIndexedMesh
{
    struct hkgpIndexedMeshDefinitions::Triangle* appendTriangle(uint64_t const* const indices, uint64_t material, int indexA, int indexB);
};

struct hkgpIndexedMeshDefinitions::Triangle* FUN_1419784a0(hkgpIndexedMesh* object, const hkGeometry::Triangle& triangle, uint64_t material)
{
    const uint64_t indices[3] = { triangle.vertices[0], triangle.vertices[1], triangle.vertices[2] };
    return object->appendTriangle(indices, material, triangle.unknown00c, 0);
}
}   // namespace f4m_1419784a0

// @f4 0x1419784e0
namespace f4m_1419784e0 {
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
  Vertex *m_next, *m_prev;
  hkUlong m_index;
  int m_lidx, m_numRefs;
};

struct Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  hkUlong m_index;
  int m_set, m_material, m_flags, m_lidx;

  void setVertices(Vertex *a, Vertex *b, Vertex *c) {
    m_vertices[0] = a;
    m_vertices[1] = b;
    m_vertices[2] = c;
  }
};

struct Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}
  Edge(Triangle *triangle, unsigned index = 0) : m_triangle(triangle), m_index(index) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  // Each pair of bits in 9 selects the next corner in cyclic order.
  Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index << 1)) & 3]; }
  hkUlong packed() const { return reinterpret_cast<hkUlong>(m_triangle) + m_index; }

  void bind(const Edge &other) const {
    m_triangle->m_links[int(m_index)] = other.packed();
    if (other.m_triangle)
      other.m_triangle->m_links[int(other.m_index)] = packed();
  }

  static __forceinline hkUlong hashPair(hkUlong a, hkUlong b) {
    return (a * 0x3442a5) ^ (b * 0x1958e9);
  }
  __forceinline unsigned hashWithEnd(hkUlong b) const {
    const hkUlong a = start()->m_index;
    return unsigned(a < b ? hashPair(a, b) : hashPair(b, a));
  }
  unsigned hash() const { return hashWithEnd(end()->m_index); }
};
} // namespace hkgpIndexedMeshDefinitions

using namespace hkgpIndexedMeshDefinitions;

template <typename T> struct MeshList {
  void *m_allocator;
  T *m_first;
  int m_size;
};

// Each allocator receives its mesh list and returns a pointer to the new item.
extern Vertex *FUN_14197c180(MeshList<Vertex> *);
extern Triangle *FUN_14197c100(MeshList<Triangle> *);
extern unsigned DAT_145b07ea0;
extern Edge DAT_145b07e90;
namespace hkGeometryProcessing {
template <class T, class A = hkContainerHeapAllocator> struct HashTable {
  hkArray<hkArray<T, A>, A> m_buckets;
  int m_numItems;

  __forceinline T *find(unsigned key, const T &item) {
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    int i = bucket.indexOf(item);
    return i == -1 ? 0 : &bucket[i];
  }

  __forceinline void remove(unsigned key, const T &item) {
    --m_numItems;
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    // The presence check and the removal each search the bucket.
    if (bucket.indexOf(item) >= 0)
      bucket.removeAt(bucket.indexOf(item));
  }

  __forceinline T *insert(unsigned key, const T &item) {
    ++m_numItems;
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    T &entry = bucket.expandOne();
    entry = item;
    return &entry;
  }
};
} // namespace hkGeometryProcessing

class hkgpIndexedMesh : public hkReferencedObject {
public:
  MeshList<Vertex> m_vertices;
  MeshList<Triangle> m_triangles;
  hkMapBase<hkUlong, hkUlong, hkMapOperations<hkUlong>> m_vMap;

  struct EdgeMatch : Edge {
    EdgeMatch() {}
    EdgeMatch(const Edge &edge) : Edge(edge.m_triangle, edge.m_index) {}
    bool operator==(const EdgeMatch &query) const {
      return !query.m_triangle || (start() == query.end() && end() == query.start());
    }
  };
  hkGeometryProcessing::HashTable<EdgeMatch> m_eMap;
  hkArray<hkUlong> m_invalidTriangles;
  int m_nakedEdges;

  __forceinline void attach(Edge edge) {
    EdgeMatch key(edge);
    EdgeMatch *opposite = m_eMap.find(key.hash(), key);
    if (opposite) {
      opposite->m_triangle->m_links[int(opposite->m_index)] = edge.packed();
      edge.m_triangle->m_links[int(edge.m_index)] = opposite->packed();
      m_eMap.remove(key.hash(), key);
      m_nakedEdges -= 2;
    } else {
      if (!(DAT_145b07ea0 & 1)) {
        DAT_145b07ea0 |= 1;
        DAT_145b07e90.m_triangle = 0;
        DAT_145b07e90.m_index = 0;
      }
      edge.bind(DAT_145b07e90);
      const hkUlong endIndex = edge.end()->m_index;
      m_eMap.insert(key.hashWithEnd(endIndex), key);
    }
  }

  Triangle *appendTriangle(const hkUlong indices[3], hkUlong index, int material, int flags);
};

// src: PC_PDB_2019 0x1419784e0
Triangle *hkgpIndexedMesh::appendTriangle(const hkUlong indices[3], hkUlong index, int material,
                                          int flags) {
  Vertex *vertices[3] = {0, 0, 0};
  if (indices[0] == indices[1] || indices[1] == indices[2] || indices[2] == indices[0]) {
    m_invalidTriangles.pushBack(index);
    return 0;
  }

  for (int i = 0; i < 3; ++i) {
    vertices[i] = reinterpret_cast<Vertex *>(m_vMap.getWithDefault(indices[i], 0));
    if (!vertices[i]) {
      vertices[i] = FUN_14197c180(&m_vertices);
      vertices[i]->m_lidx = m_vertices.m_size - 1;
      vertices[i]->m_index = indices[i];
      vertices[i]->m_numRefs = 0;
      m_vMap.insert(hkContainerHeapAllocator::s_alloc, indices[i],
                    reinterpret_cast<hkUlong>(vertices[i]));
    }
    ++vertices[i]->m_numRefs;
  }

  Triangle *triangle = FUN_14197c100(&m_triangles);
  triangle->setVertices(vertices[0], vertices[1], vertices[2]);
  triangle->m_material = material;
  triangle->m_flags = flags;
  triangle->m_index = index;
  triangle->m_lidx = m_triangles.m_size - 1;
  triangle->m_set = -1;

  m_nakedEdges += 3;
  for (int i = 0; i < 3; ++i)
    attach(Edge(triangle, i));
  return triangle;
}
}   // namespace f4m_1419784e0

// @f4 0x141978f30
namespace f4m_141978f30 {
// Havok geometry processing: tests whether the edge shared by two triangles can be flipped.

// src: Havok (class name)
class hkBool {
public:
    hkBool(bool b) { m_bool = (char)b; }

    char m_bool;
};

// src: Havok (namespace name)
namespace hkgpIndexedMeshDefinitions
{
    struct Vertex;

    // src: Havok (class name)
    struct Triangle {
        uint64_t unk00;
        uint64_t unk08;
        Vertex* m_vertices[3];  // src: reasoned name
        uintptr_t m_links[3];   // src: reasoned name (neighbour triangle | neighbour edge index)
    };

    // src: Havok (class name)
    struct Edge {
        static int next(int i) { return (9 >> (i << 1)) & 3; }
        static int prev(int i) { return (18 >> (i << 1)) & 3; }

        bool isValid() const { return m_triangle != 0; }
        Vertex* apex() const { return m_triangle->m_vertices[prev(m_index)]; }
        Edge link() const
        {
            uintptr_t value = m_triangle->m_links[m_index];
            Edge e;
            e.m_index = (int)(value & 3);
            e.m_triangle = (Triangle*)(value & ~(uintptr_t)3);
            return e;
        }
        Edge next() const
        {
            Edge e;
            e.m_triangle = m_triangle;
            e.m_index = next(m_index);
            return e;
        }
        Edge prev() const
        {
            Edge e;
            e.m_triangle = m_triangle;
            e.m_index = prev(m_index);
            return e;
        }

        Triangle* m_triangle;  // src: reasoned name
        int m_index;           // src: reasoned name
    };
}

// src: Havok (class name)
class hkgpIndexedMesh {
public:
    typedef hkgpIndexedMeshDefinitions::Edge Edge;
    typedef hkgpIndexedMeshDefinitions::Triangle Triangle;

    hkBool canFlipEdge(Edge edge) const;
};

// src: PC_PDB_2019 0x141978f30
hkBool hkgpIndexedMesh::canFlipEdge(Edge edge) const
{
    Edge other = edge.link();
    if (!other.isValid())
    {
        return false;
    }
    if (edge.apex() == other.apex())
    {
        return false;
    }
    Triangle* t0 = edge.next().link().m_triangle;
    Triangle* t1 = edge.prev().link().m_triangle;
    Triangle* t2 = other.next().link().m_triangle;
    Triangle* t3 = other.prev().link().m_triangle;
    if ((t0 && t1 && t0 == t1) || (t2 && t3 && t2 == t3) || (t0 && t3 && t0 == t3) || (t1 && t2 && t1 == t2))
    {
        return false;
    }
    return true;
}
}   // namespace f4m_141978f30
