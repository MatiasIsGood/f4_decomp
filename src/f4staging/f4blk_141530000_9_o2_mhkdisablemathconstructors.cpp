// src/f4staging/f4blk_141530000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"

// @f4 0x141539b90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141539b90 {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[], DAT_142dbd950[];
class hkMonitorStream {
public:
  struct Command {
    const char *m_commandAndMonitor;
  };
  struct TimerCommand : Command {
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  hkBool m_isBufferAllocatedOnTheHeap;

  void timer(const char *name) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *entry = reinterpret_cast<TimerCommand *>(m_end);
      entry->m_commandAndMonitor = name;
      entry->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(entry + 1);
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
};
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

struct hknpBody;
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const struct hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpCollisionQueryDispatcherBase;
extern const unsigned DAT_142dbe8c0[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  void appendSubKey(uint32_t subKey, unsigned char numBits) {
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
    void init() {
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
  const hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
};

struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct hknpScaledRayCastCollector : hknpCollisionQueryCollector {
  hkVector4f m_scale, m_invScale;
  const hkTransformf *m_shapeToWorld;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void init(hknpCollisionQueryCollector *collector,
                          const hkVector4f &scale, const hkVector4f &invScale,
                          const hkTransformf &childToWorld) {
    m_collector = collector;
    m_scale = scale;
    m_invScale = invScale;
    m_shapeToWorld = &childToWorld;
    m_hints = collector->m_hints;
    m_earlyOutThreshold = collector->m_earlyOutThreshold;
  }
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
static __forceinline void hkcdRay_setDirection(const hkVector4f &direction,
                                               hkSimdFloat32Parameter fraction,
                                               hkcdRay *ray) {
  hkVector4f directionV;
  directionV.setXYZ_W(direction, fraction);
  hkVector4f zero;
  zero.setZero();
  directionV.zeroIfTrue(zero.equal(directionV));
  // Refine the reciprocal once and saturate zero lanes before packing the sign
  // bits.
  const hkQuadFloat32 estimate = _mm_rcp_ps(directionV.m_quad);
  const hkQuadFloat32 error = _mm_sub_ps(
      _mm_castsi128_ps(_mm_load_si128(
          reinterpret_cast<const __m128i *>(hkMath::hkSse_floatTwo))),
      _mm_mul_ps(directionV.m_quad, estimate));
  const hkQuadFloat32 reciprocal = _mm_mul_ps(error, estimate);
  const hkQuadFloat32 isZero = _mm_cmpeq_ps(zero.m_quad, directionV.m_quad);
  const __m128i sign = _mm_slli_epi32(
      _mm_srli_epi32(_mm_castps_si128(directionV.m_quad), 31), 31);
  const __m128 huge =
      _mm_xor_ps(_mm_set1_ps(3.40282e38f), _mm_castsi128_ps(sign));
  hkVector4f invDirection;
  invDirection.m_quad =
      _mm_or_ps(_mm_and_ps(isZero, huge), _mm_andnot_ps(isZero, reciprocal));
  invDirection.setInt24W(
      int(directionV.greaterEqualZero()
              .getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray->m_direction = directionV;
  ray->m_invDirection = invDirection;
}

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
                           const hknpRayCastQuery &,
                           const struct hknpQueryFilterData &,
                           const struct hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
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
      childToWorld.getColumn(i)._setRotatedDir(rotation,
                                               getTransform().getColumn(i));
    childToWorld.getTranslation().add(parentToWorld.getTranslation());
  }
  enum Flags { HAS_SCALE = 8, SCALE_SURFACE = 32 };
  unsigned flags() const { return m_transform.getColumn(0).m_quad.m128_u32[3]; }
  bool isEnabled() const {
    return (static_cast<hkUint8>(flags() >> 6) & 1) != 0;
  }
  const hkTransformf &getTransform() const { return m_transform; }
  const hkVector4f &getScale() const { return m_scale; }
  const hknpShape *getShape() const { return m_shape.val(); }
  hkUint16 getShapeTag() const { return m_shapeTag; }
};

template <class T> struct hkFreeListArrayElement {
  T m_pod;
};
template <class T, class Handle, int Growth, class Operations>
struct hkFreeListArray {
  hkArray<hkFreeListArrayElement<T>> m_elements;
  int m_firstFree;
  const T &operator[](Handle index) const {
    return m_elements[index.value()].m_pod;
  }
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
  __declspec(align(16))
  hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>
      m_instances;
};
class hknpDynamicCompoundShape : public hknpCompoundShape {};
struct hknpCompoundShapeInternalsKeyMask;
struct hknpDynamicCompoundShapeInternals;
template <class Internals> class hknpCompoundShapeInternals {
public:
  template <int Mode> struct Accessor {
    const hknpDynamicCompoundShape *m_targetShape;
    const hknpCompoundShapeInternalsKeyMask *m_mask;
  };
  template <int Mode> struct RayCast : Accessor<Mode> {
    hknpCollisionQueryContext *m_queryContext;
    const hknpRayCastQuery *m_query;
    const hknpShapeTagCodec *m_targetShapeTagCodec;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpQueryFilterData *m_targetShapeFilterData;
    hknpCollisionQueryCollector *m_collector;
    hknpScaledRayCastCollector m_scaledCollector;

    __forceinline void processLeaf(unsigned index) {
      const hknpDynamicCompoundShape *compound = this->m_targetShape;
      const hknpShapeInstance &instance =
          compound
              ->m_instances[hknpShapeInstanceId(static_cast<hkInt16>(index))];
      if (!instance.isEnabled())
        return;
      castChild(index, instance);
    }
    __forceinline void castChild(unsigned index,
                                 const hknpShapeInstance &instance) {
      const hknpDynamicCompoundShape *compound = this->m_targetShape;
      const hknpShape *shape = instance.getShape();
      hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
      const hkUint8 bits = compound->m_numShapeKeyBits;
      hknpShapeKeyPath targetChildShapeKeyPath =
          m_targetShapeInfo->m_shapeKeyPath;
      targetChildShapeKeyPath.appendSubKey(index, bits);
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      if (m_queryContext->m_shapeTagCodec) {
        m_targetShapeTagCodec->decode(
            instance.getShapeTag(), hknpCollisionQueryType::RAY_CAST,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, compound,
            targetChildShapeKeyPath.getKey(), shape,
            &targetChildShapeFilterData);
        const hknpCollisionFilter *filter = m_query->m_filter;
        if (filter) {
          shapeFilterInputA.init();
          shapeFilterInputA.m_filterData.m_materialId =
              m_query->m_filterData.m_materialId;
          shapeFilterInputA.m_filterData.m_collisionFilterInfo =
              m_query->m_filterData.m_collisionFilterInfo.val();
          shapeFilterInputA.m_filterData.m_userData =
              m_query->m_filterData.m_userData.val();
          shapeFilterInputA.m_body = 0;
          shapeFilterInputA.m_rootShape = 0;
          shapeFilterInputA.m_parentShape = 0;
          shapeFilterInputA.m_shapeKey = ~0u;
          shapeFilterInputA.m_shape = 0;

          shapeFilterInputB.init();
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
          if (!filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST,
                                          true, shapeFilterInputA,
                                          shapeFilterInputB))
            return;
        }
      }

      {
        const hkVector4f scale = instance.getScale();
        hkVector4f invScale;
        invScale.setReciprocal(scale);
        hkTransformf childToWorld;
        instance.getTransformToWorld(*m_targetShapeInfo->m_shapeToWorld,
                                     childToWorld);
        hknpRayCastQuery childQuery = *m_query;
        hkVector4f origin, direction;
        origin._setTransformedInversePos(instance.getTransform(),
                                         m_query->m_ray.m_origin);
        origin.mul(invScale);
        direction._setRotatedInverseDir(instance.getTransform().getRotation(),
                                        m_query->m_ray.m_direction);
        direction.mul(invScale);
        hkcdRay_setDirection(direction, m_collector->m_earlyOutThreshold,
                             &childQuery.m_ray);
        childQuery.m_ray.m_origin = origin;

        hkTransformf identity;
        identity.getColumn(0) = hkVector4f::getConstant<HK_QUADREAL_1000>();
        identity.getColumn(1) = hkVector4f::getConstant<HK_QUADREAL_0100>();
        identity.getColumn(2) = hkVector4f::getConstant<HK_QUADREAL_0010>();
        identity.getColumn(3) = hkVector4f::getConstant<HK_QUADREAL_0001>();
        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_shapeKeyMask = 0;
        targetChildShapeInfo.m_shapeToWorld = &identity;
        targetChildShapeInfo.m_parentShape = this->m_targetShape;
        targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
        m_scaledCollector.init(m_collector, scale, invScale, childToWorld);
        shape->castRayImpl(m_queryContext, childQuery,
                           targetChildShapeFilterData, targetChildShapeInfo,
                           &m_scaledCollector);
      }
    }
  };
};
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<
    0>
    CompoundQuery;
namespace hkcdDynamicTree {
struct Codec32 {
  hkAabb m_aabb;
  hkAabb bounds() const {
    hkVector4f upper;
    upper.setXYZ_0(m_aabb.m_max);
    return hkAabb(m_aabb.m_min, upper);
  }
  hkUint16 child(int side) const {
    return m_aabb.m_max.m_quad.m128_u16[6 + side];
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
    bool isLeaf() const { return !m_node->child(0); }
    unsigned getLeafData() const { return m_node->child(1); }
  };
  bool isEmpty() const { return !m_root; }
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
  int getSize() const { return m_stack.getSize(); }
  const Slot &pop() {
    const Slot &slot = m_stack.back();
    m_stack.popBack();
    return slot;
  }
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct BaseWrapper {
    Q &m_query;
  };
  template <class Q> struct VisibilityWrapper : BaseWrapper<Q> {
    hkcdRay m_ray;
    bool m_visible;
    __forceinline void
    processLeaf(const hknpDynamicCompoundShapeTree::NodeContext &context) {
      if (!m_visible)
        return;
      Q &query = this->m_query;
      hkMonitorStream &stream = hkMonitorStream::getInstance();
      stream.timer(DAT_142dbd950);
      query.processLeaf(context.getLeafData());
      const hkUint8 visible = !query.m_collector->hasHit();
      stream.timer(DAT_142c630d0);
      m_visible = visible;
    }

    __forceinline hkBool32 processRoot(const hkAabb &box) const {
      hkBool32 result;
      if (m_visible) {
        hkSimdFloat32 nearTime, farTime;
        const Q &query = this->m_query;
        hkAabb interval;
        interval.m_min.setSub(box.m_min, m_ray.m_origin);
        interval.m_max.setSub(box.m_max, m_ray.m_origin);
        interval.m_min.mul(m_ray.m_invDirection);
        interval.m_max.mul(m_ray.m_invDirection);
        const hkSimdFloat32 limit = query.m_collector->m_earlyOutThreshold;
        hkVector4f lo, hi;
        lo.setMin(interval.m_min, interval.m_max);
        hi.setMax(interval.m_min, interval.m_max);
        nearTime.setMax(lo.horizontalMax<3>(),
                        hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        farTime.setMin(hi.horizontalMin<3>(), limit);
        result = nearTime.isLessEqual(farTime);
      } else
        result = 0;
      return result;
    }
    __forceinline hkBool32 processNode(const hkAabb &box) const {
      hkBool32 result;
      if (m_visible) {
        hkSimdFloat32 nearTime, farTime;
        const Q &query = this->m_query;
        hkAabb interval, delta;
        delta.m_min.setSub(box.m_min, m_ray.m_origin);
        delta.m_max.setSub(box.m_max, m_ray.m_origin);
        interval.m_min.setMul(m_ray.m_invDirection, delta.m_min);
        interval.m_max.setMul(m_ray.m_invDirection, delta.m_max);
        const hkSimdFloat32 limit = query.m_collector->m_earlyOutThreshold;
        hkVector4f lo, hi;
        lo.setMin(interval.m_min, interval.m_max);
        hi.setMax(interval.m_min, interval.m_max);
        nearTime.setMax(lo.horizontalMax<3>(),
                        hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        farTime.setMin(hi.horizontalMin<3>(), limit);
        result = nearTime.isLessEqual(farTime);
      } else
        result = 0;
      return result;
    }
    __forceinline int processNode(const hkAabb &left, const hkAabb &right) {
      const hkBool32 visitLeft = processNode(left);
      const hkBool32 visitRight = processNode(right);
      return (visitLeft ? 1 : 0) | (visitRight ? 2 : 0);
    }
  };
  template <class Tree, class Stack, class Query>
  static void unary(const Tree &, Stack &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkUint16> QueryStack;

typedef TreeQueries::VisibilityWrapper<CompoundQuery> VisibilityQuery;

// src: PC_PDB_2019 0x141539b90
template <>
template <>
void TreeQueries::unary<hknpDynamicCompoundShapeTree, QueryStack,
                        VisibilityQuery>(
    const hknpDynamicCompoundShapeTree &tree, QueryStack &stackInstance,
    VisibilityQuery &query) {
  if (tree.isEmpty())
    return;
  hknpDynamicCompoundShapeTree::NodeContext context;
  tree.setContextFromSlot(context, tree.m_root);
  const int stackBase = stackInstance.getSize();
  if (!query.processRoot(context.m_aabb))
    return;
  for (;;) {
    if (!context.isLeaf()) {
      hknpDynamicCompoundShapeTree::NodeContext children[2];
      tree.fetchChildren(context, children);
      int mask = query.processNode(children[0].m_aabb, children[1].m_aabb);
      switch (mask) {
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
      query.processLeaf(context);
    }
  popNode:
    if (stackInstance.getSize() <= stackBase)
      break;
    tree.setContextFromSlot(context, stackInstance.pop());
  }
}
}   // namespace f4m_141539b90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
