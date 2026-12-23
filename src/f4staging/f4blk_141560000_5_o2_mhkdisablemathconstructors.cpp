// src/f4staging/f4blk_141560000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"

// @f4 0x1415656a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415656a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkIntVector DAT_143830df0;

namespace hkcdStaticTree {
struct Codec3Axis {
  hkUint8 m_xyz[3];
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  static __forceinline void unpack(const hkAabb &parent, const Codec3Axis &leftNode,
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
  __forceinline hkBool32 isInternal() const { return m_hiData & 0x80; }
  __forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
  __forceinline int getData() const {
    const hkUint16 &low = m_loData;
    const hkUint8 &high = m_hiData;
    return low | (high << 16);
  }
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
  __forceinline void setSlotFromContext(const NodeContext &context, Slot &slot) const {
    slot = context;
  }
  __forceinline void fetchChildren(const NodeContext &parent, NodeContext *children,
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
  __forceinline void processLeaf(const NodeContext &context, QUERY &query) const {
    query.processLeaf(context);
  }
};

class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
} // namespace hkcdStaticTree

template <typename T> class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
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
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};

struct hknpBody;
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpCollisionQueryDispatcherBase;
extern const unsigned DAT_142dbe8c0[];
namespace hknpCollisionQueryType {
enum Enum { SHAPE_CAST = 2 };
}
struct hknpShapeKeyPath {

  void appendSubKey(uint32_t subKey, int numBits) {
    const int newSize = numBits + m_size;
    m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) |
            (m_key & DAT_142dbe8c0[m_size]);
    m_size += numBits;
  }

  uint32_t getKey() const { return m_key; }
  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hknpShapeQueryInfo(const hknpShapeQueryInfo &other) {
    m_body = other.m_body.val();
    m_rootShape = other.m_rootShape.val();
    m_parentShape = other.m_parentShape.val();
    m_shapeKeyPath = other.m_shapeKeyPath;
    m_shapeToWorld = other.m_shapeToWorld.val();
    m_shapeKeyMask = 0;
    m_shapeIsScaled = other.m_shapeIsScaled.val();
    m_shapeScaleMode = other.m_shapeScaleMode.val();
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
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type, bool swapped,
                                  const FilterInput &a, const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *,
                                         const hknpShape *, hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key, const hknpShape *child,
                      hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
};

struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : hknpCollisionQuery {
  hkPadSpu<const hknpShape *> m_shape;
  hkcdRay m_ray;
  hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
  hkPadSpu<const hknpBody *> m_body;
};
static __forceinline void hkcdRay_setDirection(const hkVector4f &direction,
                                               hkSimdFloat32Parameter fraction,
                                               hkcdRay *ray) {
  hkVector4f directionV;
  directionV.setXYZ_W(direction, fraction);
  directionV.zeroIfTrue(directionV.equalZero());
  hkVector4f invDirection;
  invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
  invDirection.setInt24W(
      int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray->m_direction = directionV;
  ray->m_invDirection = invDirection;
}
namespace hknpShapeType {
enum Enum : int;
}
class hkcdVertex;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  enum ScaleMode { Surface, Vertices };
  enum FlagsEnum { IS_CONVEX = 1 };
  hkFlags<FlagsEnum, hkUint16> m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;

  virtual hknpShapeType::Enum getType() const;
};
template <class T> struct hkRelArray {
  hkUint16 m_size, m_offset;
  const T *begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
  }
};
class hknpConvexShape : public hknpShape {
public:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];

  __forceinline void getTransformToWorld(const hkTransformf &parentToWorld,
                                         hkTransformf &childToWorld) const {
    const hkRotationf rotation = parentToWorld.getRotation();
    for (int i = 3; i >= 0; --i)
      childToWorld.getColumn(i)._setRotatedDir(rotation, getTransform().getColumn(i));
    childToWorld.getTranslation().add(parentToWorld.getTranslation());
  }
  enum Flags { HAS_SCALE = 8, SCALE_SURFACE = 32 };
  unsigned flags() const { return m_transform.getColumn(0).m_quad.m128_u32[3]; }
  bool isEnabled() const { return (static_cast<hkUint8>(flags() >> 6) & 1) != 0; }
  const hkTransformf &getTransform() const { return m_transform; }
  const hkVector4f &getScale() const { return m_scale; }
  const hknpShape *getShape() const { return m_shape.val(); }
  hkUint16 getShapeTag() const { return m_shapeTag; }
};

template <class T> struct hkFreeListArrayElement {
  T m_pod;
};
template <class T, class Handle, int Growth, class Operations> struct hkFreeListArray {
  hkArray<hkFreeListArrayElement<T>> m_elements;
  int m_firstFree;
  const T &operator[](Handle index) const { return m_elements[index.value()].m_pod; }
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    hknpShapeInstanceId;
class hknpCompositeShape : public hknpShape {
public:
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  __declspec(align(
      16)) hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>
      m_instances;
};
class hknpStaticCompoundShape : public hknpCompoundShape {};

extern void FUN_1417bb470(hknpShapeType::Enum shapeType,
                          const hkcdVertex *__restrict vertices, int numVertices,
                          hknpShape::ScaleMode mode, hkVector4f *__restrict scaleInOut,
                          float *__restrict radiusInOut,
                          hkVector4f *__restrict offsetOut);
extern void FUN_141578820(hknpCollisionQueryDispatcherBase const *self,
                          struct hknpCollisionQueryContext *queryContext,
                          struct hknpShapeCastQuery const &query,
                          struct hknpShapeQueryInfo const &queryShapeInfo,
                          class hknpShape const *targetShape,
                          struct hknpQueryFilterData const &targetShapeFilterData,
                          struct hknpShapeQueryInfo const &targetShapeInfo,
                          class hkTransformf const &queryToTarget,
                          bool queryAndTargetSwapped,
                          class hknpCollisionQueryCollector *collector,
                          class hknpCollisionQueryCollector *startCollector);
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
  template <int Mode> struct ShapeCast : Accessor<Mode> {
    hknpCollisionQueryContext *m_queryContext;
    const hknpShapeCastQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpQueryFilterData *m_targetShapeFilterData;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpShapeTagCodec *m_targetShapeTagCodec;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector *m_collector;
    hknpCollisionQueryCollector *m_startCollector;
    __forceinline void processLeaf(int index) const {
      const hknpStaticCompoundShape *compound = this->m_targetShape;
      const hknpShapeInstance &instance =
          compound->m_instances[hknpShapeInstanceId(static_cast<hkInt16>(index))];
      if (!instance.isEnabled())
        return;
      castChild(index, instance);
    }

    __forceinline void castChild(int index, const hknpShapeInstance &instance) const {
      const hknpStaticCompoundShape *compound = this->m_targetShape;
      const hknpShape *shape = instance.getShape();
      hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
      hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
      targetChildShapeKeyPath.appendSubKey(index, compound->m_numShapeKeyBits);
      if (m_queryContext->m_shapeTagCodec) {
        m_targetShapeTagCodec->decode(
            instance.getShapeTag(), hknpCollisionQueryType::SHAPE_CAST,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, compound,
            targetChildShapeKeyPath.getKey(), shape, &targetChildShapeFilterData);
        if (m_query->m_filter) {
          hknpCollisionFilter::FilterInput shapeFilterInputA;
          shapeFilterInputA.m_filterData.m_materialId =
              m_query->m_filterData.m_materialId;
          shapeFilterInputA.m_filterData.m_collisionFilterInfo =
              m_query->m_filterData.m_collisionFilterInfo.val();
          shapeFilterInputA.m_filterData.m_userData =
              m_query->m_filterData.m_userData.val();
          shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
          shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
          shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
          shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
          shapeFilterInputA.m_shape = m_query->m_shape;

          hknpCollisionFilter::FilterInput shapeFilterInputB;
          shapeFilterInputB.m_filterData.m_materialId =
              targetChildShapeFilterData.m_materialId;
          shapeFilterInputB.m_filterData.m_collisionFilterInfo =
              targetChildShapeFilterData.m_collisionFilterInfo.val();
          shapeFilterInputB.m_filterData.m_userData =
              targetChildShapeFilterData.m_userData.val();
          shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
          shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
          shapeFilterInputB.m_parentShape = this->m_targetShape;
          shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.getKey();
          shapeFilterInputB.m_shape = shape;
          if (!m_query->m_filter->isCollisionEnabled(
                  hknpCollisionQueryType::SHAPE_CAST,
                  !m_queryAndTargetSwapped, shapeFilterInputA,
                  shapeFilterInputB))
            return;
        }
      }

      hkTransformf childToWorld;
      instance.getTransformToWorld(*m_targetShapeInfo->m_shapeToWorld, childToWorld);
      hknpShapeCastQuery childQuery = *m_query;
      hkVector4f direction;
      direction._setRotatedInverseDir(instance.getTransform().getRotation(),
                                      m_query->m_ray.m_direction);
      hkcdRay_setDirection(direction, hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                           &childQuery.m_ray);
      childQuery.m_ray.m_origin = hkVector4f::getConstant<HK_QUADREAL_0>();
      hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
      targetChildShapeInfo.m_shapeToWorld = &childToWorld;
      targetChildShapeInfo.m_parentShape = this->m_targetShape;
      targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
      targetChildShapeInfo.m_shapeKeyMask =
          this->m_mask ? this->m_mask->m_instanceMasks[index] : 0;
      targetChildShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;
      const hkVector4f scale = instance.getScale();
      if (!scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(),
                             hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        const unsigned flags = instance.flags();
        targetChildShapeInfo.m_shapeIsScaled = 1;
        targetChildShapeInfo.m_shapeScale = scale;
        hknpShape::ScaleMode mode = (flags & hknpShapeInstance::SCALE_SURFACE)
                                        ? hknpShape::Surface
                                        : hknpShape::Vertices;
        targetChildShapeInfo.m_shapeScaleMode = mode;
        targetChildShapeInfo.m_shapeScaleOffset.setZero();
        if (shape->m_flags.anyIsSet(hknpShape::IS_CONVEX)) {
          const hkRelArray<hkcdVertex> &vertices =
              static_cast<const hknpConvexShape *>(shape)->m_vertices;
          FUN_1417bb470(shape->getType(), vertices.begin(), vertices.m_size, mode,
                        &targetChildShapeInfo.m_shapeScale,
                        &targetChildShapeInfo.m_shapeConvexRadius.ref(),
                        &targetChildShapeInfo.m_shapeScaleOffset);
        }
      }
      hkTransformf queryToChild;
      queryToChild._setMulInverseMul(childToWorld,
                                     *m_queryShapeInfo->m_shapeToWorld.val());
      FUN_141578820(m_queryContext->m_dispatcher, m_queryContext, childQuery,
                    *m_queryShapeInfo, shape, targetChildShapeFilterData,
                    targetChildShapeInfo, queryToChild, m_queryAndTargetSwapped,
                    m_collector, m_startCollector);
    }
  };
};
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>
    CompoundQuery;
template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct BaseWrapper {
    Q &m_query;
  };
  template <class Q> struct AabbCastWrapperExternal : BaseWrapper<Q> {
    hkcdRay m_ray;
    hkVector4f m_halfExtents;
    int m_selectResult;
    template <typename NODE_CONTEXT>
    __forceinline void processLeaf(const NODE_CONTEXT &context) {
      if (this->m_query.isEnabled(context.m_index))
        this->m_query.processLeaf(context.m_node->getData());
    }
    static __forceinline void getInterval(const hkAabb &interval,
                                          hkSimdFloat32Parameter limit,
                                          hkSimdFloat32 &nearTime,
                                          hkSimdFloat32 &farTime) {
      hkVector4f lo, hi;
      lo.setMin(interval.m_min, interval.m_max);
      hi.setMax(interval.m_min, interval.m_max);
      nearTime.setMax(lo.horizontalMax<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
      farTime.setMin(hi.horizontalMin<3>(), limit);
    }
    template <typename NODE_CONTEXT>
    __forceinline hkBool32 processNode(const NODE_CONTEXT &context) const {
      if (!this->m_query.isEnabled(context.m_index))
        return 0;
      const hkAabb &bounds = context.m_aabb;
      hkSimdFloat32 nearTime, farTime;
      const hknpCollisionQueryCollector *collector = this->m_query.m_collector;
      hkAabb interval;
      const hkVector4f intervalExtent = m_halfExtents;
      interval.m_min.setSub(bounds.m_min, intervalExtent);
      interval.m_max.setAdd(bounds.m_max, intervalExtent);
      interval.m_min.sub(m_ray.m_origin);
      interval.m_max.sub(m_ray.m_origin);
      interval.m_min.mul(m_ray.m_invDirection);
      interval.m_max.mul(m_ray.m_invDirection);
      getInterval(interval, collector->m_earlyOutThreshold, nearTime, farTime);
      return nearTime.isLessEqual(farTime);
    }
    template <typename NODE_CONTEXT>
    __forceinline int processChildren(const NODE_CONTEXT *children) {
      hkSimdFloat32 d0, d1, end0, end1;
      hkAabb left, right;
      left.m_min.setSub(children[0].m_aabb.m_min, m_halfExtents);
      left.m_max.setAdd(children[0].m_aabb.m_max, m_halfExtents);
      right.m_min.setSub(children[1].m_aabb.m_min, m_halfExtents);
      right.m_max.setAdd(children[1].m_aabb.m_max, m_halfExtents);
      left.m_min.sub(m_ray.m_origin);
      left.m_max.sub(m_ray.m_origin);
      left.m_min.mul(m_ray.m_invDirection);
      left.m_max.mul(m_ray.m_invDirection);
      const hkSimdFloat32 threshold0 = this->m_query.m_collector->m_earlyOutThreshold;
      getInterval(left, threshold0, d0, end0);
      int mask = d0.isLessEqual(end0)
                     ? (this->m_query.isEnabled(children[0].m_index) ? 1 : 0)
                     : 0;
      right.m_min.sub(m_ray.m_origin);
      right.m_max.sub(m_ray.m_origin);
      right.m_min.mul(m_ray.m_invDirection);
      right.m_max.mul(m_ray.m_invDirection);
      const hkSimdFloat32 threshold1 = this->m_query.m_collector->m_earlyOutThreshold;
      getInterval(right, threshold1, d1, end1);
      mask |= d1.isLessEqual(end1)
                  ? (this->m_query.isEnabled(children[1].m_index) ? 2 : 0)
                  : 0;
      if (mask == 3)
        m_selectResult = d1.isLess(d0) != 0;
      return mask;
    }
    __forceinline int select() const { return m_selectResult; }
  };

  template <typename TREE, typename STACK, typename QUERY>
  static void unary(const TREE &tree, STACK &stackInstance, QUERY &query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE &tree,
                                                                   STACK &stackInstance,
                                                                   QUERY &query) {
  if (!tree.isEmpty()) {
    const int stackBase = stackInstance.m_stack.getSize();
    typename TREE::NodeContext context;
    tree.initializeRootContext(context);
    if (query.processNode(context)) {
      while (true) {
        if (tree.isInternal(context)) {
          typename TREE::NodeContext children[2];
          tree.fetchChildren(context, children);
          const int mask = query.processChildren(children);
          switch (mask) {
          case 0:
            // No child is close enough. Resume with the deferred subtree.
            goto popNode;
          case 1:
            context = children[0];
            continue;
          case 2:
            context = children[1];
            continue;
          case 3: {
            const int first = query.select();
            tree.setSlotFromContext(children[1 - first], stackInstance.push());
            context = children[first];
            continue;
          }
          }
        } else {
          tree.processLeaf(context, query);
        }
      popNode:
        if (stackInstance.m_stack.getSize() <= stackBase) {
          break;
        }
        tree.setContextFromSlot(stackInstance.pop(), context);
      }
    }
  }
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, hknpStaticCompoundShapeTree::Slot> QueryStack;
typedef TreeQueries::AabbCastWrapperExternal<CompoundQuery> CastWrapper;

// src: PC_PDB_2019 0x1415656a0
template void TreeQueries::unary<hknpStaticCompoundShapeTree, QueryStack, CastWrapper>(
    const hknpStaticCompoundShapeTree &, QueryStack &, CastWrapper &);
}   // namespace f4m_1415656a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
