// src/f4staging/f4blk_141580000_0_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141580170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141580170 {
#define HK_DISABLE_MATH_CONSTRUCTORS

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
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector;
extern const hkVector4f DAT_14382ab70;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  struct CodecParameters {
    hkVector4f offset, scale;
    CodecParameters() { offset.setZero(); scale.setZero(); }
  };
  CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

  void initialize(const hknpCompressedMeshShapeTree &tree) {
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
    m_sharedParms.scale.setSub(m_mesh->m_domain.m_max, m_mesh->m_domain.m_min);
    m_sharedParms.offset = m_mesh->m_domain.m_min;
    m_sharedParms.scale.mul(DAT_14382ab70);
  }
};
struct MeshPairDecoders {
  Decoder m_decoders[2];
  int m_bitsShift[2];
};
struct MeshPairQuery : MeshPairDecoders {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpCompressedMeshShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpShapeTagCodec *m_queryShapeTagCodec;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_targetShapeTagCodec;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  hknpCollisionQueryCollector *m_collector;
};
struct GetClosestPointsToMeshQueryUnscaled : MeshPairQuery {};
struct GetClosestPointsToMeshQueryScaled : MeshPairQuery {};
}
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
  struct NodeContext;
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
  template<class TreeA, class TreeB> struct SlotPair {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot m_slots[2];
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> MeshQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, MeshQueries::SlotPair<hknpCompressedMeshShapeTree,hknpCompressedMeshShapeTree> > MeshPairStack;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
using namespace hknpCompressedMeshShapeInternals;
extern void FUN_141589220(bool, const hknpCompressedMeshShapeTree &, const hknpCompressedMeshShapeTree &, MeshPairStack &, GetClosestPointsToMeshQueryUnscaled &, const MeshNodeContext *, const MeshNodeContext *);
extern void FUN_141587f60(bool, const hknpCompressedMeshShapeTree &, const hknpCompressedMeshShapeTree &, MeshPairStack &, GetClosestPointsToMeshQueryScaled &, const MeshNodeContext *, const MeshNodeContext *);
class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToCompressedMesh(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
void hknpCompressedMeshShapeUtil::getClosestPointsToCompressedMesh(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpCompressedMeshShape *queryShape = static_cast<const hknpCompressedMeshShape *>(query.m_shape);
  const hknpCompressedMeshShapeTree &treeA = queryShape->m_data->m_meshTree;
  const hknpCompressedMeshShapeTree &treeB = targetShape->m_data->m_meshTree;
  hkTransformf targetToQuery;
  targetToQuery._setInverse(queryToTarget);
  if (!queryShapeInfo.m_shapeIsScaled && !targetShapeInfo.m_shapeIsScaled) {
    GetClosestPointsToMeshQueryUnscaled cmsQuery;
    cmsQuery.m_decoders[0].initialize(treeA);
    cmsQuery.m_decoders[1].initialize(treeB);
    cmsQuery.m_bitsShift[0] = 32 - treeA.m_bitsPerKey;
    cmsQuery.m_bitsShift[1] = 32 - treeB.m_bitsPerKey;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = queryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_queryShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_targetToQuery = targetToQuery;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    FUN_141589220(false, treeA, treeB, MeshPairStack(), cmsQuery, 0, 0);
  } else {
    GetClosestPointsToMeshQueryScaled cmsQuery;
    cmsQuery.m_decoders[0].initialize(treeA);
    cmsQuery.m_decoders[1].initialize(treeB);
    cmsQuery.m_bitsShift[0] = 32 - treeA.m_bitsPerKey;
    cmsQuery.m_bitsShift[1] = 32 - treeB.m_bitsPerKey;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = queryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_queryShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    targetShapeInfo.getScaledTransform(targetToQuery, cmsQuery.m_targetToQuery);
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    FUN_141587f60(false, treeA, treeB, MeshPairStack(), cmsQuery, 0, 0);
  }
}
}   // namespace f4m_141580170
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141580ca0
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141580ca0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
struct hknpCollisionQueryContext {
  void *m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
};
class hknpHeightFieldShape : public hknpShape {};
struct hknpQueryFilterData {
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  hkUint64 m_userData;
  hknpQueryFilterData()
      : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  void *m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
  const hknpShape *m_shape;
  float m_maxDistance;
  const void *m_body;
  hknpClosestPointsQuery() : m_shape(0), m_maxDistance(0), m_body(0) {}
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
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector;
extern const hkVector4f DAT_14382ab70;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  void initialize(const hknpCompressedMeshShapeTree &tree) {

    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_primitives = 0;
    m_packedVertices = 0;
    m_section = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_mesh = &tree;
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
struct GetClosestPointsToHeightFieldQueryBase : BaseUnaryQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpHeightFieldShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpQueryFilterData *m_targetShapeFilterData;
  const hknpShapeTagCodec *m_targetShapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  hknpCollisionQueryCollector *m_collector;
  hknpClosestPointsQuery m_flippedQuery;
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  int m_selectResult;
};
struct GetClosestPointsToHeightFieldQueryUnscaled
    : GetClosestPointsToHeightFieldQueryBase {};
struct GetClosestPointsToHeightFieldQueryScaled0
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield;
};
struct GetClosestPointsToHeightFieldQueryScaled1
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_targetToQueryWithScale;
};
struct GetClosestPointsToHeightFieldQueryScaled2
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield,
      m_targetToWorldWithScale;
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
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
using namespace hknpCompressedMeshShapeInternals;
template <class Query>
static __forceinline void traverse(const hknpCompressedMeshShapeTree &smt,
                                   Query &cmsQuery) {
  hkcdTreeQueriesStacks::Dynamic<
      64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>
      stack;
  MeshQueries::unary(smt, stack, cmsQuery);
}

class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToHeightfield(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x141580ca0
void hknpCompressedMeshShapeUtil::getClosestPointsToHeightfield(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpHeightFieldShape *heightfieldQueryShape =
      query.m_shape->m_flags & 8
          ? static_cast<const hknpHeightFieldShape *>(query.m_shape)
          : 0;
  const hknpCompressedMeshShapeTree &smt = targetShape->m_data->m_meshTree;
  hkTransformf targetToQuery;
  targetToQuery._setInverse(queryToTarget);
  if (!targetShapeInfo.m_shapeIsScaled) {
    if (!queryShapeInfo.m_shapeIsScaled) {
      GetClosestPointsToHeightFieldQueryUnscaled cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      traverse(smt, cmsQuery);
    } else {
      GetClosestPointsToHeightFieldQueryScaled0 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      hkTransformf heightfieldToWorld;
      queryShapeInfo.getScaledTransform(*queryShapeInfo.m_shapeToWorld,
                                        heightfieldToWorld);
      cmsQuery.m_heightfieldToWorld = heightfieldToWorld;
      cmsQuery.m_worldToHeightfield._setInverse(heightfieldToWorld);
      traverse(smt, cmsQuery);
    }
  } else {
    if (!queryShapeInfo.m_shapeIsScaled) {
      GetClosestPointsToHeightFieldQueryScaled1 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      targetShapeInfo.getScaledTransform(targetToQuery,
                                         cmsQuery.m_targetToQueryWithScale);
      traverse(smt, cmsQuery);
    } else {
      GetClosestPointsToHeightFieldQueryScaled2 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      hkTransformf heightfieldToWorld;
      queryShapeInfo.getScaledTransform(*queryShapeInfo.m_shapeToWorld,
                                        heightfieldToWorld);
      cmsQuery.m_heightfieldToWorld = heightfieldToWorld;
      cmsQuery.m_worldToHeightfield._setInverse(heightfieldToWorld);
      targetShapeInfo.getScaledTransform(*targetShapeInfo.m_shapeToWorld,
                                         cmsQuery.m_targetToWorldWithScale);
      traverse(smt, cmsQuery);
    }
  }
}
}   // namespace f4m_141580ca0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
