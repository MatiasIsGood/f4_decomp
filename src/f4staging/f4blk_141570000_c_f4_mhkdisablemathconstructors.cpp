// src/f4staging/f4blk_141570000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"

// @f4 0x14157cfe0
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14157cfe0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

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
struct hknpShapeCastQuery {
  char m_collisionQuery[32];
  hkPadSpu<const hknpShape *> m_shape;
  hkcdRay m_ray;
  hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
};
struct hknpShapeQueryInfo {
  const void *m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void setTransformWithScale(const hkTransformf &source, hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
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
class hknpCollisionQueryCollector {
public:
  void *m_virtualTable;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};

class hkcdSimdTree : public hkBaseObject {
public:
  struct Node {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
    hkUint32 m_data[4];
  };
  hkArray<Node> m_nodes;
  template <class Query>
  void aabbCast(const hkcdRay &, const hkVector4f &, Query &, bool, unsigned) const;
};

struct hknpCompressedMeshShapeTree {
  typedef hkcdStaticTree::DynamicStorage5 Storage;
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  char m_sectionData[0xa0 - 0x3c];
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
  hkcdSimdTree m_simdTree;

  __forceinline bool hasSimdTree() const {
    const hkcdSimdTree::Node &root = m_simdTree.m_nodes[1];
    return root.m_lx.lessEqual(root.m_hx).anyIsSet() != 0;
  }
};
class hknpCompositeShape : public hknpShape {
  char m_compositeData[0x60 - sizeof(hknpShape)];
};
class hknpCompressedMeshShape : public hknpCompositeShape {
  hknpCompressedMeshShapeData *m_data;
public:
  static void castShapeImpl(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
                            const hknpShapeQueryInfo &, const hknpShape *,
                            const hknpQueryFilterData &, const hknpShapeQueryInfo &, bool,
                            hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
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
  struct BaseUnaryQuery {
    MeshDecoder m_decoder;
    int m_bitsShift;
    const hknpShapeKeyMask *m_mask;
  };
  struct ShapeCastQueryBase : BaseUnaryQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext *m_queryContext;
    const hknpShapeCastQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpQueryFilterData *m_targetShapeFilterData;
    const hknpShapeTagCodec *m_targetShapeTagCodec;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpCompositeShape *m_targetShape;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector *m_collector, *m_startCollector;
  };
  struct ShapeCastQueryUnscaled : ShapeCastQueryBase {};
  struct ShapeCastQueryScaled : ShapeCastQueryBase {
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    hkTransformf m_targetToWorldWithScale;
    int m_selectResult;
  };
};
template <template <int, class> class Stack, int Capacity, int Options> struct hkcdTreeQueries {
  template <class Tree, class Query>
  static void aabbCastExternal(const Tree &, const hkcdRay &, const hkVector4f &, Query &);
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
  template <class Tree, class Query>
  static __forceinline void unary(const Tree &tree, Query &query) {
    Stack<Capacity, typename hkcdStaticTree::Tree<typename Tree::Storage>::Slot> stack;
    unary(tree, stack, query);
  }
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
static __forceinline void setOriginDirection(hkcdRay &ray, const hkVector4f &origin,
                                     const hkVector4f &direction) {
  hkVector4f dir;
  dir.setXYZ_W(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  dir.zeroIfTrue(dir.equalZero());
  hkVector4f inverse;
  inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inverse.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_direction = dir;
  ray.m_origin = origin;
  ray.m_invDirection = inverse;
}

// src: PC_PDB_2019 0x14157cfe0
void hknpCompressedMeshShape::castShapeImpl(
    hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
    hknpCollisionQueryCollector *startCollector) {
  const hknpCompressedMeshShape *mesh = static_cast<const hknpCompressedMeshShape *>(targetShape);
  hkTransformf queryToTarget;
  queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
  hkSimdFloat32 aabbExpansion;
  aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                       hkSimdFloat32::fromFloat(query.m_startTolerance));
  const hknpCompressedMeshShapeTree &meshTree = mesh->m_data->m_meshTree;
  if (!targetShapeInfo.m_shapeIsScaled) {
    hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled cmsQuery;
    cmsQuery.m_decoder.initialize(mesh->m_data->m_meshTree);
    cmsQuery.m_bitsShift = 32 - meshTree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShape = mesh;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_startCollector = startCollector;
    cmsQuery.m_queryToMesh = queryToTarget;

    hkVector4f localQueryAabbHalfExtents;
    hkTransformf queryToTargetWithScale;
    queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
    hkcdRay cmsInternalRay;
    hkAabb localQueryAabb;
    query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
    localQueryAabb.expandBy(aabbExpansion);
    localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);
    hkVector4f rayStart;
    localQueryAabb.getCenter(rayStart);
    setOriginDirection(cmsInternalRay, rayStart, query.m_ray.m_direction);
    if (mesh->m_data->hasSimdTree()) {
      if (collector->m_hints & 1)
        mesh->m_data->m_simdTree.aabbCast(cmsInternalRay, localQueryAabbHalfExtents, cmsQuery, true, 1);
      else
        mesh->m_data->m_simdTree.aabbCast(cmsInternalRay, localQueryAabbHalfExtents, cmsQuery, false, 1);
    } else {
      MeshQueries::aabbCastExternal(meshTree, cmsInternalRay, localQueryAabbHalfExtents, cmsQuery);
    }
  } else {
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled cmsQuery;
    cmsQuery.m_decoder.initialize(mesh->m_data->m_meshTree);
    cmsQuery.m_bitsShift = 32 - meshTree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShape = mesh;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_startCollector = startCollector;
    cmsQuery.m_queryToMesh = queryToTarget;

    hkTransformf queryToWorldWithScale, targetToWorldWithScale;
    queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
    hkAabb queryAabbWs;
    query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
    queryAabbWs.expandBy(aabbExpansion);
    hkVector4f rayStartWs, rayDirectionWs;
    queryAabbWs.getHalfExtents(cmsQuery.m_halfExtent);
    targetShapeInfo.setTransformWithScale(*targetShapeInfo.m_shapeToWorld, targetToWorldWithScale);
    queryAabbWs.getCenter(rayStartWs);
    rayDirectionWs._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    setOriginDirection(cmsQuery.m_ray, rayStartWs, rayDirectionWs);
    cmsQuery.m_targetToWorldWithScale = targetToWorldWithScale;
    MeshQueries::unary(meshTree, cmsQuery);
  }
}
}   // namespace f4m_14157cfe0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
