// src/f4staging/f4blk_140fb0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140fb7850
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140fb7850 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    __forceinline void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction) {
        hkVector4f delta;
        delta.setSub(end, start);
        setDirection(delta, fraction, this);
        m_origin = start;
    }
    static __forceinline void setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray) {
        hkVector4f dir;
        dir.setXYZ_W(direction, fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        ray->m_direction = dir;
        ray->m_invDirection = inv;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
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
    hknpRayCastQuery() { m_flags = 0; }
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
        m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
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
struct hknpRayCastQueryResult : public hknpCollisionResult {};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    void addHit(const hknpCollisionResult&);
    bool hasHit() const;
    int getNumHits() const;
    const hknpCollisionResult* getHits() const;
    hkInplaceArray<hknpCollisionResult, 10> m_hits;

    __forceinline hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() throw() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3& operator-=(const NiPoint3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
};

class CFilter {
public:
    CFilter() {}
    explicit CFilter(unsigned v) : value(v) {}
    unsigned short GetGroup() const { return static_cast<unsigned short>(value >> 16); }
    void SetGroup(unsigned short g) { value = (static_cast<unsigned>(g) << 16) | (value & 0xffff); }
    unsigned value;
};

extern float DAT_145ad6d34;

class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<hkReferencedObject> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;

    bhkPickData() : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}
    ~bhkPickData() throw() {}
    void SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd) {
        hkVector4f end;
        end(0) = arEnd.x * DAT_145ad6d34;
        end(1) = arEnd.y * DAT_145ad6d34;
        end(2) = arEnd.z * DAT_145ad6d34;
        end(3) = 0;
        hkVector4f start;
        start(0) = arStart.x * DAT_145ad6d34;
        start(1) = arStart.y * DAT_145ad6d34;
        start(2) = arStart.z * DAT_145ad6d34;
        start(3) = 0;
        npCastQuery.m_ray.setEndPoints(start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void SetFilter(CFilter aFilter) { npCastQuery.m_filterData.m_collisionFilterInfo = aFilter.value; }
    void SetCollector(hknpAllHitsCollector* apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 0;
    }
    float GetHitFraction() const throw();
};

class BSFixedString;
class TESObjectCELL;
class bhkWorld;
class BGSProjectile {
public:
    char pad00[0xcc];
    float fRange;
};
class IAnimationGraphManagerHolder {
public:
    void* vtable;
};
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned uiRefCount;
};
class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor* AsActor() { return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }
};
class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const throw();
};
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned iBits;
};
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

class Projectile {
public:
    virtual ~Projectile();
    char pad08[0x40];
    IAnimationGraphManagerHolder animHolder;
    char pad50[0x68];
    TESObjectCELL* pParentCell;
    NiPoint3A angle;
    NiPoint3A location;
    char padE0[0xc8];
    ObjectRefHandle hShooter;
    char pad1ac[0x74];
    float fRange;
    char pad224[0x30];
    float fDistanceMoved;
    char pad258[0x18];

protected:
    virtual bool RunTargetPick();
};
class FlameProjectile : public Projectile {
public:
    float fExpirationTimer;
    float fConeAngle;

protected:
    virtual bool RunTargetPick();
};

extern bhkWorld* FUN_1403b49a0(const TESObjectCELL*) throw();
extern void FUN_1424e9b50(const NiPoint3&, NiPoint3&) throw();
extern int FUN_140fd2290(const Projectile*) throw();
extern float FUN_141b12f80() throw();
extern BGSProjectile* FUN_140fce280(const Projectile*) throw();
extern void FUN_140fcecf0(NiPoint3*, int, const NiPoint3&, float, float, float, float, float) throw();
extern bool FUN_141d70640(bhkWorld*, bhkPickData&) throw();
extern bool FUN_140fcfaf0(bhkPickData&, Projectile*) throw();
extern float FUN_141d72ff0(const bhkPickData*) throw();
extern bool FUN_14081d410(IAnimationGraphManagerHolder*, const BSFixedString&, float) throw();
extern BSFixedString DAT_1458d5258;

// src: PC_PDB_2019 0x140fb7850
bool FlameProjectile::RunTargetPick()
{
    bhkWorld* pWorld = pParentCell ? FUN_1403b49a0(pParentCell) : 0;
    if (!pWorld)
        return false;

    NiPoint3 pickPoints[4];
    bool bResult = false;
    bhkPickData pd;
    NiPoint3 origin = location;
    NiPoint3 direction;
    NiPointer<TESObjectREFR> spshooter;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ObjectRefHandle(hShooter), spshooter);
    Actor* pActor = spshooter ? spshooter->AsActor() : 0;
    FUN_1424e9b50(angle, direction);
    if (pActor)
        origin -= direction * 64.0f;

    CFilter filter(FUN_140fd2290(this) | 0x60000);
    if (pActor)
        filter.SetGroup(pActor->GetCollisionFilter().GetGroup());

    FUN_140fcecf0(pickPoints, 3, origin, angle.z, angle.x, fConeAngle, FUN_140fce280(this)->fRange, FUN_141b12f80());
    float fMaxRange = fRange;
    pickPoints[3] = origin + direction * (fMaxRange - fDistanceMoved);
    pd.SetFilter(filter);
    float fClosest = fMaxRange;
    for (unsigned i = 0; i < 4; ++i) {
        pd.SetStartEnd(origin, pickPoints[i]);
        hknpAllHitsCollector collector;
        pd.SetCollector(&collector);
        if (FUN_141d70640(pWorld, pd) && FUN_140fcfaf0(pd, this)) {
            bResult = true;
            float fDistance = FUN_141d72ff0(&pd) * (pickPoints[i] - origin).Length();
            if (fClosest >= fDistance)
                fClosest = fDistance;
        }
    }
    if (fMaxRange > 0.0f)
        FUN_14081d410(&animHolder, DAT_1458d5258, fClosest / fMaxRange);
    return bResult;
}
}   // namespace f4m_140fb7850
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
