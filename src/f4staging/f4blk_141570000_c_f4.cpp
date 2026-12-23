// src/f4staging/f4blk_141570000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14157c800
namespace f4m_14157c800 {
struct hknpCompressedMeshShapeTree {
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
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
struct hknpCompressedMeshShapeData {
  char m_reference[16];
  hknpCompressedMeshShapeTree m_tree;
  char m_sections[0xb0 - 0x10 - sizeof(hknpCompressedMeshShapeTree)];
  hkcdSimdTree m_simdTree;
};
struct hknpCollisionQueryContext {
  void *m_dispatcher, *m_shapeTagCodec;
};
struct hknpAabbQuery {
  char m_filter[32];
  hkAabb m_aabb;
};
struct hknpQueryFilterData;
struct hknpShapeQueryInfo {
  char m_shapeInfo[40];
  void *m_shapeKeyMask;
};
class hknpCompressedMeshShape {
  char m_shape[0x58];
  hknpCompressedMeshShapeData *m_data;

public:
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
};
extern const __m128 DAT_14382ab70;
struct MeshDecoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  MeshDecoder() {
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = 0;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }
  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_sharedParms[1] =
        _mm_sub_ps(tree.m_domain.m_max.m_quad, tree.m_domain.m_min.m_quad);
    m_sharedParms[0] = tree.m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], DAT_14382ab70);
  }
};
class hknpCompressedMeshShapeInternals {
public:
  template <class T> struct AabbOverlaps : hkcdSimdTree::LeafCollector {
    MeshDecoder m_decoder;
    int m_bitsShift;
    void *m_mask;
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    void *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    T *m_collector;
    virtual void addLeaves(const unsigned *, int);
  };
};
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned>>
    MeshQuery;
extern void FUN_141585550(const hknpCompressedMeshShapeTree &, const hkAabb &,
                          void *, hkAabb &);
extern void FUN_14184be40(const hkcdSimdTree *, const hkAabb &, void *,
                          unsigned);
extern void FUN_1415d0820(const hknpCompressedMeshShapeTree &, void *, void *);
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
// src: PC_PDB_2019 0x14157c800
void hknpCompressedMeshShape::queryAabbImpl(
    hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hkArray<unsigned> *hits,
    hkAabb *nmpInOut) const {
  MeshQuery cmsQuery;
  const hknpCompressedMeshShapeTree &tree = m_data->m_tree;
  cmsQuery.m_decoder.initialize(tree);
  cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
  cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
  cmsQuery.m_queryContext = queryContext;
  cmsQuery.m_query = &query;
  cmsQuery.m_queryShapeInfo = &queryShapeInfo;
  cmsQuery.m_targetShape = this;
  cmsQuery.m_targetShapeInfo = &targetShapeInfo;
  cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
  cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
  cmsQuery.m_collector = hits;
  if (nmpInOut)
    FUN_141585550(tree, query.m_aabb, &cmsQuery, *nmpInOut);
  else if (_mm_movemask_ps(_mm_cmple_ps(m_data->m_simdTree.m_nodes->lx,
                                        m_data->m_simdTree.m_nodes->hx)))
    FUN_14184be40(&m_data->m_simdTree, query.m_aabb, &cmsQuery, 1);
  else {
    OverlapWrapper wrapper = {cmsQuery, query.m_aabb};
    hkLocalArray<TreeSlot> stack(64);
    FUN_1415d0820(tree, &stack, &wrapper);
  }
}
}   // namespace f4m_14157c800

// @f4 0x14157ca90
namespace f4m_14157ca90 {
struct hknpCompressedMeshShapeTree {
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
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
struct hknpCompressedMeshShapeData {
  char m_reference[16];
  hknpCompressedMeshShapeTree m_tree;
  char m_sections[0xb0 - 0x10 - sizeof(hknpCompressedMeshShapeTree)];
  hkcdSimdTree m_simdTree;
};
struct hknpCollisionQueryContext {
  void *m_dispatcher, *m_shapeTagCodec;
};
struct hknpAabbQuery {
  char m_filter[32];
  hkAabb m_aabb;
};
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;
struct hknpShapeQueryInfo {
  char m_shapeInfo[40];
  void *m_shapeKeyMask;
};
class hknpCompressedMeshShape {
  char m_shape[0x58];
  hknpCompressedMeshShapeData *m_data;

public:
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hknpCollisionQueryCollector *,
                             hkAabb *) const;
};
extern const __m128 DAT_14382ab70;
struct MeshDecoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  MeshDecoder() {
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = 0;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }
  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_sharedParms[1] =
        _mm_sub_ps(tree.m_domain.m_max.m_quad, tree.m_domain.m_min.m_quad);
    m_sharedParms[0] = tree.m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], DAT_14382ab70);
  }
};
class hknpCompressedMeshShapeInternals {
public:
  template <class T> struct AabbOverlaps : hkcdSimdTree::LeafCollector {
    MeshDecoder m_decoder;
    int m_bitsShift;
    void *m_mask;
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    void *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    T *m_collector;
    virtual void addLeaves(const unsigned *, int);
  };
};
class hknpCollisionQueryCollector;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>
    MeshQuery;
extern void FUN_1415856d0(const hknpCompressedMeshShapeTree &, const hkAabb &,
                          void *, hkAabb &);
extern void FUN_14184be90(const hkcdSimdTree *, const hkAabb &, void *, hkAabb &,
                          unsigned);
extern void FUN_14184be40(const hkcdSimdTree *, const hkAabb &, void *,
                          unsigned);
extern void FUN_1415d0c30(const hknpCompressedMeshShapeTree &, void *, void *);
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
// src: PC_PDB_2019 0x14157ca90
void hknpCompressedMeshShape::queryAabbImpl(
    hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector,
    hkAabb *nmpInOut) const {
  MeshQuery cmsQuery;
  const hknpCompressedMeshShapeTree &tree = m_data->m_tree;
  cmsQuery.m_decoder.initialize(tree);
  cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
  cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
  cmsQuery.m_queryContext = queryContext;
  cmsQuery.m_query = &query;
  cmsQuery.m_queryShapeInfo = &queryShapeInfo;
  cmsQuery.m_targetShape = this;
  cmsQuery.m_targetShapeInfo = &targetShapeInfo;
  cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
  cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
  cmsQuery.m_collector = collector;
  int useSimdTree = _mm_movemask_ps(_mm_cmple_ps(m_data->m_simdTree.m_nodes->lx,
                                                m_data->m_simdTree.m_nodes->hx));
  if (nmpInOut) {
    if (useSimdTree)
      FUN_14184be90(&m_data->m_simdTree, query.m_aabb, &cmsQuery, *nmpInOut, 1);
    else
      FUN_1415856d0(tree, query.m_aabb, &cmsQuery, *nmpInOut);
  } else if (useSimdTree)
    FUN_14184be40(&m_data->m_simdTree, query.m_aabb, &cmsQuery, 1);
  else {
    OverlapWrapper wrapper = {cmsQuery, query.m_aabb};
    hkLocalArray<TreeSlot> stack(64);
    FUN_1415d0c30(tree, &stack, &wrapper);
  }
}
}   // namespace f4m_14157ca90
