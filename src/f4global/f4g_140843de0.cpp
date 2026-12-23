#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define g_vectorfConstants DAT_143828450
#define HK_MASKTOCMP_F DAT_142d089e0
extern "C" __declspec(align(16)) const int HK_MASKTOCMP_F[64];
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSTArray.h"
#include "Setting.h"
#include <math.h>
#include "Actor.h"
#include "NiPoint2.h"
#include "AIProcess.h"
#include "hkcdRay.h"

namespace DirectX {
struct XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
};
extern const XMVECTORI32 g_XMMask3;
} // namespace DirectX

extern __declspec(align(16)) const __m128 DAT_145a593e0; // world to Havok scale
extern __declspec(align(16)) const __m128 DAT_145a593d0; // Havok to world scale
extern float DAT_14374dbec;                              // Havok to world scale, one float

static inline hkVector4f ToHavok(const NiPoint3A &point) {
  hkVector4f result;
  result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&point.x), DAT_145a593e0), DirectX::g_XMMask3.v);
  return result;
}

static __forceinline NiPoint3 HavokToNi(const hkVector4f &arVector) {
  NiPoint3 result;
  result.x = arVector.getComponent(0).getReal() * DAT_14374dbec;
  result.y = arVector.getComponent(1).getReal() * DAT_14374dbec;
  result.z = arVector.getComponent(2).getReal() * DAT_14374dbec;
  return result;
}
static inline NiPoint2 operator-(const NiPoint2 &a, const NiPoint2 &b) {
  NiPoint2 result = a;
  result -= b;
  return result;
}

extern const NiPoint2 DAT_145c08fd8; // NiPoint2::ZERO

class NiAVObject : public NiRefObject {
public:
  char objectData[0x70 - 0x10];
  float m_kWorldRotate[12];   // 0x70
  NiPoint3 m_kWorldTranslate; // 0xa0
};
class NiNode : public NiAVObject {};

class bhkNPCollisionObject {
public:
  bool GetAabb(hkAabb &arAabbOut) const;
};

extern NiAVObject *FUN_140e78520(AIProcess *self);
extern bhkNPCollisionObject *FUN_140e78eb0(AIProcess const *self);

class hknpBSWorld;
class bhkWorld {
public:
  char worldData[0x60];
  hknpBSWorld *spWorldNP; // 0x60
};
class TESObjectCELL {
public:
  bhkWorld *GetbhkWorld() const;
};

class CFilter {
public:
  CFilter() {}
  unsigned short layer;
  unsigned short group;
};

enum GUN_STATE { GUN_SIGHTED = 6, GUN_FIRE_SIGHTED = 8 };

struct ActorMethods {
  void *methods[0xc7];
  float (*GetHeading)(const Actor *);
};
extern float FUN_140d866a0(Actor const *self);
extern float FUN_140d98240(Actor const *self);
// The member returns its filter in a caller-provided slot after the object.
extern CFilter *FUN_140d961b0(Actor const *self, CFilter *result);
extern Actor *DAT_145aa4388; // the player

class TESCamera {
public:
  bool GetCameraRoot(NiPointer<NiNode> &aspRoot);
};
extern TESCamera *DAT_1458ceb28; // the player camera

class CombatUtilities {
public:
  static void GetAimAnglesFromVector(const NiPoint3 &arVector, float &arfHorizontalAngle, float &arfVerticalAngle);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

static __forceinline void hkcdRay_setDirection(const hkVector4f &direction, const hkSimdFloat32 &fraction,
                                               hkcdRay *ray) {
  hkVector4f directionV;
  directionV.setXYZ_W(direction, fraction);
  directionV.zeroIfTrue(directionV.equalZero());
  hkVector4f invDirection;
  invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
  invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray->m_direction = directionV;
  ray->m_invDirection = invDirection;
}

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {
  hknpBodyId() {}
  hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> &handle)
      : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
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
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery(const hkVector4f &start, const hkVector4f &end) {
    hkVector4f direction;
    direction.setSub(end, start);
    hkcdRay_setDirection(direction, hkSimdFloat32::getConstant(HK_QUADREAL_1), &m_ray);
    m_ray.m_origin = start;
    m_flags = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void addHit(const hknpCollisionResult &);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};

struct bhkCollisionQueryResultHandle {
  unsigned __int64 ullData;
  bhkCollisionQueryResultHandle() {}
};
struct bhkCollisionQueryResult {
  hknpCollisionResult *pCollisionResultA;
  unsigned uiResultSize, eQueryType;
  bhkCollisionQueryResult() : pCollisionResultA(0), uiResultSize(0), eQueryType(7) {}
  bool HasHit() const;
  bool FillCollector(hknpAllHitsCollector &arHitCollector) const;
};
class bhkCollisionQueryRequest {
public:
  bhkCollisionQueryRequest(const hknpRayCastQuery &arQuery, unsigned char aeType);
  char requestData[0x38];
  hkRefPtr<hkReferencedObject> spUserData; // 0x38
  char requestTail[0x10];
};
namespace bhkCollisionQuery {
enum ResultsState { RESULTS_INVALID, RESULTS_READY, RESULTS_PENDING, RESULTS_FAILED };
bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest &arRequest);
ResultsState GetResults(const bhkCollisionQueryResultHandle &arRequestHandle, bhkCollisionQueryResult &arResults,
                        bhkCollisionQueryRequest *apOriginalRequest);
} // namespace bhkCollisionQuery
namespace TESHavokUtilities {
TESObjectREFR *FindBodyIdRef(const hknpBSWorld &arWorld, hknpBodyId aBodyId);
}

// A BSTSmallArray: the buffer is inside the array until it outgrows N items.
template <class T, int N> class BSTSmallArray {
public:
  T *GetData() { return bLocal ? reinterpret_cast<T *>(&pHeap) : pHeap; }
  T &operator[](unsigned auiIndex) { return GetData()[auiIndex]; }
  unsigned QSize() const { return uiSize; }
  bool QEmpty() const { return uiSize == 0; }
  void Clear() {
    if (GetData()) {
      unsigned uiCount = uiSize;
      T *pitems = GetData();
      for (unsigned i = 0; i < uiCount; ++i)
        pitems[i].~T();
      uiSize = 0;
    }
  }

  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    T *pHeap;
    char local[sizeof(T) * N];
  };
  unsigned uiSize;
};

class ProcessLists {
public:
  template <class Functor> void ForEachHighActor(Functor &arFunctor) {
    bool bcontinue = true;
    for (unsigned i = 0; i < highActorHandles.size && bcontinue; ++i) {
      ActorHandle *phandles = static_cast<ActorHandle *>(highActorHandles.data);
      bcontinue = arFunctor(phandles[i]);
    }
  }
  char listData[0x40];
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } highActorHandles; // 0x40
};
extern ProcessLists *DAT_1458cee98;

extern Setting DAT_14374dc28; // fAimModelPlayerSnapHeightPercent:Combat
extern Setting DAT_14374dc40; // fAimModelPlayerSnapTimeSec:Combat
extern Setting DAT_14374dc58; // fAimModelPlayerSnapSpeedDeg:Combat
extern float DAT_14374dbb8;   // degrees to radians

class AimModel {
public:
  class Component {
  public:
    virtual ~Component();
    virtual void Update(float afDeltaSec);
    AimModel *pModel;
  };
  char modelData[0x88];
  Actor *pActor; // 0x88
};

static __forceinline void NormalizeAngle(float &arfAngle) {
  if (arfAngle > 3.1415927f)
    arfAngle = fmodf(arfAngle - -3.1415927f, 6.2831855f) - 3.1415927f;
  else if (arfAngle < -3.1415927f)
    arfAngle = fmodf(arfAngle - -3.1415927f, 6.2831855f) + 3.1415927f;
}

class AimModelPlayerComponent : public AimModel::Component {
public:
  struct ActorTargetCollector {
    struct Target {
      NiPointer<Actor> spActor;               // 0x00
      bhkCollisionQueryResultHandle hRaycast; // 0x08
      unsigned uiPad;                         // 0x10
      bool bRaycastDone;                      // 0x14
      bool bBlocked;                          // 0x15
    };
    void Initialize();
    bool operator()(const ActorHandle &ahActor);

    BSTSmallArray<Target, 4> Targets;          // 0x00
    __declspec(align(16)) NiPoint3A AimOrigin; // 0x70
    char collectorTail[0xd0 - 0x80];
  };

  virtual void Update(float afDeltaSec);

  ActorTargetCollector TargetCollector; // 0x10
  NiPointer<Actor> spSnapTarget;        // 0xe0
  NiPoint2 SnapAimAdjustRad;            // 0xe8
  float fSnapTimer;                     // 0xf0
  bool bPrevInIronSights;               // 0xf4
};

// src: PC_PDB_2019 0x140843de0
void AimModelPlayerComponent::Update(float afDeltaSec) {
  Actor *actor = pModel->pActor;
  bool inIronSights = actor->nGunState == GUN_SIGHTED || actor->nGunState == GUN_FIRE_SIGHTED;
  if (!bPrevInIronSights && inIronSights) {
    ActorTargetCollector &collector = TargetCollector;
    collector.Initialize();
    DAT_1458cee98->ForEachHighActor(collector);
    if (!TargetCollector.Targets.QEmpty()) {
      for (unsigned i = 0; i < collector.Targets.QSize(); ++i) {
        ActorTargetCollector::Target &target = collector.Targets[i];
        AIProcess *pprocess = target.spActor->pCurrentProcess;
        NiPointer<NiAVObject> sptorso(pprocess ? FUN_140e78520(pprocess) : 0);
        __declspec(align(16)) NiPoint3A raycastTo;
        if (sptorso) {
          static_cast<NiPoint3 &>(raycastTo) = sptorso->m_kWorldTranslate;
        } else {
          float fpercent = DAT_14374dc28.uValue.f;
          Actor *targetActor = target.spActor;
          raycastTo = targetActor->data.Location;
          raycastTo.z += fpercent * FUN_140d866a0(targetActor);
        }
        hknpRayCastQuery query(ToHavok(TargetCollector.AimOrigin), ToHavok(raycastTo));
        CFilter filter;
        query.m_filterData.m_collisionFilterInfo = (FUN_140d961b0(DAT_145aa4388, &filter)->group << 16) | 0x29;
        bhkCollisionQueryRequest req(query, 1);
        target.hRaycast = bhkCollisionQuery::RequestQuery(req);
      }
    }
  }
  if (!TargetCollector.Targets.QEmpty()) {
    TESObjectCELL *pcell = DAT_145aa4388->pParentCell;
    bhkWorld *pworld = pcell ? pcell->GetbhkWorld() : 0;
    for (unsigned i = 0; i < TargetCollector.Targets.QSize(); ++i) {
      ActorTargetCollector::Target &target = TargetCollector.Targets[i];
      if (target.hRaycast.ullData != ~0ULL) {
        bhkCollisionQueryResult result;
        bhkCollisionQuery::ResultsState state = bhkCollisionQuery::GetResults(target.hRaycast, result, 0);
        if (state == bhkCollisionQuery::RESULTS_READY) {
          target.bRaycastDone = true;
          bool bblocked = false;
          if (result.HasHit() && pworld && pworld->spWorldNP) {
            hknpAllHitsCollector tempRayCollector;
            result.FillCollector(tempRayCollector);
            TESObjectREFR *phitRef =
                TESHavokUtilities::FindBodyIdRef(*pworld->spWorldNP, tempRayCollector.m_hits[0].m_hitBodyInfo.m_bodyId);
            bblocked = target.spActor != phitRef;
          }
          target.bBlocked = bblocked;
        } else if (state == bhkCollisionQuery::RESULTS_FAILED) {
          target.bRaycastDone = true;
          target.bBlocked = false;
        }
      }
    }
    bool allDone = true;
    for (unsigned i = 0; i < TargetCollector.Targets.QSize(); ++i)
      allDone = allDone && TargetCollector.Targets[i].bRaycastDone;
    if (allDone) {
      for (unsigned i = 0; allDone && !spSnapTarget && i < TargetCollector.Targets.QSize(); ++i) {
        if (!TargetCollector.Targets[i].bBlocked)
          spSnapTarget = TargetCollector.Targets[i].spActor;
      }
      TargetCollector.Targets.Clear();
    }
  }
  if (spSnapTarget) {
    fSnapTimer += afDeltaSec;
    __declspec(align(16)) NiPoint3A targetAimVec;
    hkAabb aabb;
    AIProcess *pprocess = spSnapTarget->pCurrentProcess;
    bhkNPCollisionObject *pbound = pprocess ? FUN_140e78eb0(pprocess) : 0;
    if (pbound && pbound->GetAabb(aabb)) {
      hkVector4f halfExtents;
      halfExtents.setSub(aabb.m_max, aabb.m_min);
      halfExtents.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
      targetAimVec = _mm_mul_ps(aabb.m_min.m_quad, DAT_145a593d0);
      NiPoint3 half = HavokToNi(halfExtents);
      targetAimVec.x += half.x;
      targetAimVec.y += half.y;
      targetAimVec.z += half.z * 2.0f * DAT_14374dc28.uValue.f;
    } else {
      float fpercent = DAT_14374dc28.uValue.f;
      targetAimVec = spSnapTarget->data.Location;
      targetAimVec.z += fpercent * FUN_140d866a0(spSnapTarget);
    }
    __declspec(align(16)) NiPoint3A playerAimPos;
    {
      NiPointer<NiNode> spcameraRoot;
      DAT_1458ceb28->GetCameraRoot(spcameraRoot);
      NiNode *root = spcameraRoot;
      if (root)
        static_cast<NiPoint3 &>(playerAimPos) = root->m_kWorldTranslate;
      else
        playerAimPos = DAT_145aa4388->data.Location;
    }
    _mm_store_ps(&targetAimVec.x, _mm_sub_ps(_mm_load_ps(&targetAimVec.x), _mm_load_ps(&playerAimPos.x)));
    NiPoint2 targetEuler = DAT_145c08fd8;
    CombatUtilities::GetAimAnglesFromVector(targetAimVec, targetEuler.x, targetEuler.y);
    Actor *pplayer = DAT_145aa4388;
    SnapAimAdjustRad = targetEuler - NiPoint2((*reinterpret_cast<ActorMethods **>(pplayer))->GetHeading(pplayer),
                                              FUN_140d98240(pplayer));
    NormalizeAngle(SnapAimAdjustRad.x);
    SnapAimAdjustRad.y = -SnapAimAdjustRad.y;
    const NiPoint2 &adjust = SnapAimAdjustRad;
    float degToRad = DAT_14374dbb8;
    float maxSnap = DAT_14374dc58.uValue.f * degToRad * afDeltaSec;
    float length = sqrtf(adjust.SqrLength());
    if (length > maxSnap) {
      float scale = maxSnap / length;
      SnapAimAdjustRad.x = scale * adjust.x;
      SnapAimAdjustRad.y = scale * adjust.y;
    }
    if (length <= maxSnap || fSnapTimer >= DAT_14374dc40.uValue.f) {
      spSnapTarget = 0;
      fSnapTimer = 0.0f;
    }
  }
  bPrevInIronSights = inIronSights;
}
