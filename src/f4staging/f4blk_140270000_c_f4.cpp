// src/f4staging/f4blk_140270000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14027c830
namespace f4m_14027c830 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *) throw();
extern bool FUN_141b10ff0(BSTArrayHeapAllocator *, unsigned, unsigned) throw();
extern bool FUN_141b11070(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned) throw();
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
struct HeapAllocation {
  const void *const *methods;
  BSTArrayHeapAllocator *allocator;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
  T &operator[](unsigned i) const { return static_cast<T *>(this->data)[i]; }
  void Clear() {
    if (this->data)
      this->size = 0;
  }
  __forceinline void SetSize(unsigned n) {
    if (!n)
      Clear();
    else if (n != this->size && n > this->capacity) {
      bool ok;
      if (!this->capacity)
        ok = FUN_141b10ff0(this, n, sizeof(T));
      else
        ok = FUN_141b11070(this, n, this->size, 0, 0, sizeof(T));
      if (!ok)
        return;
    }
    this->size = n;
  }
  __forceinline unsigned AppendSlot() {
    unsigned capacity = this->capacity;
    HeapAllocation functor = {DAT_142c4a948, this};
    unsigned i = this->AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.methods = DAT_142c496c8;
    return i;
  }
  void Add(const T &v) {
    unsigned i = AppendSlot();
    if (i != ~0u)
      new (&(*this)[i]) T(v);
  }
  void Push(T v) {
    unsigned i = AppendSlot();
    new (&(*this)[i]) T(v);
  }
};
namespace NVFlex {
struct ArrayQuickSortFunctorNiPoint3 {
  bool operator()(const NiPoint3 &value, const NiPoint3 &pivot) const {
    float a, b;
    if (value.x == pivot.x) {
      a = value.y;
      b = pivot.y;
    } else {
      a = value.x;
      b = pivot.x;
    }
    return a > b;
  }
};
} // namespace NVFlex
template <class T, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<T, Allocator> &, const Order &,
                                 unsigned, unsigned) throw();
template <class T, class Order, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator> &, const Order &, unsigned,
                             unsigned) throw();
namespace NVFlex {
static inline void SortPoints(BSTArray<NiPoint3> &pts,
                              const ArrayQuickSortFunctorNiPoint3 &order) {
  if (pts.size > 1) {
    unsigned last = pts.size - 1;
    if (last > 0) {
      unsigned pivot = ArrayPartitionRecursive(pts, order, 0, last);
      if (pivot)
        ArrayQuickSortRecursive(pts, order, 0, pivot - 1);
      if (pivot < pts.size - 1)
        ArrayQuickSortRecursive(pts, order, pivot + 1, last);
    }
  }
}
static __forceinline void GrowHull(BSTArray<int> &growList,
                                   const BSTArray<NiPoint3> &pts, int index) {
  growList.Add(index);
  while (growList.size > 2) {
    unsigned n = growList.size;
    int last = growList[n - 1];
    const NiPoint3 &c = pts[last];
    const NiPoint3 &b = pts[growList[n - 2]];
    const NiPoint3 &a = pts[growList[n - 3]];
    // Keep clockwise turns in the sorted chain.
    if ((c.x - a.x) * (b.y - a.y) - (c.y - a.y) * (b.x - a.x) > 0)
      break;
    growList[n - 2] = last;
    --growList.size;
  }
}
// src: PC_PDB_2019 0x14027c830
void getHullEdges2d(BSTArray<NiPoint3> &pts, BSTArray<int> &edges) {
  SortPoints(pts, ArrayQuickSortFunctorNiPoint3());
  BSTArray<int> growList;
  growList.Push(0);
  growList.Push(1);
  int count = static_cast<int>(pts.size);
  for (int i = 2; i < count; ++i)
    GrowHull(growList, pts, i);
  edges.SetSize(growList.size);
  for (unsigned i = 0; i < growList.size; ++i)
    edges[i] = static_cast<int>(pts[growList[i]].z);
  // Walk back along the other side, omitting the shared endpoints.
  growList.Clear();
  growList.Push(count - 1);
  growList.Push(count - 2);
  for (int i = count - 3; i >= 0; --i)
    GrowHull(growList, pts, i);
  for (unsigned i = 1; i < growList.size - 1; ++i)
    edges.Push(static_cast<int>(pts[growList[i]].z));
}
} // namespace NVFlex
}   // namespace f4m_14027c830
