// src/f4staging/f4blk_141d90000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"

// @f4 0x141d9ab20
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141d9ab20 {
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
  void setOriginDirection(const hkVector4f &start, const hkVector4f &direction,
                          const hkSimdFloat32 &fraction) {
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.m_quad =
        _mm_andnot_ps(_mm_cmpeq_ps(_mm_setzero_ps(), dir.m_quad), dir.m_quad);
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(int(
        dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    m_direction = dir;
    m_invDirection = inv;
    m_origin = start;
  }
};
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

extern const hkVector4f DAT_142c5b760;

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct Monitor {
  void *start;
  char *end;
  void *capacity;
  char *limit;
  void timer(const char *name) {
    char *cursor = end;
    char *cap = limit;
    TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
    if (cursor < cap) {
      command->name = name;
      const unsigned ticks = static_cast<unsigned>(__rdtsc());
      command->ticks = ticks;
      end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hknpQueryFilterData {
  hknpQueryFilterData()
      : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  void *m_userData;
};
struct hknpCollisionQuery {
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
  const void *m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct hknpShape;
struct hknpShapeKeyPath {
  hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
  unsigned m_key;
  unsigned m_size;
};
struct hknpShapeQueryInfo {
  hknpShapeQueryInfo() : m_body(0), m_rootShape(0), m_shapeToWorld(0) {
    m_parentShape = 0;
    m_shapeKeyMask = 0;
    m_shapeIsScaled = 0;
    m_shapeScaleMode = 0;
    m_shapeConvexRadius = 0.0f;
    m_shapeScale = DAT_142c5b760;
    m_shapeScaleOffset.setZero();
  }
  hkPadSpu<const void *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const void *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpCollisionResult {
  struct BodyInfo {
    unsigned m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey;
    unsigned m_shapeCollisionFilterInfo;
    unsigned __int64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
class hknpCollisionQueryCollector {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpClosestHitCollector() {
    m_hints = 0;
    reset();
  }
  void reset() {
    m_hit.m_queryType = 0;
    m_hit.m_hitResult = 0;
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.m_position.setZero();
    m_hit.m_normal.setZero();
    m_hit.m_fraction = 3.40282e38f;
    m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    m_hasHit = false;
  }
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
  void setEndPoints(const hkVector4f &start, const hkVector4f &end) {
    hkVector4f direction;
    direction.setSub(end, start);
    m_ray.setOriginDirection(start, direction,
                             hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  }
};
class hknpInplaceTriangleShape {
  __declspec(align(16)) unsigned char m_buffer[240];

public:
  hknpInplaceTriangleShape(float radius);
  hkReferencedObject *getTriangle() {
    return reinterpret_cast<hkReferencedObject *>(m_buffer);
  }
};
struct hknpCollisionQueryContext {
  const hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  hkReferencedObject *m_queryTriangle, *m_targetTriangle;
  unsigned m_externallyAllocatedTriangles;
  ~hknpCollisionQueryContext() {
    if (!m_externallyAllocatedTriangles) {
      m_queryTriangle->removeReference();
      m_targetTriangle->removeReference();
    }
  }
  hknpCollisionQueryContext(hkReferencedObject *target)
      : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(0),
        m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
};
extern const char DAT_142d115d0[];
struct hknpShape {
  void **m_methods;
  char shapeData[12];
  float m_convexRadius;
  int getType() const {
    typedef int (*Fn)(const hknpShape *);
    return reinterpret_cast<Fn>(m_methods[4])(this);
  }
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
};
class BSScrapArrayAllocator {
public:
  void *scrapHeap;
  const hknpBody **data;
  unsigned capacity;
};
struct ScrapBodyArray : BSScrapArrayAllocator {
  BSTArrayBase base;
  ScrapBodyArray(unsigned);
  ~ScrapBodyArray();
  const hknpBody *operator[](unsigned i) const { return data[i]; }
};
extern void FUN_141b10d00(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b114b0(BSScrapArrayAllocator *);
extern const void *const DAT_142c49db8[];
inline ScrapBodyArray::ScrapBodyArray(unsigned capacityToReserve) {
  scrapHeap = 0;
  data = 0;
  capacity = 0;
  FUN_141b10d00(&base);
  struct Allocation {
    const void *methods;
    BSScrapArrayAllocator *allocator;
  } f = {DAT_142c49db8, this};
  FUN_141b10d50(&base, &f, capacityToReserve, sizeof(*data));
}
inline ScrapBodyArray::~ScrapBodyArray() {
  if (data) {
    FUN_141b114b0(this);
    base.size = 0;
  }
  FUN_141b10fc0(&base);
}
extern void FUN_1416540a0(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
extern void FUN_141654180(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern float DAT_146543df8;

class bhkCharacterController {
public:
  void **methods;
  char controllerState[0x348 - 8];
  float fActorHeight;
  char shapeState[0x360 - 0x34c];
  hknpShape *spShapes[2];
  float fRadius;
  bool CheckInsideOfObject();
  bool GetCurrentCollisionsImpl(ScrapBodyArray &cols) {
    typedef bool (*Fn)(bhkCharacterController *, ScrapBodyArray &);
    return reinterpret_cast<Fn>(methods[0x45])(this, cols);
  }
  void GetPositionImpl(hkVector4f &pos, bool center) {
    typedef void (*Fn)(bhkCharacterController *, hkVector4f &, bool);
    reinterpret_cast<Fn>(methods[0x33])(this, pos, center);
  }
  void GetTransformImpl(hkTransformf &t) {
    typedef void (*Fn)(bhkCharacterController *, hkTransformf &);
    reinterpret_cast<Fn>(methods[0x37])(this, t);
  }
};
// src: PC_PDB_2019 0x141d9ab20
bool bhkCharacterController::CheckInsideOfObject() {
  ScrapBodyArray colA(20);
  GetCurrentCollisionsImpl(colA);
  float heightAdjustment = 0.25f * fActorHeight;
  hkTransformf charTransf;
  GetTransformImpl(charTransf);
  float radius = fRadius;
  if (spShapes[0] && spShapes[0]->getType() == 3)
    radius = spShapes[0]->m_convexRadius;
  hkVector4f posOffset;
  posOffset.set(0, DAT_146543df8 + radius, 0, 0);
  FUN_1416540a0(&posOffset, charTransf.getRotation(), posOffset);
  hkVector4f worldStart, worldEnd;
  GetPositionImpl(worldStart, true);
  worldEnd.setAdd(worldStart, posOffset);
  bool inside = false;
  for (unsigned i = 0; i < colA.base.size && !inside; ++i) {
    if (!colA[i])
      continue;
    bool testLayer = true;
    switch (static_cast<int>(colA[i]->m_collisionFilterInfo & 0x7f)) {
    case 2:
    case 10:
      testLayer = (colA[i]->m_flags & 5) != 0;
      break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 11:
    case 12:
    case 16:
    case 17:
    case 22:
    case 23:
    case 24:
    case 29:
    case 30:
    case 32:
      testLayer = false;
      break;
    }
    if (!testLayer)
      continue;
    hkVector4f from, to;
    FUN_141654180(&from, colA[i]->m_transform, worldStart);
    FUN_141654180(&to, colA[i]->m_transform, worldEnd);
    hknpRayCastQuery query;
    query.setEndPoints(from, to);
    hknpClosestHitCollector collector;
    bool hit = false;
    for (unsigned j = 0; j < 3 && !hit; ++j) {
      collector.reset();
      from(2) += heightAdjustment;
      to(2) += heightAdjustment;
      query.setEndPoints(from, to);
      {
        const hknpBody *body = colA[i];
        const hknpShape *shape = body->m_shape;
        Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
        monitor->timer(DAT_142d115d0);
        {
          hknpInplaceTriangleShape triangle(0.0f);
          hknpCollisionQueryContext context(triangle.getTriangle());
          hknpQueryFilterData filter;
          hknpShapeQueryInfo info;
          info.m_shapeToWorld = &body->m_transform;
          collector.m_earlyOutThreshold.setMin(
              collector.m_earlyOutThreshold,
              query.m_ray.m_direction.getComponent<3>());
          typedef void (*Fn)(
              const hknpShape *, hknpCollisionQueryContext *,
              const hknpRayCastQuery &, const hknpQueryFilterData &,
              const hknpShapeQueryInfo &, hknpClosestHitCollector *);
          reinterpret_cast<Fn>(shape->m_methods[22])(shape, &context, query,
                                                     filter, info, &collector);
        }
        monitor->timer(DAT_142c630d0);
      }
      hit = collector.m_hasHit;
    }
    FUN_141654180(&from, colA[i]->m_transform, worldEnd);
    FUN_141654180(&to, colA[i]->m_transform, worldStart);
    if (!hit) {
      for (unsigned j = 0; j < 3 && !inside; ++j) {
        collector.reset();
        from(2) += heightAdjustment;
        to(2) += heightAdjustment;
        query.setEndPoints(from, to);
        {
          const hknpBody *body = colA[i];
          const hknpShape *shape = body->m_shape;
          Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
          monitor->timer(DAT_142d115d0);
          {
            hknpInplaceTriangleShape triangle(0.0f);
            hknpCollisionQueryContext context(triangle.getTriangle());
            hknpQueryFilterData filter;
            hknpShapeQueryInfo info;
            info.m_shapeToWorld = &body->m_transform;
            collector.m_earlyOutThreshold.setMin(
                collector.m_earlyOutThreshold,
                query.m_ray.m_direction.getComponent<3>());
            typedef void (*Fn)(
                const hknpShape *, hknpCollisionQueryContext *,
                const hknpRayCastQuery &, const hknpQueryFilterData &,
                const hknpShapeQueryInfo &, hknpClosestHitCollector *);
            reinterpret_cast<Fn>(shape->m_methods[22])(
                shape, &context, query, filter, info, &collector);
          }
          monitor->timer(DAT_142c630d0);
        }
        inside = collector.m_hasHit;
      }
    }
  }
  return inside;
}
}   // namespace f4m_141d9ab20
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
