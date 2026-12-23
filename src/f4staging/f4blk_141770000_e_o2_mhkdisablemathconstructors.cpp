// src/f4staging/f4blk_141770000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14177e690
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14177e690 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
    hkUint32 m_serialAndIndex;
};

struct hknpContactJacobian;

namespace hknpContactSolverType
{
    enum Enum { };
}

int FUN_141894630(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
hknpBodyId FUN_141894570(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
hknpBodyId FUN_141894580(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
int FUN_141894650(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);

struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(0), m_primaryType(primaryType),
          m_secondaryType(secondaryType)
    {
    }
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hkSecondaryCommandDispatcher
{
    virtual ~hkSecondaryCommandDispatcher();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void exec(const hkCommand& command);
};

struct hknpManifoldCollisionCache
{
    char pad0[0x23];
    hkUint8 m_bodyAndMaterialFlags;
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x40];
    hknpContactSolverType::Enum m_contactSolverType;
    char pad44[0x3a0 - 0x44];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};

struct hknpContactJacobianInfo
{
    const hknpContactJacobian* m_contactJacobian;
    hkUint8 m_manifoldIndex;
    hkUint8 m_contactSolverType;
};

struct hknpContactImpulseEvent : public hkCommand
{
    enum Status { STATUS_STARTED = 1, STATUS_FINISHED = 2, STATUS_CONTINUED = 3, STATUS_NONE = 4 };

    hknpContactImpulseEvent(hknpBodyId idA, hknpBodyId idB)
        : hkCommand(3, 3, sizeof(hknpContactImpulseEvent))
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
    hknpContactJacobianInfo m_jacobianInfo;
    hkUint8 m_status;
    float m_frictionFactor;
    hkVector4f m_contactImpulses;
};

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpContactJacobian* m_contactJacobian;
        const hknpContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        hkUint32 m_wasImpulseClipped;
    };
    virtual ~hknpModifier() {}
};

class hknpContactImpulseEventCreator : public hknpModifier
{
public:
    virtual void postContactSolve(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input,
        const hkVector4f& contactImpulses, float frictionFactor);
};

// src: PC_PDB_2019 0x14177e690
void hknpContactImpulseEventCreator::postContactSolve(const hknpSimulationThreadContext& tl,
    const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFactor)
{
    hknpManifoldCollisionCache* cache = input.m_collisionCache;
    const int numPoints = FUN_141894630(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdA = FUN_141894570(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdB = FUN_141894580(tl.m_contactSolverType, input.m_contactJacobian);
    if (FUN_141894650(tl.m_contactSolverType, input.m_contactJacobian) == 0)
    {
        const hkVector4f impulses = contactImpulses;
        const int isImpulseApplied = impulses.greaterZero().anyIsSet(hkVector4fComparison::Mask((1 << numPoints) - 1)) ? 1 : 0;

        if (cache)
        {
            const int wasImpulseApplied = cache->m_bodyAndMaterialFlags & 1;
            if (isImpulseApplied)
            {
                cache->m_bodyAndMaterialFlags |= 1;
            }
            else
            {
                cache->m_bodyAndMaterialFlags &= ~1;
            }

            const int status = (wasImpulseApplied << 1) | isImpulseApplied;
            if (status == 0)
            {
                return;
            }
            if (status == hknpContactImpulseEvent::STATUS_CONTINUED)
            {
                if (!(cache->m_bodyAndMaterialFlags & 2))
                {
                    return;
                }
            }
            else if (status == hknpContactImpulseEvent::STATUS_FINISHED)
            {
                if (!(cache->m_bodyAndMaterialFlags & 4))
                {
                    return;
                }
            }
            else if (status == hknpContactImpulseEvent::STATUS_STARTED)
            {
                cache->m_bodyAndMaterialFlags &= ~6;
            }

            hknpContactImpulseEvent event(bodyIdA, bodyIdB);
            event.m_status = hkUint8(status);
            event.m_contactImpulses = impulses;
            event.m_frictionFactor = frictionFactor;
            event.m_jacobianInfo.m_contactJacobian = input.m_contactJacobian;
            event.m_jacobianInfo.m_manifoldIndex = hkUint8(input.m_manifoldIndex);
            event.m_jacobianInfo.m_contactSolverType = hkUint8(tl.m_contactSolverType);
            tl.execCommand(event);
        }
        else if (isImpulseApplied)
        {
            hknpContactImpulseEvent event(bodyIdA, bodyIdB);
            event.m_status = hknpContactImpulseEvent::STATUS_NONE;
            event.m_contactImpulses = impulses;
            event.m_frictionFactor = frictionFactor;
            event.m_jacobianInfo.m_contactJacobian = input.m_contactJacobian;
            event.m_jacobianInfo.m_manifoldIndex = hkUint8(input.m_manifoldIndex);
            event.m_jacobianInfo.m_contactSolverType = hkUint8(tl.m_contactSolverType);
            tl.execCommand(event);
        }
    }
}
}   // namespace f4m_14177e690
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177ed10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14177ed10 {
// src: PC_PDB_2019 0x14177ed10

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hknpContactJacobian;
struct hknpManifoldCollisionCache;

struct hknpContactSolverType
{
    enum Enum {};
};

struct hknpBodyIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle)
        : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

struct hknpMaterialIdBaseDiscriminant {};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle)
        : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

class hkCommand
{
public:
    enum PrimaryType {};
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<hkCommand::PrimaryType, unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    virtual void sendCommand(const hkCommand& cmd) = 0;
};

struct hknpValidateTriggerEventCommand : public hkCommand
{
    hknpValidateTriggerEventCommand()
    {
        m_sizePaddedTo16 = sizeof(hknpValidateTriggerEventCommand);
        m_filterBits = 0;
        m_primaryType = static_cast<hkCommand::PrimaryType>(2);
        m_secondaryType = 2;
    }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    const hknpContactJacobian* m_contactJacobian;
    unsigned char m_manifoldIndex;
    unsigned char m_solverType;
    unsigned short unk1a;
    unsigned int unk1c;
};

struct hknpTriggerEvent : public hkCommand
{
    hknpTriggerEvent()
    {
        m_sizePaddedTo16 = sizeof(hknpTriggerEvent);
        m_filterBits = 0;
        m_primaryType = static_cast<hkCommand::PrimaryType>(3);
        m_secondaryType = 0;
        m_eventType = 2;
        m_status = 1;
    }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    unsigned char m_eventType;
    unsigned char m_status;
    unsigned short unk12;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned int unk1c;
};

struct hknpCollisionCacheType
{
    enum Enum {};
};

struct hknpBodyQuality
{
    enum FlagsEnum {};
};

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type;
    unsigned char m_sizeDiv16;
    unsigned short m_scratch;
    unsigned short m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

struct hkPackedUnitVector8
{
    unsigned int m_packed;
};

namespace hkcdGsk {
    struct Cache
    {
        unsigned char m_vtx0;
        unsigned char m_vtx1;
        unsigned char m_vtx2;
        unsigned char m_vtx3;
        unsigned char m_dimAb;
    };
}

struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;
    unsigned char m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;
};

struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    unsigned int m_collisionFlags;
    void* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
};

struct hknpInplaceTriangleShapePlaceholder
{
    __m128 m_vec00; __m128 m_vec01; __m128 m_vec02; __m128 m_vec03;
    __m128 m_vec04; __m128 m_vec05; __m128 m_vec06; __m128 m_vec07;
    __m128 m_vec08; __m128 m_vec09; __m128 m_vec10; __m128 m_vec11;
    __m128 m_vec12; __m128 m_vec13; __m128 m_vec14;
};

struct hkBlockStreamCommandPlaceholder
{
    __m128 m_blk00; __m128 m_blk01; __m128 m_blk02; __m128 m_blk03;
    __m128 m_blk04; __m128 m_blk05; __m128 m_blk06; __m128 m_blk07;
    __m128 m_blk08; __m128 m_blk09; __m128 m_blk10; __m128 m_blk11;
    __m128 m_blk12; __m128 m_blk13; __m128 m_blk14; __m128 m_blk15;
};

class hknpSimulationThreadContext
{
public:
    void* m_world;
    const void* m_qualities;
    unsigned int m_numQualities;
    const void* m_materials;
    unsigned int m_numMaterials;
    const void* m_motionProperties;
    void* m_modifierManager;
    const void* m_shapeTagCodec;
    hknpContactSolverType::Enum m_contactSolverType;
    unsigned int unk044;
    unsigned __int64 unk048;
    hknpInplaceTriangleShapePlaceholder m_triangleShapePrototype0;
    hknpInplaceTriangleShapePlaceholder m_triangleShapePrototype1;
    void* m_triangleShapePrototypePtr0;
    void* m_triangleShapePrototypePtr1;
    void* m_deactivationData;
    void* m_solverStepInfo;
    void* m_deactivationStepInfo;
    void* m_cellIdxToGlobalSolverId;
    void* m_spaceSplitterData;
    bool m_useHeapMemoryForJacobians;
    void* m_tempAllocator;
    void* m_heapAllocator;
    void* m_jacobianAllocator;
    void* m_jacInjector0;
    void* m_jacInjector1;
    void* m_jacInjector2;
    hkBlockStreamCommandPlaceholder m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
};

namespace hknpContactJacobianUtil
{
    unsigned int getShapeKeyA(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac);
    unsigned int getShapeKeyB(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac);
}

hknpBodyId FUN_141894570(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac);
hknpBodyId FUN_141894580(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac);

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpContactJacobian* m_contactJacobian;
        const hknpContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        unsigned int m_wasImpulseClipped;
    };

    virtual ~hknpModifier();
};

class hknpTriggerModifier : public hknpModifier
{
public:
    virtual void postContactSolve(
        const hknpSimulationThreadContext& tl,
        const hknpModifier::ContactSolverCallbackInput& input,
        const hkVector4f& contactImpulses,
        float frictionFactor);
};

void hknpTriggerModifier::postContactSolve(
    const hknpSimulationThreadContext& tl,
    const hknpModifier::ContactSolverCallbackInput& input,
    const hkVector4f& contactImpulses,
    float frictionFactor)
{
    hknpManifoldCollisionCache* cache = input.m_collisionCache;

    hknpBodyId bodyIdA = FUN_141894570(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdB = FUN_141894580(tl.m_contactSolverType, input.m_contactJacobian);

    unsigned int shapeKeyA = hknpContactJacobianUtil::getShapeKeyA(tl.m_contactSolverType, input.m_contactJacobian);
    unsigned int shapeKeyB = hknpContactJacobianUtil::getShapeKeyB(tl.m_contactSolverType, input.m_contactJacobian);

    const unsigned char flags = cache->m_manifoldSolverInfo.m_flags.get();
    const unsigned char wasEnterEventRaised = flags & 0x10;
    const unsigned char isInside = flags & 8;

    if (!isInside && input.m_wasImpulseClipped)
    {
        hknpValidateTriggerEventCommand command;
        command.m_bodyIdA = bodyIdA;
        command.m_bodyIdB = bodyIdB;
        command.m_contactJacobian = input.m_contactJacobian;
        command.m_manifoldIndex = static_cast<unsigned char>(input.m_manifoldIndex);
        command.m_solverType = static_cast<unsigned char>(tl.m_contactSolverType);
        tl.m_commandWriter->sendCommand(command);
    }
    else if (isInside && !input.m_wasImpulseClipped && !wasEnterEventRaised)
    {
        hknpTriggerEvent event;
        event.m_bodyIdA = bodyIdA;
        event.m_bodyIdB = bodyIdB;
        event.m_shapeKeyA = shapeKeyA;
        event.m_shapeKeyB = shapeKeyB;
        tl.m_commandWriter->sendCommand(event);
        cache->m_manifoldSolverInfo.m_flags.clear(0x18);
    }

    cache = input.m_collisionCache;
    cache->m_contactJacobianBlock = 0;
    cache->m_contactJacobianOffset = 0;
}
}   // namespace f4m_14177ed10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
