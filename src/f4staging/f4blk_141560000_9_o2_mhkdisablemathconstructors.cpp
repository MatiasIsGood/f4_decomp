// src/f4staging/f4blk_141560000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1415697b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1415697b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

extern const hkIntVector DAT_143830df0;

namespace hkcdStaticTree {
struct Codec3Axis {
  hkUint8 m_xyz[3];
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  static __forceinline void unpack(const hkAabb &parent,
                                   const Codec3Axis &leftNode,
                                   const Codec3Axis &rightNode, hkAabb &leftOut,
                                   hkAabb &rightOut) {
    hkVector4f scale;
    scale.setSub(parent.m_max, parent.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

    const hkIntVector &mask = DAT_143830df0;

    hkIntVector v0;
    v0.loadNotAligned<1>((const hkUint32 *)leftNode.m_xyz);
    v0.setSplit8To32(v0);
    hkIntVector hi0;
    hi0.setShiftRight32<4>(v0);
    hkIntVector lo0;
    lo0.setAnd(v0, mask);

    hkIntVector v1;
    v1.loadNotAligned<1>((const hkUint32 *)rightNode.m_xyz);
    v1.setSplit8To32(v1);
    hkIntVector hi1;
    hi1.setShiftRight32<4>(v1);
    hkIntVector lo1;
    lo1.setAnd(v1, mask);

    hkVector4f fLo0, fHi0, fLo1, fHi1;
    hi0.convertS32ToF32(fHi0);
    lo0.convertS32ToF32(fLo0);
    hi1.convertS32ToF32(fHi1);
    lo1.convertS32ToF32(fLo1);

    fLo0.mul(fLo0);
    fHi0.mul(fHi0);
    fLo1.mul(fLo1);
    fHi1.mul(fHi1);
    leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
    leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
    rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
    rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
  }
};

struct Codec3Axis6 : Codec3Axis {
  hkUint8 m_hiData;
  hkUint16 m_loData;
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  __forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
  __forceinline int getDelta() const {
    return m_loData | ((m_hiData & 0x7F) << 16);
  }
  __forceinline int getData() const { return m_loData | (m_hiData << 16); }
};

template <typename CODEC> struct DynamicStorage {
  typedef CODEC Codec;
  typedef int Handle;
  hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
  __forceinline int getNumNodes() const { return m_nodes.getSize(); }
  __forceinline const CODEC *getNode(int i, bool prefetch = true) const {
    (void)prefetch;
    return &m_nodes[i];
  }
};

class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

template <typename STORAGE> class Tree : public STORAGE {
public:
  typedef typename STORAGE::Codec Codec;
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    hkPadSpu<int> m_index;
  };
  struct NodeContext : Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    const Codec *m_node;
  };
  hkAabb m_domain;
  __forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
  __forceinline void initializeRootContext(NodeContext &context,
                                           bool prefetch = true) const {
    context.m_aabb = m_domain;
    context.m_node = this->getNode(0, prefetch);
    context.m_index = 0;
  }
  __forceinline hkBool32 isInternal(const NodeContext &context) const {
    return context.m_node->isInternal();
  }
  __forceinline void setContextFromSlot(const Slot &slot, NodeContext &context,
                                        bool prefetch = true) const {
    context.m_aabb = slot.m_aabb;
    context.m_index = slot.m_index;
    context.m_node = this->getNode(slot.m_index, prefetch);
  }
  __forceinline void setSlotFromContext(const NodeContext &context,
                                        Slot &slot) const {
    slot = context;
  }
  __forceinline void fetchChildren(const NodeContext &parent,
                                   NodeContext *children,
                                   bool prefetch = true) const {
    const int leftIdx = (int)parent.m_index + 1;
    const int rightIdx = (int)parent.m_index + parent.m_node->getDelta() * 2;
    children[0].m_index = leftIdx;
    children[1].m_index = rightIdx;
    const Codec *left = this->getNode(leftIdx, prefetch);
    const Codec *right = this->getNode(rightIdx, prefetch);
    children[0].m_node = left;
    children[1].m_node = right;
    Codec3Axis::unpack(parent.m_aabb, *left, *right, children[0].m_aabb,
                       children[1].m_aabb);
  }
  template <typename QUERY>
  __forceinline void processLeaf(const NodeContext &context,
                                 QUERY &query) const {
    query.processLeaf(context);
  }
};

class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
} // namespace hkcdStaticTree

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
  T *m_localMemory;
  int m_initialCapacity;
};

struct hkcdTreeQueriesStacks {
  template <int N, typename T> struct Dynamic {
    __forceinline T &push() { return m_stack.expandOne(); }
    __forceinline const T &pop() {
      const int s = m_stack.getSize() - 1;
      const T &top = *(m_stack.begin() + s);
      m_stack.popBack();
      return top;
    }
    hkLocalArray<T> m_stack;
  };
};

struct hknpStaticCompoundShapeTree : hkcdStaticTree::DefaultTreeStorage6 {};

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
class hknpShapeInstance {
public:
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
class hknpStaticCompoundShape : public hknpCompoundShape {};
struct hknpShapeKeyMask : public hkBaseObject {};
struct hknpCompoundShapeInternalsKeyMask : hknpShapeKeyMask {
  const hknpCompoundShape *m_shape;
  hkArray<hknpShapeKeyMask *> m_instanceMasks;
  hkArray<unsigned> m_filter;
  __forceinline hkBool32 isEnabled(int index) const {
    return ((m_filter[index / 32] >> (index % 32)) & 1);
  }
};
class hknpStaticCompoundShapeInternals;
template <class Internals> class hknpCompoundShapeInternals {
public:
  template <int Mode> struct Accessor {
    const hknpStaticCompoundShape *m_targetShape;
    const hknpCompoundShapeInternalsKeyMask *m_mask;
    __forceinline hkBool32 isEnabled(int index) const {
      return !m_mask || m_mask->isEnabled(index);
    }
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
  hkVector4f localCenter;
  localCenter._setTransformedInversePos(transform, center);
  negative.add(localCenter);
  radius.add(localCenter);
  out.m_max = radius;
  out.m_min = negative;
}
} // namespace hkAabbUtil
template <class Collector>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(
    const hknpCompoundShape *compound, const hknpShape *model,
    int instanceIndex, const hknpShapeInstance &instanceValue,
    const hknpShapeKeyMask *mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData *output,
    Collector *collector) {
  hknpQueryFilterData targetChildShapeFilterData =
      *output->m_targetShapeFilterData;
  hknpShapeKeyPath targetChildShapeKeyPath =
      output->m_targetShapeInfo->m_shapeKeyPath;
  targetChildShapeKeyPath.appendSubKey(instanceIndex,
                                       compound->m_numShapeKeyBits);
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
  }
}

template <template <int, typename> class STACK_TYPE, int N_SIZE,
          int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries {
  template <typename QUERY> struct BaseWrapper {
    QUERY &m_query;
    __forceinline BaseWrapper(QUERY &q) : m_query(q) {}
  };

  template <typename QUERY>
  struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY> {
    hkAabb m_aabb;
    template <typename NODE_CONTEXT>
    __forceinline hkBool32 processNode(const NODE_CONTEXT &context) const {
      if (!this->m_query.isEnabled(context.m_index))
        return 0;
      const hkAabb &bounds = context.m_aabb;
      hkVector4Comparison below = m_aabb.m_min.lessEqual(bounds.m_max);
      hkVector4Comparison above = bounds.m_min.lessEqual(m_aabb.m_max);
      hkVector4Comparison overlap;
      overlap.setAnd(below, above);
      return overlap.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }
    template <typename NODE_CONTEXT>
    __forceinline void processLeaf(const NODE_CONTEXT &context) {
      const unsigned index = context.m_node->getData();
      const hknpStaticCompoundShape *target = this->m_query.m_targetShape;
      const hknpShapeInstance &instance =
          target->m_instances[static_cast<hkInt16>(index)];
      if (static_cast<hkUint8>(instance.flags() >> 6) & 1) {
        const hknpShape *model = instance.m_shape.val();
        const hknpShapeKeyMask *mask =
            this->m_query.m_mask ? this->m_query.m_mask->m_instanceMasks[index]
                                 : 0;
        hknpCompoundShapeAabbOverlapsProcessInstance(
            target, model, index, instance, mask, &this->m_query.m_data,
            this->m_query.m_collector);
      }
    }
    template <typename NODE_CONTEXT>
    __forceinline hkUint32 processChildren(const NODE_CONTEXT *children) const {
      return (processNode(children[0]) ? 1 : 0) |
             (processNode(children[1]) ? 2 : 0);
    }
    __forceinline int select() const { return 0; }
  };

  template <typename TREE, typename STACK, typename QUERY>
  static void unary(const TREE &tree, STACK &stackInstance, QUERY &query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE,
          int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(
    const TREE &tree, STACK &stackInstance, QUERY &query) {
  if (!tree.isEmpty()) {
    const int stackBase = stackInstance.m_stack.getSize();
    typename TREE::NodeContext context;
    tree.initializeRootContext(context);
    if (query.processNode(context)) {
      while (true) {
        if (tree.isInternal(context)) {
          typename TREE::NodeContext children[2];
          tree.fetchChildren(context, children);
          const hkUint32 mask = query.processChildren(children);
          if (mask) {
            switch (mask) {
            case 1:
              context = children[0];
              continue;
            case 2:
              context = children[1];
              continue;
            case 3: {
              const int order = query.select();
              tree.setSlotFromContext(children[1 - order],
                                      stackInstance.push());
              context = children[order];
              continue;
            }
            default:
              break;
            }
          }
        } else {
          tree.processLeaf(context, query);
        }
        if (stackInstance.m_stack.getSize() <= stackBase) {
          break;
        }
        tree.setContextFromSlot(stackInstance.pop(), context);
      }
    }
  }
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, hknpStaticCompoundShapeTree::Slot>
    QueryStack;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::
    AabbOverlaps<1, hknpCollisionQueryCollector>
        CompoundQuery;
typedef TreeQueries::AabbOverlapsNoEarlyExitWrapper<CompoundQuery> OverlapQuery;

// src: PC_PDB_2019 0x1415697b0
template void
TreeQueries::unary<hknpStaticCompoundShapeTree, QueryStack, OverlapQuery>(
    const hknpStaticCompoundShapeTree &, QueryStack &, OverlapQuery &);
}   // namespace f4m_1415697b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
