// src/f4staging/f4blk_140fb0000_a_f4_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"

// @f4 0x140fba040
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140fba040 {
// src: PC_PDB_2019 0x140fba040  GrenadeProjectile::Handle3DLoaded (Game/Ai/Combat/GrenadeProjectile.cpp)
// src: skyrim_decomp reconstruction/skyrim_shared/refs/GrenadeProjectile_7ecca0.cpp:8 (flag block, TestBit)
// src: PC_PDB_2019 layouts: GrenadeProjectile, Projectile, bhkPickData, hknpAllHitsCollector,
//      hknpCollisionQueryCollector, hknpCollisionResult, IMovementState (slot 16), OBJ_REFR, BGSProjectileData
// Havok inline members are HK_FORCE_INLINE in the Havok SDK, written here as __forceinline.
#define NIPOINT3A_SPECIAL_MEMBERS

class bhkWorld;
class hknpBSWorld : public hkReferencedObject {};

class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    unsigned int uiFilter;
};

struct hknpBodyIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};
struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> {};
struct hknpCollisionQueryType { enum Enum { UNDEFINED = 0 }; };

// size 0x60
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;   // HK_REAL_MAX
        m_queryBodyInfo.m_bodyId.m_value = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId.m_value = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

// size 0x20
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    __forceinline hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// size 0x3f0
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    virtual __forceinline ~hknpAllHitsCollector() { reset(); }
    virtual __forceinline void reset()
    {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

// size 0xe0
class bhkPickData
{
public:
    enum COLLECTOR_TYPE { COLLECTOR_ALL_HITS = 0 };

    bhkPickData(CFilter aFilter, const NiPoint3A& arStart, const NiPoint3A& arEnd);
    __forceinline ~bhkPickData() {}   // body = the game's kept copy 0x1400203f0 (spCastWorld release)

    unsigned char npCastQuery[0x60];   // hknpRayCastQuery
    unsigned char npResult[0x60];      // hknpRayCastQueryResult
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct BGSProjectileData
{
    unsigned int iFlags;
};

class BGSProjectile
{
public:
    unsigned char pad_0000[0xc0];
    BGSProjectileData Data;
};

struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID();
    virtual void DoGetPathingLocation(void* arLocation);
    virtual void DoGetLocation(NiPoint3& arLocation);
    virtual void DoGetEulerAngles(NiPoint3& arAngles);
    virtual float DoGetMovementSpeed();
    virtual float DoGetAnimationSpeed();
    virtual float DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed);
    virtual void DoGetMovementRotation(NiPoint3& arRotation);
    virtual bool DoGetCurrentMaxSpeeds(void* arSpeeds);
    virtual float DoGetMovementRadius();
    virtual float DoGetMovementWidth();
    virtual float DoGetMovementLength();
    virtual float DoGetMovementHeight();
    virtual float DoGetMovementPitch();
    virtual float DoGetLookingHeight();
};

class PlayerCharacter
{
public:
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    unsigned char pad_0000[0xb8];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char pad_00f0[0x38];
    IMovementState actorState;   // Actor's ActorState base at 0x128
};

extern unsigned int DAT_145aa4390;       // the player's handle
extern PlayerCharacter* DAT_145aa4388;   // the player

class Projectile
{
public:
    BGSProjectile* GetProjectileBase() const;
    void GetCollisionFilter(CFilter& arFilter) const;
    static bool ProcessTargetPick(bhkPickData& arPickData, Projectile* apProjectile);

    unsigned char pad_0000[0xb8];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char pad_00f0[0x20];
};

class GrenadeProjectile : public Projectile
{
public:
    void Handle3DLoaded();
    void Track();

    unsigned char pad_0110[0x98];
    unsigned int hShooter;
    unsigned int hDesiredTarget;
    unsigned char pad_01b0[0x88];
    void* WeaponSource;       // BGSObjectInstanceT<TESObjectWEAP>::pObject
    void* WeaponSourceData;   // BGSObjectInstanceT<TESObjectWEAP>::pInstanceData
    unsigned char pad_0248[0x18];
    unsigned __int64 uiFlags;
};

template <class T>
inline bool TestBit(T aValue, int aiBit)
{
    return (aValue >> aiBit) & 1;
}

void GrenadeProjectile::Handle3DLoaded()
{
    Track();
    uiFlags |= 4;
    if (TestBit(uiFlags, 10)) {
        uiFlags |= 2;
    }
    if (TestBit(GetProjectileBase()->Data.iFlags, 1) && !TestBit(GetProjectileBase()->Data.iFlags, 2)) {
        uiFlags |= 0x2000;
    } else {
        uiFlags &= ~0x2000ull;
    }
    uiFlags |= 0x8000;

    if (hShooter == DAT_145aa4390 && WeaponSource && pParentCell && pParentCell->GetHavokWorld()) {
        CFilter filter;
        hknpAllHitsCollector collector;
        GetCollisionFilter(filter);

        // NiPoint3A is 16-byte aligned in the game (OBJ_REFR is 0x30 in the PDB); the kit header does not say so yet
        __declspec(align(16)) NiPoint3A offset;
        offset.z = DAT_145aa4388->actorState.DoGetLookingHeight();
        offset.x = 0.0f;
        offset.y = 0.0f;
        __declspec(align(16)) NiPoint3A start;
        start = DAT_145aa4388->data.Location;
        start += offset;

        bhkPickData pd(filter, start, data.Location);
        pd.pnpCollector = &collector;
        pd.eCollectorType = bhkPickData::COLLECTOR_ALL_HITS;
        if (DAT_145aa4388->GetParentCell()->GetHavokWorld()->PickObject(pd)) {
            ProcessTargetPick(pd, this);
        }
    }
}
}   // namespace f4m_140fba040
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
