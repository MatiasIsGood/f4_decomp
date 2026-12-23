// src/f4staging/f4blk_141780000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"

// @f4 0x141785f20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141785f20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Reasoned from collision queries, shape tag traversal and cache layout.

class hknpShape;
class hknpBodyQuality;
class hknpWorld;
class hknpMotion;
class hknpMotionProperties;
class hknpModifierManager;
class hknpSurfaceVelocity;

typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdTag> hknpMaterialId;

class hknpMaterial
{
public:
    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkUint32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkUint8 m_frictionCombinePolicy;
    hkUint8 m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkUint8 m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeparationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    hkUint64 m_userData;
    hkBool m_isShared;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkUint32 m_motionToBodyRotation;
    hkUint64 m_userData;
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    hkUint32 m_shapeKey;
};

struct hknpCdBody : hknpCdBodyBase
{
    const hknpShape* m_leafShape;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQueryType
{
    enum Enum : int
    {
        SIMULATION = 5
    };
};

struct hknpShapeTagPathEntry
{
    hkUint16 m_shapeTag;
    const hknpShape* m_shape;
    hkUint32 m_shapeKey;
    const hknpShape* m_childShape;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*,
        hknpQueryFilterData*) const;
    virtual void decode(hkUint16, hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, const hknpShape*,
        hkUint32, const hknpShape*, hknpQueryFilterData*) const;

    // src: PC_PDB_2019 0x14176e0e0
    __forceinline void decodeImpl(const hknpShapeTagPathEntry* path, int count, hkUint16 tag,
        hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* root,
        const hknpShape* parent, hkUint32 key, const hknpShape* leaf, hknpQueryFilterData* data) const
    {
        for (int i = 0; i < count; ++i)
        {
            const hknpShapeTagPathEntry& entry = path[i];
            decode(entry.m_shapeTag, queryType, body, root, entry.m_shape,
                entry.m_shapeKey, entry.m_childShape, data);
        }
        decode(tag, queryType, body, root, parent, key, leaf, data);
    }
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<unsigned int> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<unsigned int> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
};

template <typename StoreT>
class hknpSparseCompactMap
{
public:
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_secondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<StoreT> m_valueAndSecondaryKeys;

    // src: PC_PDB_2019 0x141786fb0
    __forceinline hkUint32 lookup(hkUint32 key) const
    {
        if (m_secondaryKeyMask == 0xffffffffu)
            return 0xffffffffu;
        hkUint32 secondaryKey = key & m_secondaryKeyMask;
        hkUint32 primaryKey = key >> m_secondaryKeyBits;
        hkUint32 lo = m_primaryKeyToIndex[primaryKey];
        hkUint32 hi = m_primaryKeyToIndex[primaryKey + 1];
        while (lo < hi)
        {
            hkUint32 mid = (lo + hi) >> 1;
            hkUint32 value = m_valueAndSecondaryKeys[mid];
            hkUint32 valueKey = value & m_secondaryKeyMask;
            if (valueKey > secondaryKey)
                hi = mid;
            else if (valueKey < secondaryKey)
                lo = mid + 1;
            else
                return value >> m_secondaryKeyBits;
        }
        return 0xffffffffu;
    }
};

class hknpCompositeShape : public hknpShape
{
public:
    __declspec(align(16)) hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;

    // src: PC_PDB_2019 0x1417866b0
    __forceinline hkUint8 getEdgeWeldingInfo(hkUint32 shapeKey) const
    {
        hkUint32 info = m_edgeWeldingMap.lookup(shapeKey >> (hkUint8)(32 - m_numShapeKeyBits));
        if (info == 0xffffffffu)
            return 0;
        return hkUint8(info);
    }
};

class hknpBodyQuality
{
public:
    enum FlagsEnum { ENABLE_WELDING = 4 };
    hkInt32 m_priority;
    hkFlags<FlagsEnum, hkUint32> m_supportedFlags;
    hkFlags<FlagsEnum, hkUint32> m_requestedFlags;
};

struct hknpShapeKeyPath
{
    hkUint32 m_shapeKey;
};

template <class T, int N>
struct hkFixedInplaceArray
{
    T m_data[N];
    int m_size;
};

class hknpTriangleShape;

struct hknpShapeCollector
{
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
};

#pragma pack(push, 1)
struct hkcdGskCache
{
    union
    {
        hkUint8 m_vertexIds[4];
        hkUint32 m_packedVertexIds;
    };
    hkUint8 m_dimAb;
};
#pragma pack(pop)

typedef hkHandle<hkUint32, 0xffffffffu, struct hknpBodyIdTag> hknpBodyId;

struct hknpCollisionCacheScratch
{
    struct Gsk
    {
        hkUint8 m_edgeWeldingInfo;
        hkUint8 m_propertiesStartOffset;
    };
    struct Trigger
    {
        hkUint8 m_state;
    };
    union
    {
        Gsk m_gsk;
        Trigger m_trigger;
        hkUint16 m_data16;
    };
};

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint8 m_type;
    hkUint8 m_sizeDiv16;
    hknpCollisionCacheScratch m_scratch;
    hkUint16 m_linearTim;
    hkUint16 m_qualityFlagsOrTriggerFlags;
};

struct hknpPackedUnitVector8
{
    hkUint32 m_packed;
};

struct hknpGskCollisionCache : hknpCollisionCache
{
    hkcdGskCache m_gskCache;
    hkUint8 m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    hkUint32 m_propertyOffsets;
    hknpPackedUnitVector8 m_separatingNormal;

    // src: PC_PDB_2019 0x141787060
    __forceinline void setQuality(const hknpSolverInfo& solverInfo,
        const hknpBody& bodyA, const hknpBodyQuality* qualityA,
        const hknpMaterial& materialA, const hknpShape& leafShapeA,
        const hknpBody& bodyB, const hknpBodyQuality* qualityB,
        const hknpMaterial& materialB, const hknpShape& leafShapeB)
    {
        hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> qualityFlags;
        if (qualityA->m_priority >= qualityB->m_priority)
            qualityFlags = qualityA->m_requestedFlags.get() & qualityB->m_supportedFlags.get();
        else
            qualityFlags = qualityA->m_supportedFlags.get() & qualityB->m_requestedFlags.get();
        if (((leafShapeB.m_flags | leafShapeA.m_flags) & 0x10) |
            ((materialA.m_flags | materialB.m_flags) & 0x200000))
            qualityFlags.orWith(hknpBodyQuality::ENABLE_WELDING);
        m_qualityFlagsOrTriggerFlags = (hkUint16)qualityFlags.get();

        if (bodyA.m_flags & bodyB.m_flags & 0x800)
        {
            hkSimdFloat32 maxDistanceA;
            maxDistanceA.setFromUint16(bodyA.m_maxContactDistance);
            hkSimdFloat32 maxDistanceB;
            maxDistanceB.setFromUint16(bodyB.m_maxContactDistance);
            hkSimdFloat32 disableDistanceA;
            disableDistanceA.setFromHalf(materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
            hkSimdFloat32 disableDistanceB;
            disableDistanceB.setFromHalf(materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
            hkSimdFloat32 disableDistance;
            disableDistance.setMax(disableDistanceA, disableDistanceB);
            hkSimdFloat32 linearTim = disableDistance * solverInfo.m_distanceToLinearTim
                + (maxDistanceB + maxDistanceA);
            linearTim.storeSaturateUint16(&m_linearTim);
        }
    }
};

class hknpModifierSharedData
{
public:
    hkPadSpu<void*> m_lastFrameContactData;
    hkPadSpu<void*> m_spaceSplitter;
    hkPadSpu<unsigned int> m_spaceSplitterSize;
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;
};

class hknpInternalCollideSharedData : public hknpModifierSharedData
{
};

namespace {

// src: PC_PDB_2019 0x141785f20
void _createNewCvxCvxCollisionCache(
    const hknpSimulationThreadContext& tl,
    const hknpInternalCollideSharedData& sharedData,
    const hknpCdBody& cdBodyA,
    const hknpCdBody& cdBodyB,
    const hknpCompositeShape* __restrict rootShapeB,
    hkUint32 shapeKey,
    const hknpShapeCollector* leafShapeCollector,
    hknpGskCollisionCache* dstCache)
{
    const hknpCollisionQueryType::Enum queryType = hknpCollisionQueryType::SIMULATION;
    const hknpBody* bodyB = cdBodyB.m_body;
    hknpQueryFilterData decodedShapeTagDataB;
    decodedShapeTagDataB.m_materialId = hknpMaterialId::invalid();
    const hknpShapeTagCodec* codec = tl.m_shapeTagCodec;
    decodedShapeTagDataB.m_collisionFilterInfo = 0;
    decodedShapeTagDataB.m_userData = 0;
    const hknpShape* rootShape = cdBodyB.m_rootShape;
    decodedShapeTagDataB.m_materialId = bodyB->m_materialId;
    decodedShapeTagDataB.m_collisionFilterInfo = bodyB->m_collisionFilterInfo;
    decodedShapeTagDataB.m_userData = bodyB->m_userData;
    codec->overrideInitialFilterData(queryType, bodyB, rootShape, &decodedShapeTagDataB);

    tl.m_shapeTagCodec->decodeImpl(leafShapeCollector->m_shapeTagPath.m_data,
        leafShapeCollector->m_shapeTagPath.m_size, leafShapeCollector->m_shapeTagOut, queryType,
        bodyB, cdBodyB.m_rootShape, leafShapeCollector->m_parentShape, shapeKey,
        leafShapeCollector->m_shapeOut, &decodedShapeTagDataB);

    // Q14: Keep the packed cache clears and the two local pointers together.
    hkString::memClear16(dstCache, sizeof(*dstCache) / 16);
    hknpGskCollisionCache* cache = dstCache;
    const hknpCompositeShape* shapeB = rootShapeB;
    cache->m_type = 1;
    cache->m_sizeDiv16 = 2;
    memset(&cache->m_scratch, 0, sizeof(cache->m_scratch));
    cache->m_linearTim = 0;
    cache->m_qualityFlagsOrTriggerFlags = 0;
    cache->m_gskCache.m_packedVertexIds = 0;
    cache->m_gskCache.m_dimAb = 0x41;
    memset(&cache->m_propertyOffsets, 0, sizeof(cache->m_propertyOffsets));
    cache->m_bodyA.m_value = shapeKey;
    cache->m_shapeBmaterialId = decodedShapeTagDataB.m_materialId;

    if (shapeB->m_flags & 4)
    {
        cache->m_scratch.m_gsk.m_edgeWeldingInfo = shapeB->getEdgeWeldingInfo(shapeKey);
    }

    dstCache->setQuality(*sharedData.m_solverInfo,
        *cdBodyA.m_body, cdBodyA.m_quality, *cdBodyA.m_material, *cdBodyA.m_leafShape,
        *cdBodyB.m_body, cdBodyB.m_quality, tl.m_materials[decodedShapeTagDataB.m_materialId.value()],
        *leafShapeCollector->m_shapeOut);
}

} // namespace
}   // namespace f4m_141785f20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
