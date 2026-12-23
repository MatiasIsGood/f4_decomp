// src/f4staging/f4blk_140da0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "ActorState.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140da7080
namespace f4m_140da7080 {
// Source: disassembly of 0x140da7080 + PC_PDB_2019 layouts of Actor, AIProcess, TESPackage, PACKAGE_DATA,
// NiPointer<TESObjectREFR>; shared headers TESObjectREFR.h, MagicTarget.h, ActorState.h and the others Actor.h includes

struct ActorCPMEvent;
class BGSLocation;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
class HandleManager;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}

// src: PC_PDB_2019 NiTFlags<unsigned int,Actor>
template<class T, class O> class NiTFlags
{
public:
    T Flags;   // 0x0
};

// src: PC_PDB_2019 PACKAGE_DATA
struct PACKAGE_DATA
{
    unsigned int iPackFlags;   // 0x0
    char cPackType;   // 0x4
    char cInterruptOverrideType;   // 0x5
    unsigned char ucMaxSpeed;   // 0x6
    unsigned short iFOBehaviorFlags;   // 0x8
    unsigned short iPackageSpecificFlags;   // 0xa
};

// src: PC_PDB_2019 TESPackage
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;   // 0x20
};

// src: PC_PDB_2019 NiPointer<TESObjectREFR>
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aspOther) : m_pObject(aspOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    bool operator==(const T* apObject) const { return m_pObject == apObject; }   // src: reasoned (compares the held pointer)
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 (map) BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> >& ahHandle, NiPointer<T>& aspOut);
};

// src: PC_PDB_2019 AIProcess (only the members used here)
class AIProcess
{
public:
    TESPackage* FUN_140e2a710();   // src: PC_PDB_2019 AIProcess::GetPackageThatIsRunning
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > FUN_140e2a230();   // src: PC_PDB_2019 AIProcess::GetIdleTarget
    bool IsEscortingPlayer();   // src: PC_PDB_2019 (map) AIProcess::IsEscortingPlayer
};

extern TESObjectREFR* DAT_145aa4388;   // src: reasoned (the player reference, compared against the escort target)

// src: reasoned (the player reference)
inline TESObjectREFR* GetPlayerRef()
{
    return DAT_145aa4388;
}

// Private copy of Actor (Actor.h is flag-only under Q5): its bases and its members up to pCurrentProcess.
// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool IsEscortingPlayer();

    NiTFlags<unsigned int,Actor> m_uFlags;   // 0x2d0
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
};

// src: reasoned (resolves a reference handle into a counted pointer)
inline NiPointer<TESObjectREFR> GetHandleRef(const BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& ahHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(ahHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x140da7080
bool Actor::IsEscortingPlayer()
{
    if (pCurrentProcess) {
        TESPackage* pPackage = pCurrentProcess->FUN_140e2a710();
        // package type 2: escort
        if (pPackage && pPackage->PackData.cPackType == 2
            && GetHandleRef(pCurrentProcess->FUN_140e2a230()) == GetPlayerRef()) {
            return true;
        }
        if (pCurrentProcess) {
            return pCurrentProcess->IsEscortingPlayer();
        }
    }
    return false;
}
}   // namespace f4m_140da7080

// @f4 0x140da7720
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140da7720 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A(const NiPoint3A &p) { _mm_store_ps(&x, p.get()); }
  NiPoint3A(__m128 p) { _mm_store_ps(&x, p); }
  __m128 get() const { return _mm_load_ps(&x); }
  NiPoint3A operator*(float scale) const {
    return _mm_mul_ps(_mm_set_ps1(scale), get());
  }
};

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
};

class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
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
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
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
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId =
        m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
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

class hknpBSWorld : public hkReferencedObject {};

class CFilter;
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;

  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &) throw();
  void SetCollector(hknpCollisionQueryCollector *apCollector) {
    pnpCollector = apCollector;
    eCollectorType = 0;
  }
};

class CFilter {
public:
  CFilter(unsigned info) : uiFilter(info) {}
  CFilter() : uiFilter(0) {}
  unsigned short GetSystemGroup() const {
    return static_cast<unsigned short>(uiFilter >> 16);
  }
  unsigned uiFilter;
};

class bhkNPCollisionObject {
public:
  CFilter GetCollisionFilterInfo() const throw();
};

class AIProcess;
class Actor;
class NiAVObject;
class TESObjectCELL;
class TESObjectREFR;
class bhkWorld;

extern void FUN_140dca9d0(NiPoint3A &arDirection, Actor *apFrom,
                          TESObjectREFR *apTarget, float afModAngleRad) throw();
extern bhkNPCollisionObject *FUN_140e72d50(AIProcess *self) throw();
extern bhkWorld *FUN_1403b49a0(TESObjectCELL const *self) throw();
extern bool FUN_141d70640(bhkWorld *self, bhkPickData &arPickData) throw();
extern NiAVObject *
FUN_141d72d40(bhkPickData const *self,
              hknpRayCastQueryResult const &arResult) throw();
extern TESObjectREFR *FUN_140408580(NiAVObject *apAVObjectIn) throw();
extern bool FUN_141d73090(bhkPickData const *self,
                          hknpRayCastQueryResult const &arResult) throw();
extern float FUN_141d73040(bhkPickData const *self,
                           hknpRayCastQueryResult const &arResult) throw();

extern TESObjectREFR *DAT_145aa4388;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  void DecRef() {
    long count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

struct ReferenceVTable {
  void *methods0[0x3d8 / 8];
  NiPoint3 *(*GetLookingAtLocation)(const Actor *, NiPoint3 *);
};

class TESForm {
public:
  ReferenceVTable *vtable;
  char formState[0x12];
  unsigned char formType;
};

class TESObjectREFR : public TESForm {
public:
  BSHandleRefObject handle;
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
};

template <class T> struct NiPointer {
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      m_pObject->handle.IncRef();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->handle.DecRef();
  }
};

class Actor : public TESObjectREFR {
public:
  char rotationAndData[0xd0 - 0xc0];
  NiPoint3 location;
  char extraState[0xf0 - 0xdc];
  struct LoadedData {
    char prefix[0x20];
    unsigned short flags;
  } *loadedData;
  char actorState[0x300 - 0xf8];
  AIProcess *pCurrentProcess;

  float GetVATSAreaFree(TESObjectREFR *apTarget, float afAngle);

  bool HasLoadedFlag(unsigned flag) const {
    if (!loadedData)
      return false;
    return (loadedData->flags & flag) != 0;
  }
  __forceinline unsigned int GetCollisionGroup() const {
    if (HasLoadedFlag(1)) {
      bhkNPCollisionObject *controller =
          pCurrentProcess ? FUN_140e72d50(pCurrentProcess) : 0;
      return (controller ? controller->GetCollisionFilterInfo() : CFilter())
          .GetSystemGroup();
    }
    return 6;
  }
};

struct VATS {
  char state[0x40];
  unsigned mode;
};
extern VATS *DAT_1458e2a30;
extern float DAT_14372c390, DAT_14372c3a8, DAT_14372c3c0;
extern const float DAT_142c57a78;
extern unsigned __int64 FUN_140dcac70() throw();

// src: PC_PDB_2019 0x140da7720
float Actor::GetVATSAreaFree(TESObjectREFR *apTarget, float afAngle) {
  NiPoint3 fromPos;
  vtable->GetLookingAtLocation(this, &fromPos);
  if (DAT_1458e2a30->mode) {
    float minimum = location.z + DAT_14372c3a8;
    float raised = fromPos.z + DAT_14372c390;
    fromPos.z = raised > minimum ? raised : minimum;
  } else
    fromPos.z += DAT_14372c3c0;
  NiPoint3A direction;
  FUN_140dca9d0(direction, this, apTarget, afAngle);
  NiPoint3A delta = direction * 10000.0f;
  NiPoint3 toPos;
  toPos = fromPos + delta;
  float maxDistance = DAT_142c57a78;
  float distance = maxDistance;
  bool blocked = false;
  bhkPickData pd(CFilter(GetCollisionGroup() << 16), fromPos, toPos);
  pd.npCastQuery.m_flags |= 4;
  hknpAllHitsCollector collector;
  pd.SetCollector(&collector);
  pd.CustomCollideLayers = FUN_140dcac70();
  TESObjectCELL *cell = DAT_145aa4388->pParentCell;
  bhkWorld *world = FUN_1403b49a0(cell);
  FUN_141d70640(world, pd);
  for (int i = 0; !blocked && i < collector.m_hits.getSize(); ++i) {
    const hknpRayCastQueryResult &hit =
        static_cast<const hknpRayCastQueryResult &>(collector.m_hits[i]);
    NiAVObject *object = FUN_141d72d40(&pd, hit);
    NiPointer<TESObjectREFR> ref(FUN_140408580(object));
    if (object && !FUN_141d73090(&pd, hit) && ref.m_pObject != this) {
      blocked = true;
      distance = FUN_141d73040(&pd, hit) * maxDistance;
    }
  }
  return distance;
}
}   // namespace f4m_140da7720
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
