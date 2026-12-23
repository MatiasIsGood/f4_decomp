// src/f4staging/f4blk_1424d0000_e_f5_mhkvolatile-hkdisablemathconstructors-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x1424de730
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424de730 {
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> Base;
  hknpBodyId() {}
  explicit hknpBodyId(unsigned v) : Base(v) {}
  static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};

class hknpCollisionFilter;

struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits;
  hkUint8 m_dispatchType;
  hkReal m_convexRadius;
  hkUlong m_userData;
  void *m_properties;
  hknpShape(hkUint8 dispatchType, float radius) : m_properties(0) {
    m_numShapeKeyBits = 0;
    m_dispatchType = dispatchType;
    m_convexRadius = radius;
    m_userData = 0;
    m_flags = 0;
  }
};

template <class T> struct hkRelArray {
  hkUint16 m_size;
  hkUint16 m_offset;
  T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};

class hkcdVertex : public hkVector4f {};

class hknpConvexShape : public hknpShape {
public:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
  hknpConvexShape(int numVertices, float radius) : hknpShape(1, radius) {
    m_flags |= 1;
    m_vertices.m_offset = 16;
    m_vertices.m_size = static_cast<hkUint16>(numVertices);
  }
  hkcdVertex *getVertices() { return m_vertices.begin(); }
  static __forceinline hknpConvexShape *createInPlace(int numVertices, float radius, void *buffer) {
    hknpConvexShape *shape = new (buffer) hknpConvexShape(numVertices, radius);
    shape->setMemorySizeAndFlags(0);
    return shape;
  }
};

class hknpBody;

struct hknpClosestPointsQuery : hknpCollisionQuery {
  hkPadSpu<const hknpShape *> m_shape;
  hkPadSpu<float> m_maxDistance;
  hkPadSpu<const hknpBody *> m_body;
  hknpClosestPointsQuery(const hknpShape *shape) : m_shape(shape), m_maxDistance(0.0f), m_body(0) {}
};

struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    __forceinline void reset() {
      m_bodyId = hknpBodyId::invalid();
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector()
      : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  hknpClosestHitCollector() {}
};

class hknpAnyHitCollector : public hknpClosestHitCollector {
public:
  hknpAnyHitCollector() {
    m_hints = 1;
    m_hit.reset();
    m_hasHit = false;
  }
};

class hknpModifierManager {
public:
  char m_modifiersAndSolvers[0x5e8];
  hknpCollisionFilter *m_collisionFilter;
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  char m_state[56];
};

struct ReadAccessScope {
  hknpThreadSafetyCheck &check;
  ReadAccessScope(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccessScope() { check.releaseReadAccess(); }
};

class hknpWorld : public hkReferencedObject {
public:
  char m_managers[0x140];
  hknpModifierManager *m_modifierManager;
  char m_internals[0x538];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  void getClosestPoints(const hknpClosestPointsQuery &query, const hkTransformf &queryShapeTransform,
                        hknpCollisionQueryCollector *collector) const;
  hknpCollisionFilter *getCollisionFilter() const {
    ReadAccessScope access(m_threadSafetyCheck);
    return m_modifierManager->m_collisionFilter;
  }
};

class hknpBSWorld : public hknpWorld {};

extern void FUN_141d6d8d0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);

class bhkWorld {
public:
  char worldState[96];
  hknpBSWorld *spWorldNP;
};

extern __declspec(thread) bool DAT_146a8d539;

class bhkWorldReadGuard {
  hknpBSWorld *world;
  int mode;

public:
  explicit bhkWorldReadGuard(hknpBSWorld *w) : mode(0) {
    if (!DAT_146a8d539) {
      world = w;
      if (world)
        FUN_141d6d8d0(world);
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~bhkWorldReadGuard() {
    if (world) {
      if (mode == 0)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

extern float DAT_146593f74;

namespace {
// src: PC_PDB_2019 0x1424de730
bool DoPhysicsTrace(bhkWorld *apWorld, const NiPoint3 &arEdge0Vert0, const NiPoint3 &arEdge0Vert1,
                    const NiPoint3 &arEdge1Vert0, const NiPoint3 &arEdge1Vert1) {
  bool result = true;
  if (apWorld) {
    hknpBSWorld *world = apWorld->spWorldNP;
    NiPoint3 edge0 = arEdge0Vert1 - arEdge0Vert0;
    edge0.Unitize();
    NiPoint3 edge1 = arEdge1Vert1 - arEdge1Vert0;
    edge1.Unitize();
    edge0 = edge0 * 0.01f;
    edge0 = edge0 * 2.0f;
    edge1 = edge1 * 0.01f;
    edge1 = edge1 * 2.0f;
    const NiPoint3 lower(0.0f, 0.0f, 32.0f);
    const NiPoint3 upper(0.0f, 0.0f, 128.0f);
    NiPoint3 hullPoints[8] = {
        arEdge0Vert0 + lower + edge0, arEdge0Vert1 + lower - edge0, arEdge1Vert0 + lower + edge1,
        arEdge1Vert1 + lower - edge1, arEdge0Vert0 + upper + edge0, arEdge0Vert1 + upper - edge0,
        arEdge1Vert0 + upper + edge1, arEdge1Vert1 + upper - edge1,
    };
    __declspec(align(16)) char shapeBuffer[sizeof(hknpConvexShape) + 8 * sizeof(hkcdVertex)];
    hknpConvexShape *shape = hknpConvexShape::createInPlace(8, 0.01f, shapeBuffer);
    hkcdVertex *__restrict vertices = shape->getVertices();
    float scale = DAT_146593f74;
    for (int i = 0; i < 8; ++i) {
      const NiPoint3 &point = hullPoints[i];
      hkcdVertex &vertex = vertices[i];
      vertex.m_quad.m128_f32[0] = point.x * scale;
      // Q14: Only the first vertex writes Z before Y in the unrolled loop.
      if (i == 0) {
        vertex.m_quad.m128_f32[2] = point.z * scale;
        vertex.m_quad.m128_f32[1] = point.y * scale;
      } else {
        vertex.m_quad.m128_f32[1] = point.y * scale;
        vertex.m_quad.m128_f32[2] = point.z * scale;
      }
      vertex.setInt24W(i);
    }
    hknpClosestPointsQuery query(shape);
    query.m_filterData.m_collisionFilterInfo = 0x60022;
    query.m_filter = world->getCollisionFilter();
    hknpAnyHitCollector collector;
    bhkWorldReadGuard lock(apWorld->spWorldNP);
    hkTransformf queryTransf;
    queryTransf.setIdentity();
    world->getClosestPoints(query, queryTransf, &collector);
    result = !collector.m_hasHit;
  }
  return result;
}
}
}   // namespace f4m_1424de730
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
