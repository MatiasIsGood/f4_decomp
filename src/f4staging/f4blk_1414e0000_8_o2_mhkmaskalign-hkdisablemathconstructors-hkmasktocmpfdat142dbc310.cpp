// src/f4staging/f4blk_1414e0000_8_o2_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142dbc310.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dbc310
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414e8520
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414e8520 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142dbc310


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
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void *m_properties;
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
    virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
    virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                  unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                             const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                             class hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                                const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                                hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                               const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                               const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                               hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
  public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo &);
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

struct hknpQueryAabbNmpUtil {
    static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child, hkAabb *nmp);
    template <int Mode>
    static __forceinline unsigned overlaps(const hkAabb &query, const hkAabb &child, hkAabb *nmp) {
        if (Mode)
            return checkOverlapWithNmp(query, child, nmp);
        hkVector4fComparison upper = child.m_min.lessEqual(query.m_max);
        hkVector4fComparison lower = query.m_min.lessEqual(child.m_max);
        hkVector4fComparison mask;
        mask.setAnd(lower, upper);
        return mask.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};

template <int Mode>
__forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                                           const hkAabb &aabb, const hkVector4f &minY, const hkVector4f &maxY,
                                           int x, int z, int nextlevel, const hkAabb &intAabb,
                                           hkAabb *nmpInOut) {
    --stackSize;
    hkVector4f center;
    const hkVector4f lower = aabb.m_min;
    const hkVector4f upper = aabb.m_max;
    aabb.getCenter(center);
    hkVector4fComparison masks[4];
    hkAabb aabb0, aabb1, aabb2, aabb3;
    masks[3].set(hkVector4ComparisonMask::MASK_Z);
    masks[2].set(hkVector4ComparisonMask::MASK_XZ);
    masks[1].set(hkVector4ComparisonMask::MASK_X);
    masks[0].set(hkVector4ComparisonMask::MASK_NONE);
    aabb0.m_min.setSelect(masks[0], center, lower);
    aabb0.m_max.setSelect(masks[0], upper, center);
    aabb0.m_min.setComponent<1>(minY.getComponent<0>());
    aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
    aabb1.m_min.setSelect(masks[1], center, lower);
    aabb1.m_max.setSelect(masks[1], upper, center);
    aabb1.m_min.setComponent<1>(minY.getComponent<1>());
    aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
    aabb2.m_min.setSelect(masks[2], center, lower);
    aabb2.m_max.setSelect(masks[2], upper, center);
    aabb2.m_min.setComponent<1>(minY.getComponent<2>());
    aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
    aabb3.m_min.setSelect(masks[3], center, lower);
    aabb3.m_max.setSelect(masks[3], upper, center);
    aabb3.m_min.setComponent<1>(minY.getComponent<3>());
    aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb0;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb1;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb2;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb3;
    }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
template <int Mode, int Cache> struct QuadTreeWalker {
    __forceinline QuadTreeWalkerStackElement *getNextLeafAabb(const hkAabb &queryAabb, hkAabb *nmp);
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape *m_shape;
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_flip;
    } m_quad;
    struct QuadCollector {
        const hknpHeightFieldShape *shape;
        QuadInfo quad;
        inline const QuadInfo &get(int x, int z) {
            shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
            return quad;
        }
    } m_collector;
};

template <>
__forceinline QuadTreeWalkerStackElement *QuadTreeWalker<0, 0>::getNextLeafAabb(const hkAabb &queryAabb,
                                                                                hkAabb *nmp) {
    while (m_stackSize) {
        const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
        if (!node.m_level) {
            if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
                const QuadTreeWalkerStackElement &leaf = (m_stack + m_stackSize)[-1];
                const QuadInfo &quad = m_collector.get(leaf.m_x, leaf.m_z);
                m_quad = quad;
                return &m_stack[--m_stackSize];
            }
            --m_stackSize;
            continue;
        }
        hkVector4f maxY, minY;
        minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
        maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
        const QuadTreeWalkerStackElement &current = (m_stack + m_stackSize)[-1];
        if (current.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
            m_shape->getMinMax(current.m_level - 1, current.m_x, current.m_z, &minY, &maxY);
        const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
        hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(
            m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
            parent.m_level - 1, queryAabb, nmp);
    }
    return 0;
}

extern void FUN_1414f8b20(QuadTreeWalker<0, 0> *, const hknpHeightFieldShape *, const hkVector4f &,
                          const hkVector4f &);

// src: REASONED height bounds for a height field cell
void FUN_1414e8520(const hknpHeightFieldShape *shape, int x, int z, int level, int gridSize,
                   hkSimdFloat32 &minHeight, hkSimdFloat32 &maxHeight) {
    QuadTreeWalker<0, 0> walker;
    {
        hkVector4f extent;
        extent.set(float(shape->m_intSizeX), 0.f, float(shape->m_intSizeZ), 0.f);
        FUN_1414f8b20(&walker, shape, hkVector4f::getConstant<HK_QUADREAL_0>(), extent);
    }
    if (level >= 0) {
        walker.m_stack[walker.m_stackSize - 1].m_x = x;
        walker.m_stack[walker.m_stackSize - 1].m_z = z;
        walker.m_stack[walker.m_stackSize - 1].m_level = level;
        walker.m_stack[walker.m_stackSize - 1].m_aabb.m_min.set(x * float(gridSize), 0.f, z * float(gridSize),
                                                                0.f);
        walker.m_stack[walker.m_stackSize - 1].m_aabb.m_max.set((x + 1) * float(gridSize), 1.f,
                                                                (z + 1) * float(gridSize), 0.f);
    }
    minHeight = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    maxHeight = -hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkAabb query;
    query.setFull();
    while (walker.getNextLeafAabb(query, 0)) {
        const hkVector4f &heights = walker.m_quad.m_heights;
        minHeight.setMin(minHeight, heights.horizontalMin<4>());
        maxHeight.setMax(maxHeight, heights.horizontalMax<4>());
    }
}
}   // namespace f4m_1414e8520
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414e8c50
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414e8c50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142dbc310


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
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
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
  virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                unsigned int, hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                              const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
  virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape {
public:
  hkAabb m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
  int m_numBitsX, m_numBitsZ;
  char m_minMaxTree[48];
  int m_minMaxTreeCoarseness;
  hkBool m_includeShapeKeyInSdfContacts;
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask;
  mask.m_mask =
      _mm_cmplt_ps(_mm_shuffle_ps(left.m_quad, left.m_quad, 0), _mm_shuffle_ps(right.m_quad, right.m_quad, 0));
  hkVector4f hi;
  hi.m_quad = _mm_or_ps(_mm_and_ps(mask.m_mask, right.m_quad), _mm_andnot_ps(mask.m_mask, left.m_quad));
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a = hi;
  b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
static __forceinline void
descendQuadTreeWithClosestPoint(QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
                                const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
                                const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
                                const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
                                const hkTransformf &heightfieldToWorld) {
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  aabb.getCenter(center);
  const hkVector4f scale = intToFloatScale;
  for (int i = 0; i < 4; ++i) {
    hkVector4f childMin, childMax;
    childMin.setSelect(mask[i], center, aabb.m_min);
    childMax.setSelect(mask[i], aabb.m_max, center);
    childMin.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_min = childMin;
    childMax.setComponent<1>(maxY.getComponent(i));
    subAabb[i].m_max = childMax;
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, scale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, scale);
    scaledAabb.m_min.sub(cvxHalfExtent);
    hkVector4f upper;
    upper.m_quad = _mm_add_ps(cvxHalfExtent.m_quad, scaledAabb.m_max.m_quad);
    hkVector4f nearest;
    nearest.setMin(upper, cvxCenter);
    nearest.setMax(scaledAabb.m_min, nearest);
    nearest.sub(cvxCenter);
    distSquared[i].setAll(nearest.lengthSquared<3>());
    distSquared[i].setInt24W(i);
  }
  // Push the nearest child last so the next pop visits it first.
  sortByX(distSquared);
  for (int i = 0; i < 4; ++i) {
    hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
    if (distSq > maxSquaredDist)
      continue;
    int index = distSquared[i].getInt16W();
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
namespace {
template <int Mode, int Cache> struct QuadTreeWalker {
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA, const hkVector4f &posB);
  QuadTreeWalkerStackElement m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  struct QuadInfo {
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
  } m_quad;
  struct QuadCollector {
    const hknpHeightFieldShape *shape;
    QuadInfo quad;
    inline void get(int x, int z) {
      shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
    }
  } m_collector;
  enum NodeType { Outside, Internal, Leaf };
  __forceinline NodeType classify(const QuadTreeWalkerStackElement &node) {
    if (node.m_level == 0) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        m_collector.get(node.m_x, node.m_z);
        m_quad.m_heights = m_collector.quad.m_heights;
        m_quad.m_shapeTag = m_collector.quad.m_shapeTag;
        m_quad.m_flip = m_collector.quad.m_flip;
        return Leaf;
      } else {
        return Outside;
      }
    }
    return Internal;
  }

  __forceinline bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f &intToFloatScale,
                                                             const hkTransformf &heightfieldToWorld,
                                                             int minLevel, const hkVector4f &center,
                                                             const hkVector4f &halfExtent,
                                                             const hkSimdFloat32 &maxSquaredDist,
                                                             hkSimdFloat32 &distanceOut) {
    hkSimdFloat32 best = maxSquaredDist;
    bool found = false;
    while (m_stackSize) {
      const QuadTreeWalkerStackElement &node = m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1];
      const QuadTreeWalker::NodeType type = classify(node);
      if (type == QuadTreeWalker::Leaf || node.m_level <= minLevel) {
        hkAabb box = (m_stack + m_stackSize)[-1].m_aabb;
        if (type == QuadTreeWalker::Leaf) {
          box.m_min.setComponent<1>(m_quad.m_heights.horizontalMin<4>());
          box.m_max.setComponent<1>(m_quad.m_heights.horizontalMax<4>());
        }

        box.m_min.mul(intToFloatScale);
        box.m_max.mul(intToFloatScale);
        hkAabb world;
        if (Mode)
          hkAabbUtil::calcAabb(heightfieldToWorld, box, world);
        const hkAabb &chosen = Mode ? world : box;
        hkAabb expanded;
        expanded.m_min.setSub(chosen.m_min, halfExtent);
        expanded.m_max.setAdd(halfExtent, chosen.m_max);
        hkVector4f nearest;
        nearest.m_quad = _mm_min_ps(expanded.m_max.m_quad, center.m_quad);
        nearest.m_quad = _mm_max_ps(expanded.m_min.m_quad, nearest.m_quad);
        nearest.m_quad = _mm_sub_ps(nearest.m_quad, center.m_quad);
        hkSimdFloat32 distance = nearest.lengthSquared<3>();
        if (distance < best) {
          best = distance;
          found = true;
          if (distance.isLessEqualZero())
            break;
        }
        --m_stackSize;
      } else if (type == QuadTreeWalker::Outside) {
        --m_stackSize;
      } else {
        hkVector4f maxY, minY;
        minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
        maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
        if (node.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
          m_shape->getMinMax(node.m_level - 1, m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_x,
                             m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_z, &minY, &maxY);
        const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
        hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<Mode>(
            m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
            parent.m_level - 1, best, halfExtent, center, intToFloatScale, heightfieldToWorld);
      }
    }
    distanceOut = best;
    return found;
  }
};

} // namespace
// src: REASONED height-field distance estimate with an identity transform
unsigned FUN_1414e8c50(const hknpHeightFieldShape *shape, const hkTransformf &heightfieldToWorld,
                       const hkAabb &bounds, int minLevel, const hkVector4f &center,
                       const hkVector4f &halfExtent, const hkSimdFloat32 &maxSquaredDist,
                       hkSimdFloat32 *distanceOut) {
  QuadTreeWalker<0, 0> walker(shape, bounds.m_min, bounds.m_max);
  return walker.calcClosestDistanceSquaredLowerEstimate(shape->m_intToFloatScale, heightfieldToWorld, minLevel,
                                                        center, halfExtent, maxSquaredDist, *distanceOut);
}
}   // namespace f4m_1414e8c50
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
