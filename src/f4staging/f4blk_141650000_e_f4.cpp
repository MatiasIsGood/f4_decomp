// src/f4staging/f4blk_141650000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14165e0a0
namespace f4m_14165e0a0 {
// src: RTTI
struct hkcdSimdTree {
  struct Node_14165e0a0 {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector_14165e0a0 {
    virtual ~LeafCollector_14165e0a0() {}
    virtual void unk00(const unsigned *, int) = 0;
  };
  int m_storage;
  Node_14165e0a0 *m_nodes;
};

struct MeshTree_14165e0a0 {
  char reference[16];
  char staticTree[48];
  hkcdSimdTree simdTree;
};
struct Shape_14165e0a0 {
  char shapeData[0x68];
  MeshTree_14165e0a0 *tree;
};
struct Context_14165e0a0 {
  void *dispatcher, *codec;
};
struct AabbQuery_14165e0a0 {
  char filter[32];
  hkAabb bounds;
};
struct MeshQuery_14165e0a0 {
  const Shape_14165e0a0 *shape;
  Context_14165e0a0 *context;
  const AabbQuery_14165e0a0 *query;
  const void *queryInfo, *targetInfo, *codec, *filter;
  void *collector;
};
extern void FUN_141661890(const hkcdSimdTree *, const hkAabb &, MeshQuery_14165e0a0 *,
                          hkAabb &, unsigned);
extern void FUN_1416617c0(const hkcdSimdTree *, const hkAabb &, MeshQuery_14165e0a0 *,
                          unsigned);
extern void FUN_1416665c0(const void *, const hkAabb &, MeshQuery_14165e0a0 *, hkAabb &);
extern void FUN_1416866b0(const void *, void *, void *);
struct TreeSlot_14165e0a0 {
  hkAabb m_bounds;
  int m_index;
};
// src: PC_PDB_2019 0x140235a70
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  // src: PC_PDB_2019 0x140235a70
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  // src: PC_PDB_2019 0x14023a1e0
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper_14165e0a0 {
  MeshQuery_14165e0a0 &m_query;
  hkAabb m_aabb;
};

void FUN_14165e0a0(const Shape_14165e0a0 *shape, Context_14165e0a0 *context, const AabbQuery_14165e0a0 &query,
                   const void *queryInfo, const void *filter,
                   const void *targetInfo, void *collector, hkAabb *nearMiss) {
  MeshTree_14165e0a0 *tree = shape->tree;
  MeshQuery_14165e0a0 callback = {shape,      context,        &query, queryInfo,
                        targetInfo, context->codec, filter, collector};
  if (_mm_movemask_ps(_mm_cmple_ps(tree->simdTree.m_nodes->lx,
                                   tree->simdTree.m_nodes->hx))) {
    if (nearMiss)
      FUN_141661890(&tree->simdTree, query.bounds, &callback, *nearMiss, 1);
    else
      FUN_1416617c0(&tree->simdTree, query.bounds, &callback, 1);
  } else if (nearMiss)
    FUN_1416665c0(tree->staticTree, query.bounds, &callback, *nearMiss);
  else {
    OverlapWrapper_14165e0a0 wrapper = {callback, query.bounds};
    hkLocalArray<TreeSlot_14165e0a0> stack(64);
    FUN_1416866b0(tree->staticTree, &stack, &wrapper);
  }
}
}   // namespace f4m_14165e0a0

// @f4 0x14165e2c0
namespace f4m_14165e2c0 {
struct hkcdSimdTree {
  struct Node {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *, int) = 0;
  };
  int m_storage;
  Node *m_nodes;
};

struct MeshTree {
  char reference[16];
  char staticTree[48];
  hkcdSimdTree simdTree;
};
struct Shape {
  char shapeData[0x68];
  MeshTree *tree;
};
struct Context {
  void *dispatcher, *codec;
};
struct AabbQuery {
  char filter[32];
  hkAabb bounds;
};
struct MeshQuery {
  const Shape *shape;
  Context *context;
  const AabbQuery *query;
  const void *queryInfo, *targetInfo, *codec, *filter;
  void *collector;
};
extern void FUN_141663e40(const hkcdSimdTree *, const hkAabb &, MeshQuery *,
                          hkAabb &, unsigned);
extern void FUN_141661830(const hkcdSimdTree *, const hkAabb &, MeshQuery *,
                          unsigned);
extern void FUN_141666740(const void *, const hkAabb &, MeshQuery *, hkAabb &);
extern void FUN_141686b20(const void *, void *, void *);
struct TreeSlot {
  hkAabb m_bounds;
  int m_index;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper {
  MeshQuery &m_query;
  hkAabb m_aabb;
};

void FUN_14165e2c0(const Shape *shape, Context *context, const AabbQuery &query,
                   const void *queryInfo, const void *filter,
                   const void *targetInfo, void *collector, hkAabb *nearMiss) {
  MeshTree *tree = shape->tree;
  MeshQuery callback = {shape,      context,        &query, queryInfo,
                        targetInfo, context->codec, filter, collector};
  if (_mm_movemask_ps(_mm_cmple_ps(tree->simdTree.m_nodes->lx,
                                   tree->simdTree.m_nodes->hx))) {
    if (nearMiss)
      FUN_141663e40(&tree->simdTree, query.bounds, &callback, *nearMiss, 1);
    else
      FUN_141661830(&tree->simdTree, query.bounds, &callback, 1);
  } else if (nearMiss)
    FUN_141666740(tree->staticTree, query.bounds, &callback, *nearMiss);
  else {
    OverlapWrapper wrapper = {callback, query.bounds};
    hkLocalArray<TreeSlot> stack(64);
    FUN_141686b20(tree->staticTree, &stack, &wrapper);
  }
}
}   // namespace f4m_14165e2c0
