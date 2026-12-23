// src/f4staging/f4blk_140200000_1_f4_mhkvolatile-hkdisablemathconstructors-nipoint3a-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include "ActorValue.h"

// @f4 0x140201610
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140201610 {
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  enum FlagsEnum { ConvexShape = 1, Polytope = 2, SmallFaceIndices = 256 };
  hkFlags<FlagsEnum, hkUint16> m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
  __forceinline hknpShape(float radius) {
    m_properties = 0;
    m_flags.setAll(ConvexShape | Polytope | SmallFaceIndices);
    m_userData = 0;
    m_numShapeKeyBits = 0;
    m_dispatchType = 1;
    m_convexRadius = radius;
  }
};
template <class T> struct hkRelArray {
  hkUint16 m_size, m_offset;
  void set(unsigned size, unsigned offset) {
    m_offset = static_cast<hkUint16>(offset);
    m_size = static_cast<hkUint16>(size);
  }
};
class hkcdVertex;
class hknpConvexShape : public hknpShape {
public:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
  __forceinline explicit hknpConvexShape(float radius) : hknpShape(radius) {
    m_vertices.set(8, 64);
  }
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
  struct Face;
  __declspec(align(16)) hkRelArray<hkVector4f> m_planes;
  hkRelArray<Face> m_faces;
  hkRelArray<hkUint8> m_indices;

  hknpConvexPolytopeShape(float radius) : hknpConvexShape(radius) {
    m_planes.set(8, 176);
    m_faces.set(6, 300);
    m_indices.set(24, 328);
  }
};
class hknpCapsuleShape : public hknpConvexPolytopeShape {
  hkVector4f m_a, m_b;

protected:
  void init(const hkVector4f &, const hkVector4f &);

public:
  __forceinline hknpCapsuleShape(const hkVector4f &a, const hkVector4f &b,
                                 float r)
      : hknpConvexPolytopeShape(r) {
    init(a, b);
  }
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant>
    hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0),
        m_userData(0) {}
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
class hknpCollisionFilter : public hkReferencedObject {
public:
  unsigned char m_type;
};
struct CFilter {
  unsigned value;
  CFilter() : value(0) {}
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
  hkUlong CollideAgainstLayers;
  CFilter CustomFilter;
  bool IgnoreNoCollisionFlag;
  hknpBSCustomCollisionFilter()
      : CollideAgainstLayers(0x37c16777eULL), CustomFilter() {
    m_type = 4;
  }
};

struct hknpClosestPointsQuery : hknpCollisionQuery {
  const hknpShape *m_shape;
  float m_maxDistance;
  const void *m_body;
  hknpClosestPointsQuery(const hknpShape *shape)
      : m_shape(shape), m_maxDistance(0), m_body(0) {}
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey;
    unsigned m_shapeCollisionFilterInfo;
    unsigned __int64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpWorld;
class hknpBSWorld;
extern void FUN_141d6d8d0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);

extern void FUN_14151ff30(const hknpWorld *, const hknpClosestPointsQuery &,
                          const hkTransformf &, hknpCollisionQueryCollector *);
class hknpWorld : public hkReferencedObject {};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
  char worldState[96];
  hkRefPtr<hknpBSWorld> spWorldNP;
};

extern const float DAT_1458df638;
inline __m128 GameUnitsToHavok(float units) {
  return _mm_mul_ss(_mm_load_ss(&DAT_1458df638), _mm_set1_ps(units));
}
extern const hkQuadReal DAT_1458e0a10;
extern unsigned DAT_142e3ec9c;
extern __declspec(thread) bool DAT_146a8d539;
class bhkWorldReadGuard {
  hknpBSWorld *world;
  int mode;

public:
  explicit bhkWorldReadGuard(bhkWorld *w) : mode(0) {
    if (!DAT_146a8d539) {
      if (w) {
        world = w->spWorldNP.val();
        if (world)
          FUN_141d6d8d0(world);
      } else
        world = 0;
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

namespace DirectX {
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;

} // namespace DirectX

class hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector {
public:
  hknpUniqueBodyIdHitCollector();
  virtual ~hknpUniqueBodyIdHitCollector();
  hkInplaceArray<hknpCollisionResult, 10> m_hits;
  hkRefPtr<hknpBSWorld> spLatentWorld;
};
// The bound getters occupy primary virtual slots 147 and 148 and return through
// a second argument.
struct ReferenceBoundsMethods {
  void *preceding[147];
  NiPoint3 *(*GetBoundMin)(const TESObjectREFR *, NiPoint3 *);
  NiPoint3 *(*GetBoundMax)(const TESObjectREFR *, NiPoint3 *);
};
inline const ReferenceBoundsMethods &BoundsMethods(const TESObjectREFR &ref) {
  return **reinterpret_cast<const ReferenceBoundsMethods *const *>(&ref);
}

struct BoundResult {
  NiPoint3 value;
  const NiPoint3 &GetBoundMin(const TESObjectREFR &ref) {
    return *BoundsMethods(ref).GetBoundMin(&ref, &value);
  }
  const NiPoint3 &GetBoundMax(const TESObjectREFR &ref) {
    return *BoundsMethods(ref).GetBoundMax(&ref, &value);
  }
};
template <class T> class BSTScrapSet;
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *);

extern TESObjectREFR *FUN_14063baf0(const hknpBSWorld &, hknpBodyId);
extern bool FUN_1401fc140(const TESObjectREFR &);
// The set passes its tree as the receiver and the reference as both key and
// value.
extern bool FUN_1400674e0(BSTScrapSet<TESObjectREFR *> *,
                          TESObjectREFR *const &, TESObjectREFR *const &);

namespace PowerUtils {
inline NiPoint3 GetBoundsSize(const NiPoint3 &low, const NiPoint3 &high) {
  return high - low;
}
inline void AddHeight(float &top, const NiPoint3 &low, const NiPoint3 &high) {
  const hkSimdFloat32 current = hkSimdFloat32::fromFloat(top);
  const __m128 rise = GameUnitsToHavok(GetBoundsSize(low, high).z);
  _mm_store_ss(&top, _mm_add_ss(current.m_real, rise));
}
// src: PC_PDB_2019 0x140201610
void GatherPotentialConnectionsAroundRadiator(
    TESObjectREFR &arRadiator,
    BSTScrapSet<TESObjectREFR *> &arPotentialPoweredSet) {
  bhkWorld *physics =
      arRadiator.pParentCell ? FUN_1403b49a0(arRadiator.pParentCell) : 0;
  hknpBSWorld *world = physics ? physics->spWorldNP.val() : 0;
  hknpUniqueBodyIdHitCollector collector;
  if (world) {
    hkVector4f ktop;
    ktop.m_quad = hkVector4f::getZero().m_quad;
    struct {
      BoundResult high, low;
    } bounds;
    AddHeight(ktop(2), bounds.low.GetBoundMin(arRadiator),
              bounds.high.GetBoundMax(arRadiator));
    ActorValueInfo &power = *ActorValue::QInstance().pPOWER_RADIATION;
    float radius = _mm_cvtss_f32(GameUnitsToHavok(arRadiator.GetBaseActorValue(power)));
    __declspec(align(16)) char shapeBuffer[512];
    hknpCapsuleShape *shape =
        new (shapeBuffer) hknpCapsuleShape(hkVector4f::getZero(), ktop, radius);
    shape->setMemorySizeAndFlags(0);
    bhkWorldReadGuard lock(physics);
    hknpClosestPointsQuery query(shape);
    hknpBSCustomCollisionFilter customFilter;
    customFilter.CollideAgainstLayers = 6;
    customFilter.IgnoreNoCollisionFlag = false;
    customFilter.CustomFilter.value = 6 << 16;
    query.m_filterData.m_collisionFilterInfo = DAT_142e3ec9c;
    query.m_filter = &customFilter;
    hkTransformf worldTransf;
    worldTransf.getRotation().setIdentity();
    worldTransf.getTranslation().m_quad =
        _mm_and_ps(_mm_mul_ps(arRadiator.data.Location, DAT_1458e0a10),
                   DirectX::g_XMMask3);
    FUN_14151ff30(world, query, worldTransf, &collector);
    const hkArray<hknpCollisionResult> &hits = collector.m_hits;
    for (int i = 0; i < hits.getSize(); ++i) {
      const hknpBodyId body = hits[i].m_hitBodyInfo.m_bodyId;
      TESObjectREFR *pref = FUN_14063baf0(*world, body);
      if (pref && FUN_1401fc140(*pref))
        FUN_1400674e0(&arPotentialPoweredSet, pref, pref);
    }
  }
}
} // namespace PowerUtils
}   // namespace f4m_140201610
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
