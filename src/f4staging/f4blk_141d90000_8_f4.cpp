// src/f4staging/f4blk_141d90000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"

// @f4 0x141d98360
namespace f4m_141d98360 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

class NiObject : public NiRefObject {};

class NiExtraData : public NiObject {
public:
  virtual ~NiExtraData();
  const char *m_name;
};

class BSBound : public NiExtraData {
public:
  float center[3];
  float extents[3];
};

class bhkNPCollisionObject : public NiObject {
public:
  virtual ~bhkNPCollisionObject();
  char data[0x20];
};

template <class Event> class BSTEventSource {
public:
  ~BSTEventSource();
  char data[0x58];
};

class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Size> struct BSTScatterTableTraits;

template <class Traits> class BSTScatterTableBase {
protected:
  ~BSTScatterTableBase();
  char data[0x28];
};

struct BSTScatterTableHead {
  void *pad;
};

template <class Key, class Value>
class BSTHashMap
    : public BSTScatterTableHead,
      public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class hknpShape : public hkReferencedObject {};

class hknpCharacterContext : public hkReferencedObject {
public:
  virtual ~hknpCharacterContext();
  char data[0x50];
};

class bhkICharOrientationController {
public:
  virtual ~bhkICharOrientationController();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual bool DeleteWithController();
};

struct DamageImpactData;

class bhkCharacterController : public bhkNPCollisionObject,
                               public BSTEventSource<bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<bhkCharacterStateChangeEvent> {
public:
  virtual ~bhkCharacterController();
  void ClearHurtfulHits();

  char state_138[0x1f0 - 0x138];
  BSBound CollisionBound;
  BSBound BumperCollisionBound;
  char state_250[0x268 - 0x250];
  bhkICharOrientationController *pOrientationCtrl;
  char SurfaceInfo[0x30];
  hknpCharacterContext Context;
  char state_300[0x360 - 0x300];
  hkRefPtr<hknpShape> spShapes[2];
  char state_370[0x390 - 0x370];
  NiPointer<bhkNPCollisionObject> spSupportBody;
  float fBumpedForce;
  NiPointer<bhkNPCollisionObject> spBumpedBody;
  NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;
  BSTHashMap<unsigned int, float> BumpedBodyIdExpirationM;
  void *pUserData;
  BSTHashMap<bhkNPCollisionObject *, DamageImpactData *> DamageImpacts;
  char state_418[0x450 - 0x418];
};

// src: PC_PDB_2019 0x141d98360
bhkCharacterController::~bhkCharacterController() {
  MemoryContext context(0x38);
  ClearHurtfulHits();
  if (pOrientationCtrl->DeleteWithController())
    delete pOrientationCtrl;
}
}   // namespace f4m_141d98360

// @f4 0x141d98730
namespace f4m_141d98730 {
class hknpBody;
class hknpWorld;
class bhkWorld;

// src: PC_PDB_2019 (hkcdRay, 0x30 bytes); setEndPoints is the body of its kept copy 0x140027460
struct hkcdRay;
inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray);

struct hkcdRay
{
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction)
    {
        hkVector4f dir;
        dir.setSub(end, start);
        hkcdRay_setDirection(dir, fraction, this);
        m_origin = start;
    }

    hkVector4f m_origin;         // 0x00
    hkVector4f m_direction;      // 0x10
    hkVector4f m_invDirection;   // 0x20
};

inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    hkVector4f zero;
    zero.setZero();
    dir.zeroIfTrue(zero.equal(dir));
    const hkVector4f& cleanDir = dir;
    hkVector4f invDirection;
    {
        const hkQuadFloat32 equalsZero = zero.equal(cleanDir).m_mask;
        hkVector4f aNonZero = cleanDir;
        hkVector4_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, aNonZero.m_quad);
        hkQuadFloat32 e;
        hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(e, aNonZero);
        hkQuadFloat32 huge = _mm_set_ps1(3.40282e+38f);
        const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(cleanDir.m_quad), 31), 31);
        huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
        invDirection.m_quad = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
    }
    invDirection.setInt24W(cleanDir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = cleanDir;
    ray->m_invDirection = invDirection;
}

// src: reasoned (Havok's hknpShapeType::Enum: the capsule shape)
struct hknpShapeType
{
    enum Enum
    {
        CAPSULE = 3
    };
};

// src: PC_PDB_2019 (hknpShape, 0x30 bytes: hkReferencedObject, then m_convexRadius at 0x14); getType is virtual slot 4
class hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const = 0;

    hkUint16 m_flags;             // 0x10
    hkUint8 m_numShapeKeyBits;    // 0x12
    hkUint8 m_dispatchType;       // 0x13
    float m_convexRadius;         // 0x14
    hkUint64 m_userData;          // 0x18
    void* m_properties;           // 0x20
};

// src: PC_PDB_2019 (CFilter, 4 bytes)
class CFilter
{
public:
    unsigned int uiFilter;   // 0x0
};

// src: PC_PDB_2019 (hknpCollisionFilter, 0x18 bytes)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type type) : m_type(type) {}

    hkEnum<Type, hkUint8> m_type;   // 0x10
};

// src: PC_PDB_2019 (hknpBSCustomCollisionFilter, 0x28 bytes); the default constructor is the body of its kept copy
// 0x1410be5e0
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 auiCollideAgainstLayers, CFilter aCustomFilter)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(auiCollideAgainstLayers), CustomFilter(aCustomFilter),
          IgnoreNoCollisionFlag(false)
    {
    }

    unsigned __int64 CollideAgainstLayers;   // 0x18
    CFilter CustomFilter;                    // 0x20
    bool IgnoreNoCollisionFlag;              // 0x24
};

// src: PC_PDB_2019 (hknpQueryFilterData, 0x10 bytes)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;                       // 0x0
    hkPadSpu<hkUint32> m_collisionFilterInfo;    // 0x4
    hkPadSpu<hkUint64> m_userData;               // 0x8
};

// src: PC_PDB_2019 (hknpCollisionQuery, 0x20 bytes)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<const hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;                // 0x08
    hkUint8 m_levelOfDetail;                         // 0x18
};

// src: PC_PDB_2019 (hknpClosestPointsQuery, 0x38 bytes)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape& shape, float maxDistance) : m_shape(&shape), m_maxDistance(maxDistance), m_body(0) {}

    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;        // 0x28
    hkPadSpu<const hknpBody*> m_body;     // 0x30
};

// src: PC_PDB_2019 (hknpShapeCastQuery, 0x80 bytes); the constructor is the body of its kept copy 0x140065000
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    __forceinline hknpShapeCastQuery(const hknpShape& shape, const hkVector4f& castStart, const hkVector4f& castEnd)
        : m_shape(&shape), m_accuracy(0.001f), m_body(0)
    {
        // Q14: the tolerances are set in the body (not the initialiser list): this keeps the body pointer store first
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_ray.setEndPoints(castStart, castEnd, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }

    hkPadSpu<const hknpShape*> m_shape;         // 0x20
    hkcdRay m_ray;                              // 0x30
    hkPadSpu<float> m_accuracy;                 // 0x60
    hkPadSpu<float> m_startTolerance;           // 0x64
    hkPadSpu<float> m_hitTolerance;             // 0x68
    hkPadSpu<const hknpBody*> m_body;           // 0x70
};

// src: PC_PDB_2019 (hknpCollisionResult, 0x60 bytes); BodyInfo's empty constructor is its kept copy 0x14001f3a0, reset
// as the stores of hknpClosestHitCollector::reset 0x1400273f0
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() {}

        void reset()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hkUint32 m_bodyId;                           // 0x00 (hknpBodyId)
        hkUint16 m_shapeMaterialId;                  // 0x04 (hknpMaterialId)
        hkUint32 m_shapeKey;                         // 0x08
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;   // 0x0c
        hkPadSpu<hkUint64> m_shapeUserData;          // 0x10
    };

    hknpCollisionResult() { reset(); }

    void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;                       // 0x00
    hkVector4f m_normal;                         // 0x10
    hkPadSpu<float> m_fraction;                  // 0x20
    BodyInfo m_queryBodyInfo;                    // 0x28
    BodyInfo m_hitBodyInfo;                      // 0x40
    int m_queryType;                             // 0x58 (hknpCollisionQueryType::Enum)
    hkPadSpu<hkUint32> m_hitResult;              // 0x5c
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector, 0x20 bytes); the constructor is the body of its kept copy 0x14001f990
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    virtual ~hknpCollisionQueryCollector() {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;                         // 0x08
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// src: PC_PDB_2019 (hknpClosestHitCollector, 0x90 bytes); the constructor, reset and hasHit are the bodies of the kept
// copies 0x14001f8a0, 0x1400273f0 and 0x140027260
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() { reset(); }

    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.reset();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hasHit; }
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_hit;   // 0x20
    hkBool m_hasHit;             // 0x80
};

// src: PC_PDB_2019 (hknpAnyHitCollector: a closest-hit collector with the any-hit hint)
class hknpAnyHitCollector : public hknpClosestHitCollector
{
public:
    hknpAnyHitCollector() { m_hints |= 1; }

    virtual void addHit(const hknpCollisionResult& hit);
};

// src: PC_PDB_2019 (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// The world's read access for a scope (as the verified 0x141f957f0).  src: reasoned name
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// src: PC_PDB_2019 (hknpModifierManager: m_collisionFilter at 0x5e8)
class hknpModifierManager
{
public:
    hkUint8 pad_000[0x5e8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0x5e8
};

// src: PC_PDB_2019 (hknpWorld, 0x6d0 bytes: m_modifierManager at 0x150, m_threadSafetyCheck at 0x690)
class hknpWorld : public hkReferencedObject
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform,
                          hknpCollisionQueryCollector* collector) const;
    void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startPointCollector) const;

    // src: reasoned name (the world's collision filter, read under the world's read access)
    __forceinline hknpCollisionFilter* getCollisionFilter()
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    hkUint8 pad_010[0x150 - 0x10];
    hknpModifierManager* m_modifierManager;          // 0x150
    hkUint8 pad_158[0x690 - 0x158];
    hknpThreadSafetyCheck m_threadSafetyCheck;       // 0x690
};

// src: PC_PDB_2019 (hknpBSWorld); its read and write marks are not in the map
class hknpBSWorld : public hknpWorld
{
public:
    void FUN_141d6d8d0();   // marks the world for reading
    void FUN_141d6d8f0();   // unmarks a read
    void FUN_141d6d8b0();   // unmarks a write
};

// src: PC_PDB_2019 (bhkWorld: spWorldNP at 0x60)
class bhkWorld
{
public:
    hkUint8 pad_000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;   // 0x60
};

// Set on a thread that already holds the physics world (no read mark needed).  src: reasoned name (thread-local bool)
extern __declspec(thread) bool DAT_146a8d539;

// Holds the physics world for reading for its scope (unless the thread already holds it).  src: reasoned name; the
// constructor and destructor are the game's inlined code (as in the verified 0x140d72ae0)
class bhkWorldReadScope
{
public:
    explicit bhkWorldReadScope(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(0)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                pWorld->FUN_141d6d8d0();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~bhkWorldReadScope()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, 0x30 bytes); only SetCollisionFilterInfo (slot 48) is named, the other slots
// are placeholders
class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual bool SetCollisionFilterInfo(CFilter aFilter);   // 0x141d80740

    CFilter GetCollisionFilterInfo() const;   // 0x141d80640

    hkUint8 pad_008[0x28];
};

// src: PC_PDB_2019 (bhkNPCollisionObjectUnlinked: the base of bhkCharacterController)
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
};

// src: PC_PDB_2019 (bhkCharacterController, 0x450 bytes: spShapes at 0x360, fRadius at 0x370; the pure private Impl
// virtuals from slot 49, named where a controller's override has a map name, reasoned names for slots 55 and 64)
class bhkCharacterController : public bhkNPCollisionObjectUnlinked
{
public:
    // src: PC_PDB_2019 (CheckGoodType, 5 bytes)
    struct CheckGoodType
    {
        bool bCheckDangerous;         // 0x0
        bool bCheckActors;            // 0x1
        bool bCheckGround;            // 0x2
        bool bCheckEnvironment;       // 0x3
        bool bUseHitToleranceCheck;   // 0x4
    };

    hknpShape* GetShape() const;   // 0x14082c130
    bool CheckGoodPos(const NiPoint3& arPosition, const CheckGoodType& arCheckType, bool abCastToPoint);

private:
    virtual void unresolved_vfunc_49() = 0;
    virtual void unresolved_vfunc_50() = 0;
    virtual void GetPositionImpl(hkVector4f& arPosition, bool abApplyCenterOffset) const = 0;
    virtual void SetPositionImpl(const hkVector4f& arPosition, bool abApplyCenterOffset, bool abForceWarp) = 0;
    virtual void GetPredictedPositionImpl(hkVector4f& arPosition, bool abApplyCenterOffset) const = 0;
    virtual void unresolved_vfunc_54() = 0;
    virtual void GetTransformImpl(hkTransformf& arTransform) const = 0;
    virtual void SetTransformImpl(const hkTransformf& arTransform) = 0;
    virtual void unresolved_vfunc_57() = 0;
    virtual void unresolved_vfunc_58() = 0;
    virtual bool CheckPenetrationImpl() = 0;
    virtual void unresolved_vfunc_60() = 0;
    virtual void unresolved_vfunc_61() = 0;
    virtual void unresolved_vfunc_62() = 0;
    virtual void SetWorldImpl(bhkWorld* apWorld) = 0;
    virtual bhkWorld* GetWorldImpl() const = 0;

public:
    hkUint8 pad_030[0x360 - 0x30];
    hkRefPtr<hknpShape> spShapes[2];   // 0x360
    float fRadius;                     // 0x370
};

// Unnamed globals of the unit: the closest-points clearance bound, the hit tolerance bound and the closest-points
// query's filter info.  src: reasoned names (data)
extern const float DAT_143853320;
extern const float DAT_143853338;
extern unsigned int DAT_142e3ec9c;
// Havok world scale (game units to Havok units)
extern float DAT_146543df4;

// src: PC_PDB_2019 0x141d98730
bool bhkCharacterController::CheckGoodPos(const NiPoint3& arPosition, const CheckGoodType& arCheckType, bool abCastToPoint)
{
    bool bBlocked = false;
    float fRadius = this->fRadius;
    if (spShapes[0] && spShapes[0]->getType() == hknpShapeType::CAPSULE)
        fRadius = spShapes[0]->m_convexRadius;
    const float fNearDistance = -0.9f * fRadius;
    const float fClearance = fNearDistance > -DAT_143853320 ? fNearDistance : -DAT_143853320;
    const float fTolerance = -fNearDistance > DAT_143853338 ? -fNearDistance : DAT_143853338;
    hknpBSWorld* pWorld = GetWorldImpl() ? GetWorldImpl()->spWorldNP.val() : 0;
    hknpShape* pShape = GetShape();
    if (pWorld && pShape)
    {
        bhkWorldReadScope kReadScope(pWorld);
        unsigned __int64 uiLayers = 0;
        if (arCheckType.bCheckDangerous)
            uiLayers |= 0x1c15000;
        if (arCheckType.bCheckActors)
            uiLayers |= 0x340000100ULL;
        if (arCheckType.bCheckGround)
            uiLayers |= 1ULL << 17;
        if (arCheckType.bCheckEnvironment)
            uiLayers |= 0x9c00220eU;
        CFilter charFilter = GetCollisionFilterInfo();
        hknpClosestPointsQuery goalPositionQuery(*pShape, fClearance);
        hknpBSCustomCollisionFilter customFilter(uiLayers, charFilter);
        goalPositionQuery.m_filterData.m_collisionFilterInfo = DAT_142e3ec9c;
        goalPositionQuery.m_filter = &customFilter;
        hknpAnyHitCollector goalPositionCollector;
        hkTransformf currentTransf;
        GetTransformImpl(currentTransf);
        hkVector4f offsetPos;
        GetPositionImpl(offsetPos, true);
        hkVector4f goalPos;
        goalPos(0) = arPosition.x * DAT_146543df4;
        goalPos(1) = arPosition.y * DAT_146543df4;
        goalPos(2) = arPosition.z * DAT_146543df4;
        goalPos(3) = 0.0f;
        hkTransformf goalTransf = currentTransf;
        goalTransf.getTranslation().sub(offsetPos);
        goalTransf.getTranslation().add(goalPos);
        pWorld->getClosestPoints(goalPositionQuery, goalTransf, &goalPositionCollector);
        bBlocked = goalPositionCollector.hasHit();
        if (abCastToPoint && !goalPositionCollector.hasHit())
        {
            hknpShapeCastQuery pathToGoalQuery(*pShape, currentTransf.getTranslation(), goalTransf.getTranslation());
            pathToGoalQuery.m_filterData.m_collisionFilterInfo = charFilter.uiFilter;
            pathToGoalQuery.m_filter = pWorld->getCollisionFilter();
            if (arCheckType.bUseHitToleranceCheck)
                pathToGoalQuery.m_hitTolerance = fTolerance;
            hknpAnyHitCollector pathToGoalCollector;
            pWorld->castShape(pathToGoalQuery, currentTransf.getRotation(), &pathToGoalCollector, 0);
            bBlocked = pathToGoalCollector.hasHit();
        }
    }
    return !bBlocked;
}
}   // namespace f4m_141d98730
