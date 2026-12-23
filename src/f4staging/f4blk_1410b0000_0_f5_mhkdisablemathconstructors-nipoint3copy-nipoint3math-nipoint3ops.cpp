// src/f4staging/f4blk_1410b0000_0_f5_mhkdisablemathconstructors-nipoint3copy-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "Setting.h"
#include <math.h>

// @f4 0x1410b0dc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1410b0dc0 {
// src: PC_PDB_2019 0x1410b0dc0
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS


enum COL_LAYER
{
    COL_LAYER_UNKNOWN000 = 0,
};

class hknpBSWorld;
class NiAVObject;

// src: PC_PDB_2019 0x1410b0dc0
struct CFilter
{
    unsigned int uiFilter;
};

// src: PC_PDB_2019 0x1410b0dc0
class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld; // 0x60
};

// src: PC_PDB_2019 0x1410b0dc0
class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

// src: PC_PDB_2019 0x1410b0dc0
struct LOADED_REF_DATA
{
    uint8_t pad00[0x20];
    uint16_t usFlags; // 0x20
};

// src: PC_PDB_2019 0x1410b0dc0
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    static TESObjectREFR* GetPlayerReference() { return pPlayerRefr; }

    bool HasLoadedDataFlag(unsigned int auiFlag) const
    {
        if (pLoadedData)
            return (pLoadedData->usFlags & auiFlag) != 0;
        return false;
    }

    uint8_t pad08[0xB0];
    TESObjectCELL* pParentCell; // 0xB8
    uint8_t padC0[0x30];
    LOADED_REF_DATA* pLoadedData; // 0xF0

private:
    static TESObjectREFR* pPlayerRefr;
};

// src: PC_PDB_2019 0x1410b0dc0
class Actor : public TESObjectREFR
{
public:
    unsigned int GetCurrentCollisionGroup() const;
};

// src: PC_PDB_2019 0x1410b0dc0
struct BGSProjectileData
{
    unsigned int iFlags; // 0x0
    float fGravity;      // 0x4
    uint8_t pad08[0x38];
    float fForce;        // 0x40
};

// src: PC_PDB_2019 0x1410b0dc0
class BGSProjectile
{
public:
    COL_LAYER GetCollisionLayer() const;
    bool CollidesWithSmallTransparentLayer() const;

    uint8_t pad00[0xC0];
    BGSProjectileData Data; // 0xC0
};

// src: PC_PDB_2019 0x1410b0dc0
class bhkCollisionFilter
{
public:
    uint8_t pad00[0x1A0];
    uint64_t LayerBitfields[0x40]; // 0x1A0
};

// bhkCollisionFilter singleton instance
extern bhkCollisionFilter* DAT_1458e0ad8;
// World-to-Havok unit scale factor (fBS2HkScaleSC)
extern const float DAT_145ad87e0;
// Ballistic gravity scale factor
extern float DAT_145ad87c0;
// Ballistic projectile path pick segment counts
extern SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments;
extern SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer;
// NI_HALF_PI
extern const float DAT_1437cd124;

// src: PDB 1.10.155
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155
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

// src: PDB 1.10.155
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155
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

// src: PDB 1.10.155
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() : m_flags(0) {}

    hkcdRay m_ray;    // 0x20
    hkUint32 m_flags; // 0x50
};

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
};

// src: PDB 1.10.155; Havok 2014.1.0 SDK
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
        m_fraction = 3.40282e+38f; // HK_REAL_MAX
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

// src: Havok 2014.1.0 SDK, hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, hknpClosestHitCollector.h
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestHitCollector() {}

    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.clear();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

// src: PC_PDB_2019 0x1410b0dc0
class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    ProjectileLOSCollector(const hknpBSWorld* apWorld, float afForce);
    virtual void addHit(const hknpCollisionResult& arResult);

    const hknpBSWorld* pWorld; // 0x90
    float fProjectileForce;    // 0x98
};

// Havok 2014.1.0 SDK hkcdRay::setEndPoints
inline void SetRayEndPoints(hkcdRay& arRay, hkVector4fParameter aStart, hkVector4fParameter aEnd)
{
    hkVector4f d;
    d.setSub(aEnd, aStart);
    d.setXYZ_W(d, hkVector4f::getConstant<HK_QUADREAL_1>());
    d.zeroIfTrue(d.equalZero());
    arRay.m_direction = d;
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
    invDirection.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    arRay.m_invDirection = invDirection;
    arRay.m_origin = aStart;
}

inline hkVector4f NiPoint3ToHkVector(const NiPoint3& arPoint)
{
    hkVector4f kVector;
    kVector.m_quad.m128_f32[0] = arPoint.x * DAT_145ad87e0;
    kVector.m_quad.m128_f32[1] = arPoint.y * DAT_145ad87e0;
    kVector.m_quad.m128_f32[2] = arPoint.z * DAT_145ad87e0;
    kVector.m_quad.m128_f32[3] = 0.0f;
    return kVector;
}

// src: PC_PDB_2019 0x1410b0dc0
class bhkPickData
{
public:
    bhkPickData() : bFlag0DC(true), bFlag0DD(true), bFlag0DE(false) {}

    void SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd)
    {
        SetRayEndPoints(RayCastQuery.m_ray, NiPoint3ToHkVector(arStart), NiPoint3ToHkVector(arEnd));
    }

    float GetHitFraction() const;

    hknpRayCastQuery RayCastQuery;           // 0x0
    hknpCollisionResult Result;              // 0x60
    hkRefPtr<hkReferencedObject> spShape;    // 0xC0
    uint64_t uiCustomCollideLayers;          // 0xC8
    hknpCollisionQueryCollector* pCollector; // 0xD0
    unsigned int eCollectorType;             // 0xD8
    bool bFlag0DC;
    bool bFlag0DD;
    bool bFlag0DE;
};

// src: PC_PDB_2019 0x1410b0dc0
class CombatUtilities
{
public:
    static bool CalculateProjectileLOS(Actor* apActor, BGSProjectile* apProjectile, float afProjectileSpeed,
                                       const NiPoint3& arStartLocation, const NiPoint3& arTargetedPoint,
                                       NiPoint3* apHitLocation, TESObjectREFR** apRefHit, float* apDistanceFraction);
    static NiAVObject* CalculateProjectileLOS(Actor* apActor, BGSProjectile* apProjectile, bhkPickData& arPickData);
};

// Checks whether a straight or ballistic projectile path from arStartLocation to arTargetedPoint is unobstructed,
// outputting the hit reference, hit location, and path fraction if blocked.
bool CombatUtilities::CalculateProjectileLOS(Actor* apActor, BGSProjectile* apProjectile, float afProjectileSpeed,
                                             const NiPoint3& arStartLocation, const NiPoint3& arTargetedPoint,
                                             NiPoint3* apHitLocation, TESObjectREFR** apRefHit,
                                             float* apDistanceFraction)
{
    NiAVObject* pHitObject = 0;
    if (apActor->pParentCell && apActor->pParentCell->GetbhkWorld())
    {
        hknpBSWorld* pHavokWorld = apActor->pParentCell->GetbhkWorld()->pWorld;
        if (pHavokWorld)
        {
            CFilter kFilter;
            kFilter.uiFilter = 6;
            COL_LAYER eLayer = apProjectile ? apProjectile->GetCollisionLayer() : (COL_LAYER)6;
            uint64_t uiFilter = DAT_1458e0ad8->LayerBitfields[eLayer];
            uiFilter |= 1ULL << 30;
            uiFilter &= ~(apProjectile && apProjectile->CollidesWithSmallTransparentLayer() ? 0x1C15160ULL : 0x15C15160ULL);

            if (apActor->HasLoadedDataFlag(1))
                kFilter.uiFilter = apActor->GetCurrentCollisionGroup();
            kFilter.uiFilter <<= 16;

            float fGravity;
            if (apProjectile)
            {
                bool bHasGravityFlag = ((apProjectile->Data.iFlags >> 17) & 1) != 0;
                fGravity = (bHasGravityFlag ? 1.0f : apProjectile->Data.fGravity) * DAT_145ad87c0;
            }
            else
            {
                fGravity = 0.0f;
            }

            bhkPickData pickData;
            ProjectileLOSCollector collector(pHavokWorld, apProjectile ? apProjectile->Data.fForce : 0.0f);
            pickData.pCollector = &collector;
            pickData.RayCastQuery.m_filterData.m_collisionFilterInfo = kFilter.uiFilter;
            pickData.eCollectorType = 1;
            pickData.uiCustomCollideLayers = uiFilter;

            unsigned int uiSegmentCount = 1;
            unsigned int uiSegment = 1;
            NiPoint3 currentPoint = arStartLocation;
            NiPoint3 segmentPoint = arTargetedPoint;
            if (fGravity == 0.0f)
            {
                pickData.SetStartEnd(currentPoint, segmentPoint);
                pHitObject = CalculateProjectileLOS(apActor, apProjectile, pickData);
            }
            else
            {
                NiPoint3 targetVector = segmentPoint - currentPoint;
                float fSinElevation = targetVector.z / targetVector.Length();
                float fElevation;
                if (-1.0f < fSinElevation)
                {
                    if (fSinElevation < 1.0f)
                        fElevation = asinf(fSinElevation);
                    else
                        fElevation = DAT_1437cd124;
                }
                else
                {
                    fElevation = -DAT_1437cd124;
                }
                targetVector.z = 0.0f;
                float fHorizontalLength = targetVector.Length();
                float fAzimuth = 0.0f;
                if (targetVector.x != 0.0f || targetVector.y != 0.0f)
                    fAzimuth = targetVector.GetUnclampedZAngleFromVector();

                uiSegmentCount = apActor == TESObjectREFR::GetPlayerReference()
                                     ? iBallisticProjectilePathPickSegmentsPlayer.uValue.u
                                     : iBallisticProjectilePathPickSegments.uValue.u;
                float fStep = fHorizontalLength / (float)uiSegmentCount;
                float fStepX = sinf(fAzimuth) * fStep;
                float fStepY = cosf(fAzimuth) * fStep;
                float fTanElevation = tanf(fElevation);
                float fCosElevation = cosf(fElevation);
                if (uiSegmentCount > 0)
                {
                    float fSpeedSq = afProjectileSpeed * afProjectileSpeed;
                    float fDenom = fSpeedSq * fCosElevation * fCosElevation * 2.0f;
                    for (unsigned int i = 0; i < uiSegmentCount; ++i)
                    {
                        uiSegment = i + 1;
                        segmentPoint = arStartLocation;
                        segmentPoint.x += fStepX * uiSegment;
                        float fDistance = uiSegment * fStep;
                        segmentPoint.y += uiSegment * fStepY;
                        segmentPoint.z += fDistance * fTanElevation - (fDistance * fGravity * fDistance) / fDenom;
                        pickData.SetStartEnd(currentPoint, segmentPoint);
                        pHitObject = CalculateProjectileLOS(apActor, apProjectile, pickData);
                        if (pHitObject)
                            break;
                        currentPoint = segmentPoint;
                        collector.reset();
                        pickData.RayCastQuery.m_filterData.m_collisionFilterInfo = kFilter.uiFilter;
                    }
                }
            }

            if (pHitObject)
            {
                if (apRefHit)
                    *apRefHit = TESObjectREFR::FindReferenceFor3D(pHitObject);

                if (apHitLocation)
                {
                    segmentPoint -= currentPoint;
                    segmentPoint *= pickData.GetHitFraction();
                    *apHitLocation = currentPoint + segmentPoint;
                }

                if (apDistanceFraction)
                {
                    float fDistanceFraction;
                    if (uiSegmentCount == 1)
                    {
                        fDistanceFraction = pickData.GetHitFraction();
                    }
                    else
                    {
                        float fSegmentFraction = 1.0f / (float)uiSegmentCount;
                        fDistanceFraction = pickData.GetHitFraction() * fSegmentFraction;
                        fDistanceFraction += (uiSegment - 1) * fSegmentFraction;
                    }
                    *apDistanceFraction = fDistanceFraction;
                }
            }
        }
    }
    return !pHitObject;
}
}   // namespace f4m_1410b0dc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
