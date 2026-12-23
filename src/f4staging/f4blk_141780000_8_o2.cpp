// src/f4staging/f4blk_141780000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x141788830
namespace f4m_141788830 {
// src: PC_PDB_2019 (class name)
class hkBlockStreamBase {
public:
    // src: PC_PDB_2019 (class name)
    class Consumer {
    public:
        const void* consume(int size)  // src: reasoned name
        {
            int numElementsLeft = m_numElementsToReadInThisBlock - 1;
            const void* next = static_cast<const char*>(m_currentByteLocation) + size;
            m_numElementsToReadInThisBlock = numElementsLeft;
            if (numElementsLeft > 0) {
                m_currentByteLocation = next;
                return next;
            }
            return freeAndAdvanceToNewBlock();
        }

    protected:
        // src: PC_PDB_2019 0x14175e8e0
        const void* freeAndAdvanceToNewBlock();

    public:
        uint64_t unk00;
        const void* m_currentByteLocation;     // src: reasoned name
        uint32_t unk10;
        int32_t m_numElementsToReadInThisBlock;  // src: reasoned name
    };
};

// src: PC_PDB_2019 (class name)
class hkBool {
public:
    hkBool& operator=(bool value)
    {
        m_bool = static_cast<char>(value);
        return *this;
    }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 (class name)
struct hknpBody {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t m_collisionFilterInfo;  // src: reasoned name
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint16_t m_materialId;  // src: reasoned name
    uint16_t unk72;
    uint32_t unk74;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t m_userData;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hknpMaterial {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// src: PC_PDB_2019 (class name)
class hknpShape;

// src: PC_PDB_2019 (class name)
struct hknpCdBodyBase {
    const hknpBody* m_body;  // src: reasoned name
    uint64_t unk08;
    uint64_t unk10;
    const hknpShape* m_leafShape;     // src: reasoned name
    const hknpMaterial* m_material;  // src: reasoned name
    uint32_t m_shapeKey;             // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hknpCdBody : public hknpCdBodyBase {
};

// The body properties a shape tag is decoded against.  src: reasoned name
struct ShapeTagContext_141788830 {
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

// The shape tag codec of the world.  src: reasoned name
class ShapeTagCodec_141788830 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04(int type, const hknpBody* body, const hknpShape* shape, ShapeTagContext_141788830* context);
    virtual void Unk05(uint16_t shapeTag, int type, const hknpBody* body, const hknpShape* shape, const hknpShape* leafShape, uint32_t shapeKey, void* unused, ShapeTagContext_141788830* context);
};

// src: PC_PDB_2019 (class name)
class hknpSimulationThreadContext {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const hknpMaterial* m_materials;  // src: reasoned name
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ShapeTagCodec_141788830* m_shapeTagCodec;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpModifierSharedData;

// src: PC_PDB_2019 (class name)
struct hknpCollisionCacheDestructReason {
    enum Enum {
        REASON_CONSUMED = 3  // src: reasoned name
    };
};

// src: PC_PDB_2019 (class name)
class hknpManifoldCollisionCache {
public:
    // src: PC_PDB_2019 0x1418eb550
    void fireManifoldDestroyed(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCacheDestructReason::Enum reason);

    uint64_t unk00;
    uint8_t unk08;
    uint8_t m_sizeInQuads;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpCachedVertexReader {
public:
    void consumeRemaining(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA, hknpCdBody* __restrict cdBodyB, uint16_t shapeTag);

    hknpManifoldCollisionCache* m_cache;  // src: reasoned name
    hkBool m_consumed;                   // src: reasoned name
    hkBlockStreamBase::Consumer* m_consumer;  // src: reasoned name
};

// src: PC_PDB_2019 0x141788830
void hknpCachedVertexReader::consumeRemaining(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA, hknpCdBody* __restrict cdBodyB, uint16_t shapeTag)
{
    while (m_cache) {
        if (!m_consumed) {
            const hknpBody* body = cdBodyB->m_body;
            const hknpShape* leafShape = cdBodyB->m_leafShape;
            ShapeTagContext_141788830 context;
            context.materialId = body->m_materialId;
            context.collisionFilterInfo = body->m_collisionFilterInfo;
            context.userData = body->m_userData;
            tl.m_shapeTagCodec->Unk04(5, body, leafShape, &context);
            tl.m_shapeTagCodec->Unk05(shapeTag, 5, cdBodyB->m_body, cdBodyB->m_leafShape, leafShape, cdBodyB->m_shapeKey, 0, &context);
            cdBodyB->m_material = &tl.m_materials[context.materialId];
            m_cache->fireManifoldDestroyed(tl, sharedData, *cdBodyA, *cdBodyB, hknpCollisionCacheDestructReason::REASON_CONSUMED);
        }
        m_consumed = false;
        m_cache = static_cast<hknpManifoldCollisionCache*>(const_cast<void*>(m_consumer->consume(m_cache->m_sizeInQuads << 4)));
    }
}
}   // namespace f4m_141788830

// @f4 0x141788f30
namespace f4m_141788f30 {
class hknpShape;
class hknpWorld;
class hknpModifierManager;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamCommandWriter;
class hknpModifierSharedData;
struct hknpBodyQuality;
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpDeactivationThreadData;
struct hknpSolverStepInfo;
struct hknpDeactivationStepInfo;
struct hknpIdxRange;
struct hknpSpaceSplitterData;
struct hknpCsContactJacInjector;
template <class T> class hknpGrid;

// src: PC_PDB_2019 0x141788f30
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
    int m_contactSolverType;
    __declspec(align(16)) std::aligned_storage<240, 16>::type m_triangleShapePrototype0;
    std::aligned_storage<240, 16>::type m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape*> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData*> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo*> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo*> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange>*> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData*> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    std::aligned_storage<256, 16>::type m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
};

struct hknpBodyId
{
    hkUint32 m_value;
};

// src: reasoned from the body ID read and the body transform and bounds layout
struct hknpBody
{
    hkTransformf m_transform;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    hknpBodyId m_id;
};

// src: reasoned from the collision body's reference to the simulation body
struct hknpCdBodyBase
{
    const hknpBody* m_body;
};

struct hknpCdBody : hknpCdBodyBase
{
};

// src: PC_PDB_2019 0x141788f30
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint8 m_type;
    hkUint8 m_sizeDiv16;
    union
    {
        hkUint16 m_value;
        bool m_triggerEventSent; // src: reasoned from the one-shot event condition
    } m_scratch;
    hkUint16 m_linearTim;
    hkUint16 m_qualityFlagsOrTriggerFlags;
};

// src: reasoned from the command header written for the trigger event
class __declspec(align(4)) hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_PHYSICS_EVENT = 3
    };

    hkCommand(hkUint16 size, PrimaryType primaryType, hkUint8 secondaryType)
        : m_size(size), m_secondaryType(secondaryType), m_primaryType(primaryType), m_filterBits(0)
    {
    }

    hkUint16 m_size;
    hkUint8 m_secondaryType;
    hkEnum<PrimaryType, hkUint8> m_primaryType;
    hkUint16 m_filterBits;
};

// src: PC_PDB_2019 0x141769700
class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const hkCommand& command);
};

// src: PC_PDB_2019 0x141789030
struct __declspec(align(16)) hknpTriggerEvent : hkCommand
{
    enum Source
    {
        SOURCE_COLLISION
    };

    enum Status
    {
        STATUS_ENTERED
    };

    hknpTriggerEvent(hknpBodyId bodyA, hknpBodyId bodyB, Source source, Status status)
        : hkCommand(sizeof(hknpTriggerEvent), TYPE_PHYSICS_EVENT, 0),
          m_bodyA(bodyA), m_bodyB(bodyB), m_source(source), m_status(status),
          m_shapeKeyA(UINT32_MAX), m_shapeKeyB(UINT32_MAX)
    {
    }

    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<Source, hkUint8> m_source;
    hkEnum<Status, hkUint8> m_status;
    hkUint32 m_shapeKeyA;
    hkUint32 m_shapeKeyB;
};

// src: PC_PDB_2019 0x1414d2fc0
class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();
    virtual void collide(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA,
        const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
        hknpCollisionCache* __restrict collisionCache, hknpCsContactJacInjector* __restrict jacInjector);
};

// src: PC_PDB_2019 0x141788f30
class hknpTriggerCollisionDetector : public hknpCollisionDetector
{
public:
    virtual void collide(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA,
        const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
        hknpCollisionCache* __restrict collisionCache, hknpCsContactJacInjector* __restrict jacInjector);
};

// src: PC_PDB_2019 0x141788f30
void hknpTriggerCollisionDetector::collide(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA,
    const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
    hknpCollisionCache* __restrict collisionCache, hknpCsContactJacInjector* __restrict jacInjector)
{
    if (!collisionCache->m_scratch.m_triggerEventSent)
    {
        collisionCache->m_scratch.m_triggerEventSent = true;
        hknpTriggerEvent event(cdBodyA->m_body->m_id, cdBodyB->m_body->m_id,
            hknpTriggerEvent::SOURCE_COLLISION, hknpTriggerEvent::STATUS_ENTERED);
        tl.m_commandWriter->exec(event);
    }

    collisionCache->m_linearTim = UINT16_MAX;
}
}   // namespace f4m_141788f30

// @f4 0x141788fb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141788fb0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141788fb0 (symbol map: hknpTriggerCollisionDetector::destructCollisionCache; the command writer at
//      hknpSimulationThreadContext+0x3a0 is an hkBlockStreamCommandWriter, whose exec(const hkCommand&) is vtable slot
//      0x20; the event is a 0x20-byte hkCommand of primary type 3 (physics events), sub type 0, with two invalid shape
//      keys)

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId141788fb0 : public hknpBodyIdBase
{
    hknpBodyId141788fb0() {}
};

typedef hkUint32 hknpShapeKey;

class hkCommand141788fb0
{
public:
    hkCommand141788fb0(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
    {
        m_sizePaddedTo16 = hkUint16((sizeInBytes + 15) & ~15);   // HK_NEXT_MULTIPLE_OF(16, sizeInBytes)
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    hkUint16 m_sizePaddedTo16;   // 00
    hkUint8 m_filterBits;        // 02
    hkUint8 m_primaryType;       // 03
    hkUint16 m_secondaryType;    // 04
};

struct hknpBinaryBodyEvent141788fb0 : public hkCommand141788fb0
{
    hknpBinaryBodyEvent141788fb0(hkUint16 type, int sizeInBytes, hknpBodyId141788fb0 idA, hknpBodyId141788fb0 idB)
        : hkCommand141788fb0(3, type, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }

    hknpBodyId141788fb0 m_bodyIds[2];   // 08
};

struct hknpTriggerVolumeEvent141788fb0 : public hknpBinaryBodyEvent141788fb0
{
    enum Status
    {
        STATUS_EXITED = 0,
        STATUS_ENTERED = 1
    };

    hknpTriggerVolumeEvent141788fb0(hknpBodyId141788fb0 idA, hknpBodyId141788fb0 idB)
        : hknpBinaryBodyEvent141788fb0(0, sizeof(hknpTriggerVolumeEvent141788fb0), idA, idB)
    {
    }

    hkUint8 m_status;               // 10
    hkUint8 m_isTriggerBodyA;       // 11
    hknpShapeKey m_shapeKeys[2];    // 14
};

class hkBlockStreamCommandWriter141788fb0 : public hkReferencedObject
{
public:
    virtual void exec(const hkCommand141788fb0& command);   // 20
};

class hknpSimulationThreadContext
{
public:
    uint8_t unk000[0x3a0];
    hkBlockStreamCommandWriter141788fb0* m_commandWriter;   // 3a0
};

class hknpModifierSharedData;
class hknpCollisionCacheStream;

struct hknpBody141788fb0
{
    uint8_t unk00[0x60];
    hknpBodyId141788fb0 m_id;   // 60
};

struct hknpCdBodyBase
{
    const hknpBody141788fb0* m_body;   // 00
};

struct hknpCollisionCache
{
    uint8_t unk00[0xa];
    hkUint8 m_triggerStatus;   // 0a
};

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        UNKNOWN = 0
    };
};

// src: RTTI
class hknpTriggerCollisionDetector
{
public:
    virtual void destructCollisionCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                        hknpCollisionCache* cache, hknpCollisionCacheStream* childCdCacheStream,
                                        hknpCollisionCacheStream* childCdCacheStreamPpu,
                                        hknpCdBodyBase* __restrict cdBodyA, hknpCdBodyBase* __restrict cdBodyB,
                                        hknpCollisionCacheDestructReason::Enum reason);
};

void hknpTriggerCollisionDetector::destructCollisionCache(const hknpSimulationThreadContext& tl,
                                                          const hknpModifierSharedData& sharedData,
                                                          hknpCollisionCache* cache,
                                                          hknpCollisionCacheStream* childCdCacheStream,
                                                          hknpCollisionCacheStream* childCdCacheStreamPpu,
                                                          hknpCdBodyBase* __restrict cdBodyA,
                                                          hknpCdBodyBase* __restrict cdBodyB,
                                                          hknpCollisionCacheDestructReason::Enum reason)
{
    cache->m_triggerStatus = 2;

    hknpTriggerVolumeEvent141788fb0 event(cdBodyA->m_body->m_id, cdBodyB->m_body->m_id);
    event.m_status = hknpTriggerVolumeEvent141788fb0::STATUS_EXITED;
    event.m_isTriggerBodyA = 1;
    event.m_shapeKeys[0] = hknpShapeKey(-1);
    event.m_shapeKeys[1] = hknpShapeKey(-1);
    tl.m_commandWriter->exec(event);
}
}   // namespace f4m_141788fb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
