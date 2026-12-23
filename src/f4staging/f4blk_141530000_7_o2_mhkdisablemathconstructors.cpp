// src/f4staging/f4blk_141530000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1415375c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415375c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    void reset() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() {
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e+38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
    m_queryType = 0;
    m_hitResult = 0;
  }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned DAT_142dbe8c0[];
namespace hknpCollisionQueryType {
enum Enum { AABB = 5 };
}
struct hknpShapeKeyPath {
  void appendSubKey(uint32_t subKey, unsigned char numBits) {
    const unsigned char newSize = m_size + numBits;
    m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) |
            (m_key & DAT_142dbe8c0[m_size]);
    m_size += numBits;
  }

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hknpShapeQueryInfo(const hknpShapeQueryInfo &other) {
    m_body = other.m_body;
    m_rootShape = other.m_rootShape;
    m_parentShape = other.m_parentShape;
    m_shapeKeyPath = other.m_shapeKeyPath;
    m_shapeToWorld = other.m_shapeToWorld;
    m_shapeKeyMask = 0;
    m_shapeIsScaled = other.m_shapeIsScaled;
    m_shapeScaleMode = other.m_shapeScaleMode;
    m_shapeScale = other.m_shapeScale;
    m_shapeScaleOffset = other.m_shapeScaleOffset;
    m_shapeConvexRadius = other.m_shapeConvexRadius;
  }

  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const void *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct hknpAabbQuery : public hknpCollisionQuery {
  hkAabb m_aabb;
};
struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  enum ScaleMode { Surface, Vertices };
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  hkUint8 m_padding[8];
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &,
                                hkcdGsk::Cache const *, bool, unsigned int,
                                hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int,
                           GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int,
                            struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(struct hknpCollisionQueryContext *,
                           const class hknpRayCastQuery &,
                           const struct hknpQueryFilterData &,
                           const struct hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *,
                              const class hknpPointQuery &,
                              const hknpQueryFilterData &,
                              const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *,
                             const struct hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  void getFullTransformInverse(hkTransformf &) const;
  unsigned flags() const { return m_transform.getColumn(0).getInt24W(); }
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, const hkSimdFloat32 &,
              hkAabb &);
}
struct hknpCompoundShapeAabbOverlapsProcessInstanceData {
  hkAabb m_transformedAabb;
  hknpCollisionQueryContext *m_queryContext;
  const hknpAabbQuery *m_query;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpCompoundShape : public hknpShape {
public:
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
  __declspec(align(16)) hkArray<hknpShapeInstance> m_instances;
};
class hknpDynamicCompoundShape : public hknpCompoundShape {};
struct hknpShapeKeyMask : public hkBaseObject {};
struct hknpDynamicCompoundShapeInternals;
template <class Internals> class hknpCompoundShapeInternals {
public:
  template <int Mode> struct Accessor {
    const hknpDynamicCompoundShape *m_targetShape;
    const hknpShapeKeyMask *m_mask;
  };
  template <int Mode, class Collector> struct AabbOverlaps : Accessor<Mode> {
    Collector *m_collector;
    hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
  };
};

class hknpAabbQueryUtil {
public:
  static __forceinline void
  addHit(const hknpBody *__restrict queryBody,
         const hknpQueryFilterData &queryShapeFilterData,
         const hknpBody *__restrict targetBody, unsigned targetShapeKey,
         const hknpQueryFilterData &targetShapeFilterData,
         hknpCollisionQueryCollector *collector) {
    hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB;
    result.m_queryBodyInfo.m_bodyId =
        queryBody ? queryBody->m_id : hknpBodyId();
    result.m_queryBodyInfo.m_shapeMaterialId =
        queryShapeFilterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        queryShapeFilterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId =
        targetBody ? targetBody->m_id : hknpBodyId();
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
    collector->addHit(result);
  }
};
namespace hkAabbUtil {
__forceinline void transformAabbIntoLocalSpace(const hkTransformf &transform,
                                               const hkAabb &in, hkAabb &out) {
  hkVector4f center, half;
  in.getCenter(center);
  in.getHalfExtents(half);
  hkRotationf inverse;
  inverse._setTranspose(transform.getRotation());
  hkVector4f extentX;
  extentX.setMul(half.getComponent<0>(), inverse.getColumn<0>());
  hkVector4f extentY;
  extentY.setMul(half.getComponent<1>(), inverse.getColumn<1>());
  hkVector4f extentZ;
  extentZ.setMul(half.getComponent<2>(), inverse.getColumn<2>());
  extentX.setAbs(extentX);
  extentY.setAbs(extentY);
  extentZ.setAbs(extentZ);
  hkVector4f radius;
  radius.setAdd(extentX, extentY);
  radius.add(extentZ);
  hkVector4f negative;
  negative.setNeg<4>(radius);

  // Rotate the translated center by the transpose, keeping the packed W lane.
  hkVector4f delta;
  delta.setSub(center, transform.getTranslation());
  const hkRotationf &rotation = transform.getRotation();
  hkVector4f columnX = rotation.getColumn<0>();
  hkVector4f columnY = rotation.getColumn<1>();
  const hkVector4f columnZ = rotation.getColumn<2>();
  const hkQuadFloat32 xy = _mm_unpacklo_ps(columnX.m_quad, columnY.m_quad);
  const hkQuadFloat32 rowZ = _mm_shuffle_ps(
      _mm_unpackhi_ps(columnX.m_quad, columnY.m_quad), columnZ.m_quad,
      _MM_SHUFFLE(3, 2, 1, 0));
  columnX.m_quad = _mm_movelh_ps(xy, columnZ.m_quad);
  columnY.m_quad = _mm_shuffle_ps(_mm_movehl_ps(columnX.m_quad, xy),
                                 columnZ.m_quad, _MM_SHUFFLE(3, 1, 1, 0));

  const hkQuadFloat32 deltaX =
      _mm_shuffle_ps(delta.m_quad, delta.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
  const hkQuadFloat32 deltaY =
      _mm_shuffle_ps(delta.m_quad, delta.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
  const hkQuadFloat32 deltaZ =
      _mm_shuffle_ps(delta.m_quad, delta.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
  hkVector4f localCenter;
  const hkQuadFloat32 projectedX = _mm_mul_ps(columnX.m_quad, deltaX);
  const hkQuadFloat32 projectedY = _mm_mul_ps(columnY.m_quad, deltaY);
  const hkQuadFloat32 projectedZ = _mm_mul_ps(rowZ, deltaZ);
  localCenter.m_quad = _mm_add_ps(_mm_add_ps(projectedX, projectedY), projectedZ);
  radius.add(localCenter);
  out.m_max = radius;
  out.m_min = negative;
  out.m_min.add(localCenter);
}
} // namespace hkAabbUtil
template <class Collector>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(
    const hknpCompoundShape *compound, const hknpShape *model,
    int instanceIndex, const hknpShapeInstance &instanceValue,
    const hknpShapeKeyMask *mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData *output,
    hkAabb *__restrict nmpAabbInOut, Collector *collector) {
  hknpQueryFilterData targetChildShapeFilterData =
      *output->m_targetShapeFilterData;
  hknpShapeKeyPath targetChildShapeKeyPath =
      output->m_targetShapeInfo->m_shapeKeyPath;
  const int bits = compound->m_numShapeKeyBits;
  targetChildShapeKeyPath.appendSubKey(instanceIndex, bits);
  if (output->m_queryContext->m_shapeTagCodec) {
    output->m_shapeTagCodec->decode(
        instanceValue.m_shapeTag, hknpCollisionQueryType::AABB,
        output->m_targetShapeInfo->m_body,
        output->m_targetShapeInfo->m_rootShape, compound,
        targetChildShapeKeyPath.m_key, instanceValue.m_shape.val(),
        &targetChildShapeFilterData);
    const hknpCollisionFilter *filter = output->m_query->m_filter;
    if (filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData.m_materialId =
          output->m_query->m_filterData.m_materialId;
      shapeFilterInputA.m_filterData.m_collisionFilterInfo =
          output->m_query->m_filterData.m_collisionFilterInfo;
      shapeFilterInputA.m_filterData.m_userData =
          output->m_query->m_filterData.m_userData;
      shapeFilterInputA.m_body = output->m_queryShapeInfo->m_body;
      shapeFilterInputA.m_rootShape = output->m_queryShapeInfo->m_rootShape;
      shapeFilterInputA.m_parentShape = output->m_queryShapeInfo->m_parentShape;
      shapeFilterInputA.m_shapeKey =
          output->m_queryShapeInfo->m_shapeKeyPath.m_key;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData.m_materialId =
          targetChildShapeFilterData.m_materialId;
      shapeFilterInputB.m_filterData.m_collisionFilterInfo =
          targetChildShapeFilterData.m_collisionFilterInfo;
      shapeFilterInputB.m_filterData.m_userData =
          targetChildShapeFilterData.m_userData;
      shapeFilterInputB.m_body = output->m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = output->m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = compound;
      shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.m_key;
      shapeFilterInputB.m_shape = instanceValue.m_shape.val();
      if (!output->m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::AABB, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  if (model->m_dispatchType != 2) {
    hknpAabbQueryUtil::addHit(
        output->m_queryShapeInfo->m_body, output->m_query->m_filterData,
        output->m_targetShapeInfo->m_body, targetChildShapeKeyPath.m_key,
        targetChildShapeFilterData, collector);
  } else {
    hknpAabbQuery subQuery = *output->m_query;
    if (instanceValue.flags() & 8) {
      hkTransformf invTransform;
      instanceValue.getFullTransformInverse(invTransform);
      hkSimdFloat32 radius = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
      hkAabbUtil::calcAabb(invTransform, output->m_transformedAabb, radius,
                           subQuery.m_aabb);
    } else if (instanceValue.flags() & 4) {
      hkAabbUtil::transformAabbIntoLocalSpace(instanceValue.m_transform,
                                              hkAabb(output->m_transformedAabb),
                                              subQuery.m_aabb);
    } else {
      subQuery.m_aabb.m_min.setSub(output->m_transformedAabb.m_min,
                                   instanceValue.m_transform.getTranslation());
      subQuery.m_aabb.m_max.setSub(output->m_transformedAabb.m_max,
                                   instanceValue.m_transform.getTranslation());
    }
    hknpShapeQueryInfo targetChildShapeInfo(*output->m_targetShapeInfo);
    targetChildShapeInfo.m_parentShape = model;
    targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
    targetChildShapeInfo.m_shapeKeyMask = mask;
    hkAabb nmpAabb;
    nmpAabb.m_max.setConstant<HK_QUADREAL_HIGH>();
    nmpAabb.m_min.setNeg<4>(nmpAabb.m_max);
    model->queryAabbImpl(output->m_queryContext, subQuery,
                         *output->m_queryShapeInfo, targetChildShapeFilterData,
                         targetChildShapeInfo, collector, &nmpAabb);
    if (!(instanceValue.flags() & 12)) {
      nmpAabb.m_min.add(instanceValue.m_transform.getTranslation());
      nmpAabb.m_max.add(instanceValue.m_transform.getTranslation());
    } else {
      hkVector4f lower, upper;
      lower.setSub(subQuery.m_aabb.m_min, nmpAabb.m_min);
      upper.setSub(nmpAabb.m_max, subQuery.m_aabb.m_max);
      lower.setMin(lower, upper);
      hkSimdFloat32 nmpRadius = lower.horizontalMin<3>();
      if (instanceValue.flags() & 8) {
        hkVector4f scale = instanceValue.m_scale;
        hkSimdFloat32 maxScale = scale.horizontalMin<3>();
        nmpRadius.mul(maxScale);
      }
      nmpAabb = output->m_transformedAabb;
      nmpAabb.expandBy(nmpRadius);
    }
    nmpAabbInOut->setIntersection(nmpAabb, *nmpAabbInOut);
  }
}
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::
    AabbOverlaps<0, hknpCollisionQueryCollector>
        CompoundQuery;

namespace hkcdDynamicTree {
struct Codec32 {
  hkAabb m_aabb;
  hkUint16 child(int side) const {
    return m_aabb.m_max.m_quad.m128_u16[6 + side];
  }
  hkAabb bounds() const {
    hkAabb box;
    box.m_max.setXYZ_0(m_aabb.m_max);
    box.m_min = m_aabb.m_min;
    return box;
  }
};
} // namespace hkcdDynamicTree
struct hknpDynamicCompoundShapeTree {
  hkArray<hkcdDynamicTree::Codec32> m_nodes;
  hkUint16 m_firstFree;
  __declspec(align(8)) unsigned m_numLeaves;
  unsigned m_path;
  hkUint16 m_root;

  struct NodeContext {
    hkAabb m_aabb;
    const hkcdDynamicTree::Codec32 *m_node;
    hkUint16 m_index;
  };
  __forceinline void setContextFromSlot(NodeContext &context,
                                        hkUint16 index) const {
    context.m_index = index;
    context.m_node = &m_nodes[index];
    context.m_aabb = context.m_node->bounds();
  }
  __forceinline void fetchChildren(const NodeContext &context,
                                   NodeContext (&children)[2]) const {
    setContextFromSlot(children[0], context.m_node->child(0));
    setContextFromSlot(children[1], context.m_node->child(1));
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;
};
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct AabbOverlapsNearMissAabbWrapper {
    Q &m_query;
    hkAabb m_aabb, m_nearMissAabb;
    static __forceinline hkBool32 processNode(
        const hkAabb &box, const hkAabb &bounds, hkAabb &nearMiss) {
      const hkVector4Comparison minMask = box.m_min.lessEqual(bounds.m_max);
      const hkVector4Comparison maxMask = bounds.m_min.lessEqual(box.m_max);
      hkVector4f lower;
      lower.setMax(nearMiss.m_min, bounds.m_max);
      nearMiss.m_min.setSelect(minMask, nearMiss.m_min, lower);
      hkVector4f upper;
      upper.setMin(nearMiss.m_max, bounds.m_min);
      nearMiss.m_max.setSelect(maxMask, nearMiss.m_max, upper);
      hkVector4Comparison hit;
      hit.setAnd(minMask, maxMask);
      return hit.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }
    __forceinline void processLeaf(unsigned index) {
      const hknpDynamicCompoundShape *target = m_query.m_targetShape;
      const hknpShapeInstance &instance =
          target->m_instances[static_cast<hkInt16>(index)];
      if (static_cast<hkUint8>(instance.flags() >> 6) & 1)
        hknpCompoundShapeAabbOverlapsProcessInstance(
            target, instance.m_shape.val(), index, instance, 0, &m_query.m_data,
            &m_nearMissAabb, m_query.m_collector);
    }
  };
  template <class Tree, class Stack, class Query>
  static void unary(const Tree &, Stack &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkUint16> QueryStack;
typedef TreeQueries::AabbOverlapsNearMissAabbWrapper<CompoundQuery>
    NearMissQuery;

// src: PC_PDB_2019 0x1415375c0
template <>
template <>
void TreeQueries::unary<hknpDynamicCompoundShapeTree, QueryStack,
                        NearMissQuery>(const hknpDynamicCompoundShapeTree &tree,
                                       QueryStack &stackInstance,
                                       NearMissQuery &query) {
  if (!tree.m_root)
    return;
  const int stackBase = stackInstance.m_stack.getSize();
  hknpDynamicCompoundShapeTree::NodeContext context;
  const hkAabb testBounds = query.m_aabb;
  tree.setContextFromSlot(context, tree.m_root);
  if (!testBounds.overlapsUpdateSmallestNonExtraHitAabb(
          context.m_aabb, query.m_nearMissAabb))
    return;
  for (;;) {
    if (context.m_node->child(0)) {
      hknpDynamicCompoundShapeTree::NodeContext children[2];
      tree.fetchChildren(context, children);
      const hkBool32 visitLeft = query.processNode(
          query.m_aabb, children[0].m_aabb, query.m_nearMissAabb);
      const hkBool32 visitRight =
          query.m_aabb.overlapsUpdateSmallestNonExtraHitAabb(
              children[1].m_aabb, query.m_nearMissAabb);
      const unsigned childMask = (visitLeft ? 1 : 0) | (visitRight ? 2 : 0);
      switch (childMask) {
      case 0:
        // An empty pair resumes the traversal at the last deferred child.
        goto popNode;
      case 1:
        context = children[0];
        continue;
      case 2:
        context = children[1];
        continue;
      case 3:
        stackInstance.m_stack.expandOne() = children[1].m_index;
        context = children[0];
        continue;
      }
    } else {
      query.processLeaf(context.m_node->child(1));
    }
  popNode:
    if (stackInstance.m_stack.getSize() <= stackBase)
      break;
    const hkUint16 &next = stackInstance.m_stack.back();
    stackInstance.m_stack.popBack();
    tree.setContextFromSlot(context, next);
  }
}
}   // namespace f4m_1415375c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
