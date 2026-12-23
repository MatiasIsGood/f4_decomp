// src/f4staging/f4blk_141010000_2_f5_mbstarray-nipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141012ef0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141012ef0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// The mirror test receives only the actor. The class has no declaration for it.
extern bool FUN_140db8de0(const Actor *self);
static inline NiPoint3A ToPoint(__m128 value) {
  __declspec(align(16)) NiPoint3A result;
  _mm_store_ps(&result.x, value);
  return result;
}
static inline NiPoint3A Sub(const NiPoint3A &a, const NiPoint3A &b) {
  return ToPoint(_mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
}
static inline void setEndPoints(hkcdRay &ray, const hkVector4f &start, const hkVector4f &end) {
  hkVector4f direction;
  direction.setSub(end, start);
  const hkSimdFloat32 fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  hkVector4f dir;
  dir.setXYZ_W(direction, fraction);
  dir.zeroIfTrue(dir.equalZero());
  hkVector4f inv;
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_direction = dir;
  ray.m_invDirection = inv;
  ray.m_origin = start;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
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
  hknpRayCastQuery() : m_flags(0) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class CombatObject : public NiRefObject {};
class BSNavmeshInfo;
struct BSNavmeshTriHandle {
  BSNavmeshInfo *pNavMeshInfo;
  unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
  int iEdgeIndex;
};
struct CombatCoverEdge {
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2], Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
struct CombatCoverLocation : CombatObject {
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[24];
  NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
  ActorHandle hActor;
  int eActorStance;
  bool isLow() const {
    switch (eActorStance) {
    case 2:
    case 3:
    case 4:
    case 5:
      return true;
    default:
      return false;
    }
  }
};
class CombatPath : public CombatObject {
public:
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  void Suspend();
};

template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

// The static lookup takes the handle and result by reference.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

struct bhkCollisionQueryResultHandle {
  unsigned __int64 uiHandle;
  bhkCollisionQueryResultHandle() {}
};
class hknpShape : public hkReferencedObject {};
class bhkCollisionQueryRequest {
public:
  bhkCollisionQueryRequest(const hknpRayCastQuery &, unsigned char);
  hkVector4f From, To, Vec;
  unsigned __int64 CustomCollideLayers;
  hkRefPtr<const hknpShape> spShape;
  unsigned uiFilter, uiFlags, uiResultIdx;
};
class CombatUtilities {
public:
  static unsigned __int64 GetMovementCollisionLayers();
};
namespace bhkCollisionQuery {
bhkCollisionQueryResultHandle RequestQuery(bhkCollisionQueryRequest const &);
}

struct QueryEntry {
  bhkCollisionQueryResultHandle result;
  float value;
};
struct QueryArray : BSTArrayHeapAllocator, BSTArrayBase {
  void reserve(unsigned n) {
    if (n > capacity) {
      SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, n,
                   sizeof(QueryEntry));
    }
  }
  void append(bhkCollisionQueryResultHandle h) {
    unsigned i = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity,
                                  sizeof(QueryEntry));
    if (i != ~0u) {
      QueryEntry *dst = static_cast<QueryEntry *>(data) + i;
      if (dst) {
        new (dst) QueryEntry;
        dst->result = h;
        dst->value = -1.f;
      }
    }
  }
};
class CombatPathController : public CombatObject {
public:
  NiPointer<CombatPathController> spNextController;
};
class CombatMantlePathController : public CombatPathController {
public:
  QueryArray CollisionQueryArray;
  NiPointer<CombatCoverLocation> spCoverLocation;
  virtual void Start(CombatPath *);
};
extern unsigned DAT_143720558;
extern float DAT_143720570, DAT_143720588, DAT_1437205a0, DAT_1437205b8, DAT_1437205d0,
    DAT_143720600, DAT_1437205e8, DAT_145ad7414;
static inline hkVector4f ToHavok(const NiPoint3 &pt) {
  hkVector4f p;
  p.m_quad.m128_f32[0] = pt.x * DAT_145ad7414;
  p.m_quad.m128_f32[1] = pt.y * DAT_145ad7414;
  p.m_quad.m128_f32[2] = pt.z * DAT_145ad7414;
  p.m_quad.m128_f32[3] = 0.0f;
  return p;
}
struct MantleSetup {
  NiPointer<Actor> spactor;
  Actor *actor;
};
// src: PC_PDB_2019 0x141012ef0
void CombatMantlePathController::Start(CombatPath *apPath) {
  apPath->Suspend();
  MantleSetup setup;
  NiPointer<Actor> &spactor = setup.spactor;
  ActorHandle handle = apPath->hActor;
  FUN_140023740(handle, spactor);
  setup.actor = spactor;
  if (setup.actor && spCoverLocation && (setup.actor->nVisFlags & 7) == 7) {

    float forward = spCoverLocation->isLow() ? DAT_143720570 : DAT_143720588;
    float side = spCoverLocation->isLow() ? DAT_1437205a0 : DAT_1437205b8;
    __declspec(align(16)) NiPoint3A height(NiPoint3(0, 0, DAT_1437205d0));
    if (FUN_140db8de0(setup.actor))
      side = -side;
    __declspec(align(16)) NiPoint3A lateral = spCoverLocation->CoverEdge.EdgeVector * side;
    __declspec(align(16)) NiPoint3A offset = spCoverLocation->CoverEdge.Normal * forward;
    __declspec(align(16)) NiPoint3A adjusted = Sub(setup.actor->data.Location, offset);
    __declspec(align(16)) NiPoint3A shifted =
        ToPoint(_mm_add_ps(_mm_load_ps(&lateral.x), adjusted));
    __declspec(align(16)) NiPoint3A origin = ToPoint(_mm_add_ps(_mm_load_ps(&height.x), shifted));
    QueryArray &queries = CollisionQueryArray;
    queries.reserve(queries.size + DAT_143720558);
    for (unsigned i = 0; i < DAT_143720558; ++i) {
      float step = i * DAT_143720600;
      NiPoint3 start =
          static_cast<const NiPoint3 &>(origin) - step * spCoverLocation->CoverEdge.Normal;
      NiPoint3 end = start - NiPoint3(0.f, 0.f, DAT_1437205e8);
      hkVector4f to = ToHavok(end);
      hkVector4f from;
      from.m_quad.m128_f32[0] = start.x * DAT_145ad7414;
      from.m_quad.m128_f32[1] = start.y * DAT_145ad7414;
      hknpRayCastQuery rayQuery;
      from.m_quad.m128_f32[2] = start.z * DAT_145ad7414;
      from.m_quad.m128_f32[3] = 0.f;
      rayQuery.m_filterData.m_collisionFilterInfo = 0x60000;
      setEndPoints(rayQuery.m_ray, from, to);
      bhkCollisionQueryRequest request(rayQuery, 1);
      request.CustomCollideLayers = CombatUtilities::GetMovementCollisionLayers();
      queries.append(bhkCollisionQuery::RequestQuery(request));
    }
  }
  spCoverLocation = nullptr;
}
}   // namespace f4m_141012ef0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
