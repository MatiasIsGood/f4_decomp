// src/f4staging/f4blk_142560000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <float.h>

// @f4 0x1425655f0
namespace f4m_1425655f0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};
class BSPathingLocation {
public:
  NiPoint3 Location;
};
class ScrapHeap;
extern void FUN_141b14580(ScrapHeap *, void *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b114b0(void *) throw();
struct Functor {
  const void *const *vtable;
  void *allocator;
};
extern const void *DAT_142c49db8[], *DAT_142c496c8[],
    *DAT_142d18d38[], *DAT_143036610[];
extern bool FUN_141b10d50(BSTArrayBase *, Functor &, unsigned,
                          unsigned) throw();
extern bool FUN_141b10f40(BSTArrayBase *, Functor &, unsigned, unsigned,
                          unsigned) throw();
extern unsigned FUN_141b10d80(BSTArrayBase *, Functor &, unsigned,
                              unsigned) throw();
class BSScrapArrayAllocator {
public:
  ScrapHeap *heap;
  void *data;
  unsigned capacity;
  unsigned Capacity() const { return capacity; }
  void* Data() { return data; }
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacityAndFlags;
  union {
    void *heap;
    unsigned char local[N];
  };
  BSTSmallArrayHeapAllocator() : capacityAndFlags(0x80000000u) {}
  unsigned Capacity() const { return capacityAndFlags & 0x7fffffff; }
  void *Data() { return capacityAndFlags & 0x80000000 ? local : heap; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  BSTArray() { FUN_141b10d00(this); }
  void SetCapacity(unsigned n, const void *const *vtable) {
    Functor f = {vtable, this};
    FUN_141b10f40(this, f, this->Capacity(), n, sizeof(T));
  }
  unsigned Grow(const void *const *vt) throw() {
    unsigned cap = this->Capacity();
    Functor f = {vt, this};
    unsigned idx = FUN_141b10d80(this, f, cap, sizeof(T));
    f.vtable = DAT_142c496c8;
    return idx;
  }
};
template <class T>
class ScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  ~ScrapArray() {
    if (this->data) {
      FUN_141b114b0(this);
      this->size = 0;
    }
    FUN_141b10fc0(this);
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void Reserve(unsigned n) {
    Functor f = {DAT_142c49db8, this};
    FUN_141b10d50(this, f, n, sizeof(T));
  }
  static void operator delete(void *p) {
    ScrapHeap **block = static_cast<ScrapHeap **>(p) - 1;
    FUN_141b14580(*block, block);
  }
};
struct VertHandle;
typedef ScrapArray<VertHandle> EdgeList;
struct Arena;
extern void FUN_141b13830(void *) throw();
extern void FUN_14001fe60(Arena *) throw();
struct Arena {
  void *heap, *head, **next, *tail, *free, *endValue, *firstValue;
  unsigned size;
  Arena() {
    FUN_141b13830(this);
    head = 0;
    next = &head;
    tail = 0;
    free = 0;
    endValue = 0;
    firstValue = 0;
    size = 0;
  }
  ~Arena() { FUN_14001fe60(this); }
};
struct EdgeVisitor;
extern void FUN_1424919a0(EdgeVisitor *) throw();
struct EdgeVisitor {
  const void *const *methods;
  ScrapArray<EdgeList *> *lists;
  Arena *meshes;
  NiPoint3 center;
  float radius;
  bool facingOnly;
  EdgeVisitor(ScrapArray<EdgeList *> &a, Arena &m, const NiPoint3 &p, float r)
      : methods(DAT_143036610), lists(&a), meshes(&m), center(p), radius(r),
        facingOnly(true) {
    if (a.data)
      a.size = 0;
  }
  ~EdgeVisitor() { FUN_1424919a0(this); }
};
class BSPathing;
extern BSPathing *DAT_1458ceb18;
extern void FUN_1424919c0(BSPathing *, BSPathingLocation &, float,
                          unsigned char, EdgeVisitor &) throw();
extern void FUN_1425648e0(const EdgeList &, float,
                          ScrapArray<NiPoint3> &) throw();
namespace VelocityObstacle {
static inline float Minimum(float a, float b) { return a < b ? a : b; }
static inline float Maximum(float a, float b) { return a > b ? a : b; }
class ObstaclePolygon {
public:
  NiPoint3 BoundsMin, BoundsMax;
  BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>> Vertices;
  unsigned eType;
  __forceinline ObstaclePolygon() : BoundsMin(FLT_MAX, FLT_MAX, FLT_MAX),
      BoundsMax(-FLT_MAX, -FLT_MAX, -FLT_MAX), eType(1) {}
  __forceinline void AddVertex(const NiPoint3 &p) {
    BoundsMin.x = Minimum(p.x, BoundsMin.x);
    BoundsMax.x = Maximum(p.x, BoundsMax.x);
    BoundsMin.y = Minimum(p.y, BoundsMin.y);
    BoundsMax.y = Maximum(p.y, BoundsMax.y);
    BoundsMin.z = Minimum(p.z, BoundsMin.z);
    BoundsMax.z = Maximum(p.z, BoundsMax.z);
    unsigned idx = Vertices.Grow(DAT_142d18d38);
    if (idx != ~0u)
      new (static_cast<NiPoint3 *>(Vertices.Data()) + idx) NiPoint3(p);
  }
};
} // namespace VelocityObstacle
namespace VelocityObstacle {
namespace Utilities {
template <class A>
bool DoBuildVOsFromNavmeshEdges(BSPathingLocation &, float, float,
                                BSTArray<ObstaclePolygon, A> &);
template <>
// src: PC_PDB_2019 0x1425655f0
bool DoBuildVOsFromNavmeshEdges<BSScrapArrayAllocator>(
    BSPathingLocation &arCenter, float afDist, float afOffset,
    BSTArray<ObstaclePolygon, BSScrapArrayAllocator>
        &arRetObstaclesA) {
  ScrapArray<EdgeList *> edgesA;
  edgesA.Reserve(32);
  Arena keepMeshesAroundA;
  EdgeVisitor buildEdgeListFunctor(edgesA, keepMeshesAroundA, arCenter.Location,
                                   afDist);
  FUN_1424919c0(DAT_1458ceb18, arCenter, afDist, 3, buildEdgeListFunctor);
  arRetObstaclesA.SetCapacity(arRetObstaclesA.size + edgesA.size,
                              DAT_142c49db8);
  for (unsigned i = 0; i < edgesA.size; ++i) {
    ScrapArray<NiPoint3> verts;
    FUN_1425648e0(*edgesA[i], afOffset, verts);
    if (verts.size) {
      unsigned index = arRetObstaclesA.Grow(DAT_142c49db8);
      if (index != ~0u)
        new (static_cast<ObstaclePolygon*>(arRetObstaclesA.Data()) + index) ObstaclePolygon;
      for (unsigned j = 0; j < verts.size; ++j) {
        const NiPoint3 &p = verts[j];
        static_cast<ObstaclePolygon*>(arRetObstaclesA.Data())[index].AddVertex(p);
      }
    }
  }
  bool found = edgesA.size != 0;
  for (unsigned i = 0; i < edgesA.size; ++i)
    delete edgesA[i];
  return found;
}
} // namespace Utilities
} // namespace VelocityObstacle
}   // namespace f4m_1425655f0
