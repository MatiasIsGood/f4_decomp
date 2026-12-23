// src/f4staging/f4blk_140fd0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

// @f4 0x140fd2080
namespace f4m_140fd2080 {
// src: PC_PDB_2019 0x140fd2080

struct Ref_140fd2080 {
    virtual void Delete(unsigned);
    virtual void slot1();
    virtual void slot2();
    virtual void Release() throw();
    union {
        long refs;
        struct {
            unsigned short count;
            unsigned short flags;
        };
    };
    void Drop() {
        if (flags) {
            long old, next;
            do {
                old = refs;
                next = (old & 0xffff0000) | ((old - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&refs, next, old) != old);
            if ((unsigned short)next == 0)
                Release();
        }
    }
};

inline void Reset(Ref_140fd2080*& ptr) {
    if (ptr)
        ptr->Drop();
    ptr = 0;
}

extern __declspec(thread) int DAT_146a8c9c0;
extern Ref_140fd2080* DAT_145ad6f18;
extern Ref_140fd2080* DAT_145ad6f20;
extern Ref_140fd2080* DAT_145ad6f28;
extern Ref_140fd2080* DAT_145ad6f30;

class Projectile {
public:
    static void FreeCachedCollisionShapes();
};

void Projectile::FreeCachedCollisionShapes() {
    struct ScopedCtx {
        int prev;
        ScopedCtx(int v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
        ~ScopedCtx() { DAT_146a8c9c0 = prev; }
    } ctx(0x37);
    Reset(DAT_145ad6f18);
    Reset(DAT_145ad6f20);
    Reset(DAT_145ad6f28);
    Reset(DAT_145ad6f30);
}
}   // namespace f4m_140fd2080

// @f4 0x140fd22b0
namespace f4m_140fd22b0 {
class NiAVObject;
class bhkNPCollisionObject;

class CFilter {
public:
    uint16_t flagsAndLayer;
    uint16_t systemGroup;

    CFilter() : flagsAndLayer(0), systemGroup(0) {}
    uint16_t GetSystemGroup() const { return systemGroup; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t pad1B[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void VSlot1F();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot2A();
    virtual void VSlot2B();
    virtual void VSlot2C();
    virtual void VSlot2D();
    virtual void VSlot2E();
    virtual void VSlot2F();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot3A();
    virtual void VSlot3B();
    virtual void VSlot3C();
    virtual void VSlot3D();
    virtual void VSlot3E();
    virtual void VSlot3F();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot4A();
    virtual void VSlot4B();
    virtual void VSlot4C();
    virtual void VSlot4D();
    virtual void VSlot4E();
    virtual void VSlot4F();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot5A();
    virtual void VSlot5B();
    virtual void VSlot5C();
    virtual void VSlot5D();
    virtual void VSlot5E();
    virtual void VSlot5F();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot6A();
    virtual void VSlot6B();
    virtual void VSlot6C();
    virtual void VSlot6D();
    virtual void VSlot6E();
    virtual void VSlot6F();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot7A();
    virtual void VSlot7B();
    virtual void VSlot7C();
    virtual void VSlot7D();
    virtual void VSlot7E();
    virtual void VSlot7F();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot8A();
    virtual void VSlot8B();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
    CFilter GetCollisionFilter() const;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

namespace bhkUtilFunctions {
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

struct bhkCollisionFilter {
    uint32_t pad00[7];
    uint32_t uiNextSystemGroup;

    uint32_t GetNewSystemGroup() {
        uiNextSystemGroup = (uiNextSystemGroup + 1) & 0xFFFF;
        if (uiNextSystemGroup == 0) {
            uiNextSystemGroup = 10;
        }
        return uiNextSystemGroup;
    }
};

extern bhkCollisionFilter* DAT_1458e0ad8;

struct SmartPtr_14000ac90 {
    TESObjectREFR* pObject;

    SmartPtr_14000ac90() : pObject(nullptr) {}
    ~SmartPtr_14000ac90() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
};

extern TESObjectREFR* g_handleLookupTable[];
extern uint32_t g_handleAgeTable[];
extern volatile long g_handleSpinLock;
extern void HandleManagerLock();
extern void HandleManagerUnlock();
extern void HandleManagerYield(uint32_t uiSpin);

inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arOut) {
    if (!apHandle) {
        return false;
    }
    unsigned int h = *apHandle;
    if (h == 0) {
        if (arOut.pObject) {
            arOut.pObject->DecRefCount();
            arOut.pObject = nullptr;
        }
        return false;
    }
    uint32_t uiSpins = 0;
    while (_InterlockedCompareExchange(&g_handleSpinLock, 1, 0) != 0) {
        HandleManagerYield(++uiSpins);
    }
    HandleManagerLock();
    uint32_t uiIndex = h & 0x1FFFFF;
    uint32_t uiAge = (h >> 21) & 0x1F;
    TESObjectREFR* pFound = nullptr;
    if (g_handleAgeTable[uiIndex] == uiAge) {
        TESObjectREFR* pCandidate = g_handleLookupTable[uiIndex];
        if (pCandidate && (pCandidate->uiRefCount & 0x3FF) != 0) {
            _InterlockedIncrement(&pCandidate->uiRefCount);
            pFound = pCandidate;
        }
    }
    HandleManagerUnlock();
    _InterlockedExchange(&g_handleSpinLock, 0);
    if (pFound != arOut.pObject) {
        TESObjectREFR* pOld = arOut.pObject;
        arOut.pObject = pFound;
        if (pOld) {
            pOld->DecRefCount();
        }
    } else if (pFound) {
        pFound->DecRefCount();
    }
    return arOut.pObject != nullptr;
}

class Projectile {
public:
    virtual ~Projectile();
    uint64_t unk08[52];
    uint32_t hShooter;

    // src: PC_PDB_2019 0x140fd22b0
    virtual unsigned int GetCollisionGroup() const;
};

unsigned int Projectile::GetCollisionGroup() const {
    uint32_t uiGroup = 0;
    SmartPtr_14000ac90 spshooter;
    uint32_t handle = hShooter;
    ResolveHandle_14000ac90(&handle, spshooter);

    TESObjectREFR* pShooter = spshooter.pObject;
    if (pShooter) {
        NiAVObject* p3D = pShooter->Get3D();
        Actor* pActor = (pShooter->cFormType == 0x41) ? static_cast<Actor*>(pShooter) : nullptr;
        if (pActor && !pActor->IsOnMount()) {
            uiGroup = static_cast<Actor*>(pShooter)->GetCollisionFilter().GetSystemGroup();
        } else if (p3D) {
            bhkNPCollisionObject* pCol = bhkUtilFunctions::FindFirstCollisionObject(p3D);
            if (pCol) {
                uiGroup = pCol->GetCollisionFilterInfo().GetSystemGroup();
            }
        }
    }

    if (uiGroup == 0) {
        uiGroup = DAT_1458e0ad8->GetNewSystemGroup();
    }

    return uiGroup;
}
}   // namespace f4m_140fd22b0

// @f4 0x140fd2690
#pragma push_macro("REFR_VIRTUAL_1")
#pragma push_macro("REFR_VIRTUAL_10")
namespace f4m_140fd2690 {
// Havok Physics (hknp) types used by the projectile sweep (hknpAllHitsCollector's out-of-line destructor is
// 0x140065550, its reset 0x140069620).
class hknpCollisionFilter;
class hknpShape;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline virtual ~hknpAllHitsCollector() { reset(); }

    virtual void reset()
    {
        m_hits.clear();
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hits.getSize() != 0; }
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    void sortHits();

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpBody
{
public:
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[0x10];
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkUint16 m_radiusOfComInWorld;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkInt16 m_motionToBodyRotation[4];
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
    {
        hkVector4f direction;
        direction.setSub(end, start);
        hkVector4f dir;
        dir.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        m_direction = dir;
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ));
        m_invDirection = invDir;
        m_origin = start;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hknpShapeCastQuery(const hknpBody& body, hkVector4fParameter target)
    {
        m_filterData.m_materialId = body.m_materialId;
        m_filterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_filterData.m_userData = body.m_userData;
        m_shape = body.m_shape;
        m_body = &body;
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_ray.setEndPoints(body.getTransform().getTranslation(), target);
    }

    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint8 m_state[0x10];
};

// Holds read access to a world's thread-safety check for the lifetime of the scope.
struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifiers[0x5e8];
    hknpCollisionFilter* m_collisionFilter;
};

class hknpWorld
{
public:
    __forceinline hknpCollisionFilter* getCollisionFilter() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startPointCollector) const;

    hkUint8 m_header[0x150];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_data[0x538];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// Bethesda's Havok wrappers.
class bhkWorld
{
public:
    hkUint8 m_object[0x60];
    hknpWorld* pWorld;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class hknpAllHitsCollector;

#define REFR_VIRTUAL_1(n) virtual void VirtualSlot##n();
#define REFR_VIRTUAL_10(n) REFR_VIRTUAL_1(n##0) REFR_VIRTUAL_1(n##1) REFR_VIRTUAL_1(n##2) REFR_VIRTUAL_1(n##3) REFR_VIRTUAL_1(n##4) REFR_VIRTUAL_1(n##5) REFR_VIRTUAL_1(n##6) REFR_VIRTUAL_1(n##7) REFR_VIRTUAL_1(n##8) REFR_VIRTUAL_1(n##9)

// TESObjectREFR: the vftable of its TESForm base (slots 0-197 are not named here) and the parent cell.
class TESObjectREFR
{
public:
    REFR_VIRTUAL_10(00) REFR_VIRTUAL_10(01) REFR_VIRTUAL_10(02) REFR_VIRTUAL_10(03) REFR_VIRTUAL_10(04)
    REFR_VIRTUAL_10(05) REFR_VIRTUAL_10(06) REFR_VIRTUAL_10(07) REFR_VIRTUAL_10(08) REFR_VIRTUAL_10(09)
    REFR_VIRTUAL_10(10) REFR_VIRTUAL_10(11) REFR_VIRTUAL_10(12) REFR_VIRTUAL_10(13) REFR_VIRTUAL_10(14)
    REFR_VIRTUAL_10(15) REFR_VIRTUAL_10(16) REFR_VIRTUAL_10(17) REFR_VIRTUAL_10(18)
    REFR_VIRTUAL_1(190) REFR_VIRTUAL_1(191) REFR_VIRTUAL_1(192) REFR_VIRTUAL_1(193)
    REFR_VIRTUAL_1(194) REFR_VIRTUAL_1(195) REFR_VIRTUAL_1(196) REFR_VIRTUAL_1(197)

    void SetLocationOnReference(const NiPoint3& arPos);

    hkUint8 pFormData[0xb0];
    TESObjectCELL* pParentCell;
    hkUint8 kData[0xb0];
};

class Projectile : public TESObjectREFR
{
public:
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    REFR_VIRTUAL_10(20) REFR_VIRTUAL_10(21)
    REFR_VIRTUAL_1(220) REFR_VIRTUAL_1(221) REFR_VIRTUAL_1(222) REFR_VIRTUAL_1(223) REFR_VIRTUAL_1(224)
    REFR_VIRTUAL_1(225) REFR_VIRTUAL_1(226) REFR_VIRTUAL_1(227) REFR_VIRTUAL_1(228)

    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);
    void SetPosition(const NiPoint3& arPos);
    void Kill();

protected:
    virtual bool HandleHits(const hknpAllHitsCollector& arCollector, const NiPoint3& arFrom, const NiPoint3& arTo);

public:
    NiPointer<bhkNPCollisionObject> spCollisionObject;
    void* spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    hkUint8 kProjectileData[0xbc];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
};

float FUN_14010d960(NiPoint3* apVector);

extern const float DAT_145ad6ef8;
extern const __m128 DAT_145ad6f50;
extern NiPoint3 DAT_1459db780;
extern NiPoint3 DAT_1459db790;

// src: PC_PDB_2019 0x140fd2690
void Projectile::Move(const NiPoint3& arFrom, const NiPoint3& arTo)
{
    hknpAllHitsCollector col;
    if (spCollisionObject)
    {
        SetPosition(arFrom);
        if (pParentCell)
        {
            bhkWorld* pWorld = pParentCell->GetbhkWorld();
            if (pWorld)
            {
                hkRotationf rot;
                rot.setIdentity();
                hkVector4f toHk;
                toHk(0) = arTo.x * DAT_145ad6ef8;
                toHk(1) = arTo.y * DAT_145ad6ef8;
                toHk(2) = arTo.z * DAT_145ad6ef8;
                toHk(3) = 0.0f;
                const hknpBody* pBody = spCollisionObject->GetBody();
                hknpShapeCastQuery query(*pBody, toHk);
                query.m_filter = pWorld->pWorld->getCollisionFilter();
                pWorld->pWorld->castShape(query, rot, &col, 0);
            }
        }
    }

    NiPoint3 kDirection;
    kDirection.x = arTo.x - arFrom.x;
    kDirection.y = arTo.y - arFrom.y;
    kDirection.z = arTo.z - arFrom.z;
    MovementDirection = kDirection;
    fMovementDelta = FUN_14010d960(&MovementDirection);
    fDistanceMoved += fMovementDelta;

    if (col.hasHit())
    {
        col.sortHits();
        if (!HandleHits(col, arFrom, arTo))
        {
            return;
        }
    }

    if (IsMissileProjectile() || IsGrenadeProjectile())
    {
        if (DAT_1459db780.x > DAT_1459db790.x)
        {
            if (!(arTo.x <= DAT_1459db780.x && arTo.y <= DAT_1459db780.y && arTo.z <= DAT_1459db780.z &&
                  !(arTo.x < DAT_1459db790.x) && !(arTo.y < DAT_1459db790.y) && !(arTo.z < DAT_1459db790.z)))
            {
                Kill();
                return;
            }
        }
    }

    SetPosition(arTo);
    {
        hkVector4f ptpos;
        if (spCollisionObject && spCollisionObject->GetBody())
        {
            ptpos.m_quad = _mm_mul_ps(spCollisionObject->GetBody()->getTransform().getTranslation().m_quad, DAT_145ad6f50);
        }
        SetLocationOnReference(reinterpret_cast<const NiPoint3&>(ptpos));
    }
}
}   // namespace f4m_140fd2690
#pragma pop_macro("REFR_VIRTUAL_1")
#pragma pop_macro("REFR_VIRTUAL_10")

// @f4 0x140fd2b20
namespace f4m_140fd2b20 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
};
class NiAVObject {
public:
  char objectData[0x30];
  NiTransform local;
};
class Actor;
class Projectile;
class PlayerCharacter;
class Actor {
public:
  struct Methods {
    void *preceding[199];
    float (*heading)(Actor *);
  };
  Methods *methods;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *DAT_145aa4388;
extern unsigned DAT_145aa4390;
struct Camera {
  char state[64];
  int mode;
};
extern Camera *DAT_1458e2a30;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct HeapScope {
  unsigned previous;
  HeapScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 106; }
  ~HeapScope() { DAT_146a8c9c0 = previous; }
};
extern NiAVObject *FUN_140fd0e20(const Projectile *);
extern float FUN_140d98240(const Actor *);
extern bool FUN_140024370(const Actor *);
extern float FUN_140db6ec0(const Actor *);
extern void FUN_140efe680(PlayerCharacter *, Projectile *, NiAVObject *,
                          float &, float &, NiPoint3 *, float, float);
extern void FUN_141b92840(NiMatrix3 *, float, float, float);
class Projectile {
public:
  struct Methods {
    void *preceding[140];
    NiAVObject *(*get3D)(Projectile *);
  };
  Methods *methods;
  char reference[184];
  NiPoint3 angle;
  float angleAlign;
  NiPoint3 position;
  char runtime[204];
  unsigned hShooter;
  char motion[180];
  unsigned __int64 uiFlags;
  bool flag(unsigned __int64 n) const {
    return static_cast<unsigned char>(uiFlags >> n) & 1;
  }
  void AimProjectile();
};
// src: PC_PDB_2019 0x140fd2b20
void Projectile::AimProjectile() {
  HeapScope scope;
  if (flag(2) && !flag(3) && DAT_1458e2a30->mode != 1 && !flag(17))
    return;
  NiAVObject *fire = FUN_140fd0e20(this);
  if (fire) {
    if (flag(21) && hShooter == DAT_145aa4390) {
      float looking = FUN_140d98240(DAT_145aa4388);
      float heading = FUN_140024370(DAT_145aa4388)
                          ? FUN_140db6ec0(DAT_145aa4388)
                          : DAT_145aa4388->methods->heading(DAT_145aa4388);
      FUN_140efe680(DAT_145aa4388, this, fire, angle.z, angle.x, &position,
                    heading, looking);
    }
    if (!flag(17)) {
      NiAVObject *obj = methods->get3D(this);
      if (obj) {
        obj->local.translate = position;
        NiMatrix3 rot;
        FUN_141b92840(&rot, angle.z, angle.x, angle.y);
        obj->local.rotate = rot;
      }
    }
  }
}
}   // namespace f4m_140fd2b20
