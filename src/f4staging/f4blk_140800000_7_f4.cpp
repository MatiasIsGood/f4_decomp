// src/f4staging/f4blk_140800000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x140807ab0
namespace f4m_140807ab0 {
// src: PC_PDB_2019 0x140807ab0 (Shared/Animation/BGSFootIkRaycastInterfaceDB.cpp)
// Under the cached-character lock, visits every behaviour graph of the reference's animation graph manager to read
// its foot IK graph variables (sync, cast results, enable) into the caller's flags.

// BSSpinLock CachedCharacterMapLockS (not bound yet)
extern BSSpinLock DAT_145a58808;

// src: PC_PDB_2019 (AnimationSystemUtils::VisithkbGraphFunctor<F>)
template <class F>
struct VisithkbGraphFunctor
{
    F* pFunctor;
};

class BSAnimationGraphManager;

// The query functor (anonymous namespace in the original): where to cache and the flags to fill.
struct QueryFootIKGraphVarFunctor
{
    void* pCharacterCastMap;      // 00 BGSFootIkRaycastInterfaceDB::CharacterCastM
    void* pCachedRaycastArray;    // 08 BGSFootIkRaycastInterfaceDB::CachedRaycastA
    bool* pbSync;                 // 10
    bool* pbCastResults;          // 18
    bool* pbFootIKEnable;         // 20
};

// src: PC_PDB_2019 (BSAnimationGraphManager, reduced)
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    // ForEachAnimationGraph<VisithkbGraphFunctor<QueryFootIKGraphVarFunctor> >
    void FUN_140808920(VisithkbGraphFunctor<QueryFootIKGraphVarFunctor>& arFunctor);

    volatile long uiRefCount;     // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const void* arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abFlag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced: the animation graph holder base)
class TESObjectREFR
{
public:
    IAnimationGraphManagerHolder* GetAnimationGraphManagerHolder() { return (IAnimationGraphManagerHolder*)((char*)this + 0x48); }
};

// src: PC_PDB_2019 (BGSFootIkRaycastInterfaceDB)
class BGSFootIkRaycastInterfaceDB
{
public:
    void QueryFootIKGraphVar(TESObjectREFR& arRefr, bool& arbSync, bool& arbCastResults, bool& arbFootIKEnable);

    void* vtable;                     // 00 BSIFootIkRaycastInterfaceDB
    void* pSingletonPad;              // 08 BSTSingletonSDM
    char CharacterCastM[0x30];        // 10
    char CachedRaycastA[0x18];        // 40
};

void BGSFootIkRaycastInterfaceDB::QueryFootIKGraphVar(TESObjectREFR& arRefr, bool& arbSync, bool& arbCastResults, bool& arbFootIKEnable)
{
    BSAutoLock<BSSpinLock> lock(DAT_145a58808);
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (arRefr.GetAnimationGraphManagerHolder()->GetAnimationGraphManagerImpl(spManager))
    {
        QueryFootIKGraphVarFunctor query = { CharacterCastM, CachedRaycastA, &arbSync, &arbCastResults, &arbFootIKEnable };
        VisithkbGraphFunctor<QueryFootIKGraphVarFunctor> visitor = { &query };
        spManager->FUN_140808920(visitor);
    }
}
}   // namespace f4m_140807ab0

// @f4 0x140807f10
namespace f4m_140807f10 {
// Layouts carry only what this function touches; offsets are real.
// The field named uiUnknown50: meaning unknown.

extern float DAT_145a587d8;  // fBS2HkScaleSC (game-to-Havok scale)

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h and hkcdRay.inl
struct hkcdRay
{
    __forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end,
                                    hkSimdFloat32Parameter fraction = hkSimdFloat32::getConstant(HK_QUADREAL_1));

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction,
                                        hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay::setEndPoints(hkVector4fParameter start, hkVector4fParameter end,
                                         hkSimdFloat32Parameter fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = start;
}

// src: PDB 1.10.155 (the Bethesda physics world: its base)
class hknpBSWorld : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the filter wrapper: its one word and the constructor)
class CFilter
{
public:
    CFilter(unsigned int iV) { uiFilter = iV; }

    unsigned int uiFilter;
};

// src: PDB 1.10.155 (struct, presets)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct, presets)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

class hknpCollisionFilter;

// src: PDB 1.10.155 (struct, member, the defaults)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (the ray cast query: its base, the ray and the flags word at 0x50)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery()
    {
        m_flags = 0;
    }

    hkcdRay m_ray;
    uint32_t m_flags;
};

// src: PDB 1.10.155 (struct, enum)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (the ray cast query result: its base)
struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR (HK_FORCE_INLINE in the SDK): frees sizeof(this class), size parameter unnamed
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpCollisionQueryCollector)); } }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpClosestHitCollector.h (+ .inl: HK_FORCE_INLINE
// constructor calls reset(); HK_DECLARE_CLASS_ALLOCATOR)
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpClosestHitCollector)); } }
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    __forceinline hknpClosestHitCollector() { reset(); }
    virtual ~hknpClosestHitCollector() {}

    virtual void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); m_hit.clear(); m_hasHit = false; }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

// src: PDB 1.10.155 (the pick data: its members at their offsets, the collector type enumeration, the constructor, HasHit and GetHitFraction)
class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        ALL_HIT = 0,
        CLOSEST_HIT = 1,
        ALL_HIT_TEMP = 2,
        INVALID = 3
    };

    bhkPickData(CFilter aiFilter, const hkVector4f& arFrom, const hkVector4f& arTo) :
        CustomCollideLayers(0),
        pnpCollector(0),
        eCollectorType(INVALID),
        IncrementPickTime(true),
        AllowFailedPicks(true),
        bPickFailed(false)
    {
        npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
        npCastQuery.m_ray.setEndPoints(arFrom, arTo);
    }

    bool HasHit() const;
    float GetHitFraction() const;

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// src: PDB 1.10.155 (the world: PickObject)
class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);
};

namespace
{
    // src: PDB 1.10.155 (the foot IK collector: its closest hit base, the world pointer and addHit)
    class hknpBSFootIKCollector : public hknpClosestHitCollector
    {
    public:
        hknpBSFootIKCollector(bhkWorld* apWorld) : pWorld(apWorld) {}
        virtual void addHit(const hknpCollisionResult& hit);

        bhkWorld* pWorld;
    };
}

class TESObjectREFR;

template<int iIndexBits, int iAgeBits> class BSUntypedPointerHandle;

// src: PDB 1.10.155 (the untyped handle: its bits and the copy constructor; a private stand-in)
template<> class BSUntypedPointerHandle<21, 5>
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (the pointer handle: its base and the copy constructor taken by value at the call; a private stand-in)
template<class THandleRef, class THandleBase> class BSPointerHandle : public THandleBase
{
public:
    BSPointerHandle(const BSPointerHandle<THandleRef, THandleBase>& arHandle) : THandleBase(arHandle) {}
};

// src: PDB 1.10.155 (the spatial query interface: its virtual slots and castRay)
class hkbSpatialQueryInterface
{
public:
    virtual ~hkbSpatialQueryInterface();
    virtual void unk08();
    virtual hkBool castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS, float& arHitFractionOut,
                           hkVector4f& arNormalWSOut) = 0;
};

// src: PDB 1.10.155 (the cached ray data: its members at their offsets, castRay and ExtractCastInfo)
class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    virtual hkBool castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS, float& arHitFractionOut,
                           hkVector4f& arNormalWSOut);
    void ExtractCastInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefr);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;
    bhkWorld* pWorld;
    unsigned int uiGroup;
    bool bUseWorldRaycast;
    bool bFree;
    bool bGraphSynced;
    bool bGraphCastResults;
    bool bGraphFootIKEnable;
};

// src: PC_PDB_2019 0x140807f10
hkBool CachedRaycastData::castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS, float& arHitFractionOut,
                                  hkVector4f& arNormalWSOut)
{
    ExtractCastInfo(hRefr);

    hkSimdFloat32 scale = hkSimdFloat32::fromFloat(DAT_145a587d8);
    hkVector4f from;
    from.setMul(arFromWS, scale);
    hkVector4f to;
    to.setMul(arToWS, scale);

    bhkPickData pickData(CFilter(uiGroup << 16), from, to);
    pickData.CustomCollideLayers = 0x8002200e;
    if (pWorld)
    {
        hknpBSFootIKCollector castCollector(pWorld);
        pickData.pnpCollector = &castCollector;
        pickData.eCollectorType = bhkPickData::CLOSEST_HIT;
        pWorld->PickObject(pickData);
    }

    bool bHit = pickData.HasHit();
    if (bHit)
    {
        if (pickData.npResult.m_normal.dot<3>(hkVector4f(0.0f, 0.0f, 1.0f, 0.0f)).getReal() > 0.0f)
        {
            arHitFractionOut = pickData.GetHitFraction();
            arNormalWSOut = pickData.npResult.m_normal;
            arNormalWSOut.normalize<3>();
        }
        else
        {
            bHit = false;
        }
    }

    bGraphCastResults = bGraphCastResults || bHit;
    return bHit;
}
}   // namespace f4m_140807f10
