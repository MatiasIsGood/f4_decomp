// src/f4staging/f4blk_141770000_e_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <atomic>
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x14177ea10
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_14177ea10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

struct hknpBodyId
{
    unsigned int m_value;
};

class hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY = 0,
        TYPE_PHYSICS_API = 1,
        TYPE_PHYSICS_INTERNAL = 2,
        TYPE_PHYSICS_EVENTS = 3
    };

    hkCommand(PrimaryType primaryType, unsigned short secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(static_cast<unsigned short>((sizeInBytes + 15) & ~15)), m_filterBits(0), m_primaryType(static_cast<unsigned char>(primaryType)), m_secondaryType(secondaryType)
    {
    }

    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

struct hknpEvent : public hkCommand
{
    enum EventType
    {
        TRIGGER = 0
    };

    hknpEvent(EventType type, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, static_cast<unsigned short>(type), sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(EventType type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpEvent(type, sizeInBytes)
    {
        m_bodyIds[1] = bodyIdB;
        m_bodyIds[0] = bodyIdA;
    }

    hknpBodyId m_bodyIds[2];
};

struct hknpTriggerEvent : public hknpBinaryBodyEvent
{
    enum Source
    {
        SOURCE_BROAD_PHASE = 0,
        SOURCE_NARROW_PHASE = 1,
        SOURCE_CONTACT_SOLVER = 2
    };

    enum Status
    {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1,
        STATUS_UPDATED = 2
    };

    hknpTriggerEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB, Source source, Status status)
        : hknpBinaryBodyEvent(TRIGGER, sizeof(hknpTriggerEvent), bodyIdA, bodyIdB), m_source(static_cast<unsigned char>(source)), m_status(static_cast<unsigned char>(status))
    {
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    unsigned char m_source;
    unsigned char m_status;
    unsigned int m_shapeKeys[2];
};

class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void exec(const hkCommand& command);
};

class hknpSimulationThreadContext
{
public:
    unsigned char unknown000[0x3a0];
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
    unsigned char unknown3a8[0x38];
};

class hknpBody;
class hknpShape;

class hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    unsigned char unknown050[16];
    hknpBodyId m_id;
};

struct hknpMaterial
{
    hkStringPtr m_name;
    unsigned int m_isExclusive;
    unsigned int m_flags;
    unsigned char m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    unsigned char unknown008[0x18];
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
    unsigned char unknown02c[4];
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

struct hknpManifoldCollisionCache
{
    enum SolverFlag
    {
        WAS_TRIGGER_ENTERED = 8,
        WAS_TRIGGER_PENETRATING = 0x10
    };

    unsigned char unknown000[0xc];
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char unknown010[0x13];
    unsigned char m_solverFlags;
    unsigned int m_enabledModifiers;
    void* m_triggerData;
    unsigned short m_triggerState;
    unsigned char unknown032[6];
    unsigned short m_maxNumContacts;
    unsigned char m_numContacts;
    unsigned char unknown03b[0x15];
};

struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    unsigned char unknown008[8];
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

struct hknpManifoldBase : public hkcdManifold4
{
};

struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
};

struct hknpManifold : public hknpPaddedManifold
{
    unsigned char unknown0b8[0x48];
};

template<class T> class hkBlockStream;
class hknpSpaceSplitter;

class hknpModifierSharedData
{
public:
    hkPadSpu<hkBlockStream<char>*> m_lastFrameContactData;
    hkPadSpu<hknpSpaceSplitter*> m_spaceSplitter;
    hkPadSpu<unsigned int> m_spaceSplitterSize;
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;
    hkSimdFloat32 m_collisionTolerance;
};

class hknpModifier
{
public:
    virtual ~hknpModifier();
};

class hknpTriggerModifier : public hknpModifier
{
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                         const hknpCdBody& cdBodyB, hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x14177ea10
void hknpTriggerModifier::manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                                  const hknpCdBody& cdBodyB, hknpManifold* __restrict manifold)
{
    hkSimdFloat32 distance;
    if ((cdBodyA.m_body->m_flags | cdBodyB.m_body->m_flags) & 0x10)
    {
        hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(cdBodyA.m_material->m_triggerManifoldTolerance);
        tolerance.setMin(tolerance,
                         hkSimdFloat32::fromFloat(cdBodyB.m_material->m_triggerManifoldTolerance));
        const hkSimdFloat32 minimumDistance = hkSimdFloat32::fromFloat(manifold->m_minimumDistance);
        hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
        if (minimumDistance.isLessZero())
        {
            cache->m_solverFlags |= hknpManifoldCollisionCache::WAS_TRIGGER_PENETRATING;
            if (!(cache->m_solverFlags & hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED))
            {
                unsigned int shapeKeyA = cdBodyA.m_shapeKey;
                unsigned int shapeKeyB = cdBodyB.m_shapeKey;
                hknpBodyId bodyIdB = cdBodyB.m_body->m_id;
                std::atomic_signal_fence(std::memory_order_seq_cst); // Q14: ordering fence before the event is filled in
                hknpTriggerEvent event(cdBodyA.m_body->m_id, shapeKeyA, bodyIdB, shapeKeyB, hknpTriggerEvent::SOURCE_NARROW_PHASE, hknpTriggerEvent::STATUS_ENTERED);
                tl.m_commandWriter->exec(event);
                cache->m_solverFlags |= hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED;
            }
        }
        else
        {
            cache->m_solverFlags &= ~static_cast<unsigned char>(hknpManifoldCollisionCache::WAS_TRIGGER_PENETRATING);
        }
        distance.setAbs(minimumDistance);
        distance.add(tolerance);
    }
    else
    {
        distance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    }
    hkSimdFloat32 scaled = sharedData.m_solverInfo->m_distanceToLinearTim * distance;
    manifold->m_manifoldType = 1;
    scaled.storeSaturateUint16(&manifold->m_collisionCache->m_linearTim);
}
}   // namespace f4m_14177ea10
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
