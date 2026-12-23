// src/f4staging/f4blk_141580000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1415807a0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1415807a0 {
#define g_vectorfConstants DAT_143828450

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
struct hknpCollisionQueryContext {
  void *m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  virtual int getType() const;
  virtual int calcSize() const;
  virtual void calcAabb(const hkTransformf &, hkAabb &) const;
};
class hknpConvexShape : public hknpShape {};
struct hknpClosestPointsQuery {
  char m_collisionQuery[32];
  const hknpShape *m_shape;
};
struct hknpShapeQueryInfo {
  const void *m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  const hkTransformf *m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  unsigned m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void getScaledTransform(const hkTransformf &source,
                                        hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
struct hknpCompressedMeshShapeTree {
  void *m_nodes;
  int m_numNodes, m_nodeCapacity;
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
  char m_sectionsAndVertices[0xa0 - 0x38];
};
class hkcdSimdTree : public hkBaseObject {
public:
  struct Node {
    hkVector4f m_bounds[6];
    hkIntVector m_data;
  };
  hkArray<Node> m_nodes;
  template <class Query>
  void closestFromAabb(const hkAabb &, const hkSimdFloat32 &, Query &,
                       unsigned) const;
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
  hkcdSimdTree m_simdTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector {
public:
  void *m_virtualTable;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
extern const hkVector4f DAT_14382ab70;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  void initialize(const hknpCompressedMeshShapeTree &tree) {

    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = &tree;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_sharedParms[1] = _mm_sub_ps(m_mesh->m_domain.m_max.m_quad,
                                  m_mesh->m_domain.m_min.m_quad);
    m_sharedParms[0] = m_mesh->m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], DAT_14382ab70.m_quad);
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int m_bitsShift;
  const hknpShapeKeyMask *m_mask;
};
struct GetClosestPointsToConvexQueryBase : BaseUnaryQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpConvexShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hkTransformf m_queryToTarget;
  bool m_queryAndTargetSwapped, m_isQueryShapePoint;
  hknpCollisionQueryCollector *m_collector;
};
struct GetClosestPointsToConvexQueryUnscaled
    : GetClosestPointsToConvexQueryBase {};
struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
  hkTransformf m_targetToWorldWithScale;
  hkAabb m_queryAabb;
  int m_selectResult;
};
} // namespace hknpCompressedMeshShapeInternals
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
namespace hkcdStaticTree {
class DynamicStorage5;
template <class Storage> struct Tree {
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    int m_index;
  };
};
} // namespace hkcdStaticTree
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
  Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Tree, class Query>
  static hkSimdFloat32 closest(const Tree &, const hkAabb &, Query &,
                               const hkSimdFloat32 &);
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
using namespace hknpCompressedMeshShapeInternals;
class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToConvex(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x1415807a0
void hknpCompressedMeshShapeUtil::getClosestPointsToConvex(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpConvexShape *convexQueryShape =
      query.m_shape->m_flags & 1
          ? static_cast<const hknpConvexShape *>(query.m_shape)
          : 0;
  const hknpCompressedMeshShapeTree &tree = targetShape->m_data->m_meshTree;
  if (!targetShapeInfo.m_shapeIsScaled) {
    hkAabb aabb;
    {
      hkTransformf transform;
      queryShapeInfo.getScaledTransform(queryToTarget, transform);
      query.m_shape->calcAabb(transform, aabb);
    }
    GetClosestPointsToConvexQueryUnscaled cmsQuery;
    cmsQuery.m_decoder.initialize(tree);
    cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = convexQueryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_isQueryShapePoint =
        targetShape->m_convexRadius == 0 &&
        aabb.m_min.equal(aabb.m_max)
            .allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    hkSimdFloat32 threshold = collector->m_earlyOutThreshold;
    const hkcdSimdTree::Node *nodes =
        targetShape->m_data->m_simdTree.m_nodes.begin();
    hkSimdFloat32 maxDistSquared = threshold * threshold;
    if (nodes[1].m_bounds[0].lessEqual(nodes[1].m_bounds[1]).anyIsSet())
      targetShape->m_data->m_simdTree.closestFromAabb(aabb, maxDistSquared,
                                                      cmsQuery, 1);
    else
      MeshQueries::closest(tree, aabb, cmsQuery, maxDistSquared);
  } else {
    GetClosestPointsToConvexQueryScaled cmsQuery;
    cmsQuery.m_decoder.initialize(tree);
    cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = convexQueryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_isQueryShapePoint = false;
    hkTransformf queryToWorld;
    queryShapeInfo.getScaledTransform(*queryShapeInfo.m_shapeToWorld,
                                      queryToWorld);
    query.m_shape->calcAabb(queryToWorld, cmsQuery.m_queryAabb);
    targetShapeInfo.getScaledTransform(*targetShapeInfo.m_shapeToWorld,
                                       cmsQuery.m_targetToWorldWithScale);
    hkcdTreeQueriesStacks::Dynamic<
        64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>
        stack;
    MeshQueries::unary(tree, stack, cmsQuery);
  }
}
}   // namespace f4m_1415807a0
#pragma pop_macro("g_vectorfConstants")
