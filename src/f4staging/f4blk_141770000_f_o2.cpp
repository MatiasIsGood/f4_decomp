// src/f4staging/f4blk_141770000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x14177f3b0
namespace f4m_14177f3b0 {
// Reorders values keyed by id: each output slot takes the value whose old id
// matches the new id at that slot, or the default when the id is not found.
// src: PC_PDB_2019 0x14177f3b0
void FUN_14177f3b0(int numIds, const unsigned int* oldIds, const float* oldValues,
                   const unsigned int* newIds, const float& defaultValue, float* newValuesOut)
{
    for (int i = 0; i < numIds; i++)
    {
        unsigned int id = newIds[i];
        if (oldIds[i] == id)
        {
            newValuesOut[i] = oldValues[i];
            continue;
        }
        newValuesOut[i] = defaultValue;
        for (int j = 0; j < numIds; j++)
        {
            if (oldIds[j] == id)
            {
                newValuesOut[i] = oldValues[j];
                break;
            }
        }
    }
}
}   // namespace f4m_14177f3b0

// @f4 0x14177f810
namespace f4m_14177f810 {
namespace hknpContactSolverType { enum Enum { }; }
struct hknpContactJacobian;

namespace hknpContactJacobianUtil
{
void __cdecl scaleEffectiveMass(hknpContactSolverType::Enum type, hknpContactJacobian* jac, float factor);
void __cdecl scalePenetrations(hknpContactSolverType::Enum type, hknpContactJacobian* jac, float factor);
}

struct hknpSimulationThreadContext
{
    char pad0[64];
    hknpContactSolverType::Enum m_contactSolverType;
    char padRest[992 - 68];
};
struct hknpSolverInfo { char pad[320]; };
struct hknpCdBodyBase { char pad[48]; };
struct hknpManifold { char pad[256]; };

// Only the cache bytes this hook inspects are declared.
struct hknpManifoldCollisionCache
{
    char pad0[11];
    unsigned char m_numContactPoints;
    char pad1[12];
    unsigned int m_contactPointData;
    char padRest[80 - 36];
};

struct hknpSoftContactModifier
{
    // src: PC_PDB_2019 0x14177f810
    virtual void postContactJacobianSetup(
        hknpSimulationThreadContext const& tl,
        hknpSolverInfo const& solverInfo,
        hknpCdBodyBase const& cdBodyA,
        hknpCdBodyBase const& cdBodyB,
        hknpManifoldCollisionCache const* cache,
        hknpManifold const* manifold,
        hknpContactJacobian* jac,
        int mxJacIdx);
};

void hknpSoftContactModifier::postContactJacobianSetup(
    hknpSimulationThreadContext const& tl,
    hknpSolverInfo const& solverInfo,
    hknpCdBodyBase const& cdBodyA,
    hknpCdBodyBase const& cdBodyB,
    hknpManifoldCollisionCache const* cache,
    hknpManifold const* manifold,
    hknpContactJacobian* jac,
    int mxJacIdx)
{
    float const* factors = 0;
    if (*(unsigned char const*)((char const*)cache + 0x15) & 4)
    {
        int idx = ((cache->m_contactPointData >> 8) & 0xf)
                + cache->m_numContactPoints * 4;
        factors = (float const*)((char const*)cache + (idx << 2));
    }
    hknpContactJacobianUtil::scaleEffectiveMass(tl.m_contactSolverType, jac, factors[2]);
    hknpContactJacobianUtil::scalePenetrations(tl.m_contactSolverType, jac, factors[1]);
}
}   // namespace f4m_14177f810

// @f4 0x14177f8d0
namespace f4m_14177f8d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc5928[];

Object* FUN_14177f8d0(Object* apArg1)
{
    apArg1->m0 = DAT_142dc5928;
    return apArg1;
}
}   // namespace f4m_14177f8d0

// @f4 0x14177f8f0
namespace f4m_14177f8f0 {
extern void FUN_14177fa30(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141894920(uint32_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14177f8f0(uint64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)
{
  uint8_t buffer28 [16];
  uint8_t buffer18 [16];

  FUN_14177fa30((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument7), (uint64_t)(buffer18), (uint64_t)(buffer28));
  FUN_141894920((uint32_t)(*(uint32_t *)(argument2 + 0x40)), (uint64_t)(argument8), (uint64_t)(argument3), (uint64_t)(buffer18), (uint64_t)(buffer28));
  return;
}
}   // namespace f4m_14177f8f0

// @f4 0x14177f970
namespace f4m_14177f970 {
extern void FUN_1416b2e70(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1416b3160(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_14177fa30(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14177f970(uint64_t argument1,uint64_t argument2,uint64_t argument3,int64_t argument4, int64_t argument5,uint64_t argument6,uint64_t argument7)
{
  uint8_t buffer128 [16];
  uint8_t buffer118 [16];
  uint8_t buffer108 [256];

  FUN_1416b3160((uint64_t)(argument3), (uint64_t)(argument7), (uint64_t)(*(uint64_t *)(argument4 + 0x10)), (uint64_t)(*(uint64_t *)(argument5 + 0x10)), (uint64_t)(buffer108));
  FUN_14177fa30((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(buffer108), (uint64_t)(buffer128), (uint64_t)(buffer118));
  FUN_1416b2e70((uint64_t)(argument3), (uint64_t)(argument7), (uint64_t)(buffer128), (uint64_t)(buffer118));
  return;
}
}   // namespace f4m_14177f970

// @f4 0x14177fb60
namespace f4m_14177fb60 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_14177fb60(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_14177fb60

// @f4 0x14177fba0
namespace f4m_14177fba0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* FUN_14177fba0(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_14177fba0

// @f4 0x14177fbe0
namespace f4m_14177fbe0 {
struct Obj_14177fbe0
{
    int FUN_14177fbe0();
};

int Obj_14177fbe0::FUN_14177fbe0()
{
    return 0xc;
}
}   // namespace f4m_14177fbe0

// @f4 0x14177fbf0
namespace f4m_14177fbf0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
    hkUint32 m_serialAndIndex;
};

struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(1), m_primaryType(primaryType),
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

struct hknpBody
{
    char pad0[0x60];
    hknpBodyId m_id;
};

struct hknpManifoldCollisionCache
{
    char pad0[0x24];
    hkUint8 m_bodyAndMaterialFlags;
};

struct hknpCdBody
{
    const hknpBody* m_body;
    char pad8[0x20];
    hkUint32 m_shapeKey;
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x3a0];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};

class hknpModifierSharedData;

struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(3, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent
{
    enum Status { MANIFOLD_CREATED = 0, MANIFOLD_DESTROYED = 1 };

    hknpManifoldStatusEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(1, sizeof(hknpManifoldStatusEvent), idA, idB)
    {
    }

    hkUint32 m_shapeKeys[2];
    hkUint8 m_status;
    hknpManifoldCollisionCache* m_manifoldCache;
    char pad28[8];
};

class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        void* m_manifold;
    };
    virtual ~hknpModifier() {}
};

class hknpManifoldEventCreator : public hknpModifier
{
public:
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, ManifoldCreatedCallbackInput* __restrict info);
};

// src: PC_PDB_2019 0x14177fbf0
void hknpManifoldEventCreator::manifoldCreatedCallback(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    ManifoldCreatedCallbackInput* __restrict info)
{
    hknpManifoldCollisionCache* cache = info->m_collisionCache;
    if (cache->m_bodyAndMaterialFlags & 0x20)
    {
        const hkUint32 shapeKeyB = cdBodyB.m_shapeKey;
        const hkUint32 shapeKeyA = cdBodyA.m_shapeKey;
        hknpManifoldStatusEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_status = hknpManifoldStatusEvent::MANIFOLD_CREATED;
        event.m_manifoldCache = cache;
        event.m_shapeKeys[0] = shapeKeyA;
        event.m_shapeKeys[1] = shapeKeyB;
        tl.execCommand(event);
    }
}
}   // namespace f4m_14177fbf0

// @f4 0x14177fc70
namespace f4m_14177fc70 {
struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
    hkUint32 m_serialAndIndex;
};

struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(1), m_primaryType(primaryType),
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

struct hknpBody
{
    char pad0[0x60];
    hknpBodyId m_id;
};

struct hknpManifoldCollisionCache
{
    char pad0[0x24];
    hkUint8 m_bodyAndMaterialFlags;
};

struct hknpCdBody
{
    const hknpBody* m_body;
    char pad8[0x20];
    hkUint32 m_shapeKey;
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x3a0];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};

class hknpModifierSharedData;

struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(3, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};

struct hknpManifoldBase
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_gskPosition;
    void* m_shapeA;
    void* m_shapeB;
    hkVector4f m_positions[4];
};

struct hknpManifold : public hknpManifoldBase
{
    hkUint8 m_pad80[0x93 - 0x80];
    hkUint8 m_manifoldType;
    hkUint8 m_pad94[0xa8 - 0x94];
    hknpManifoldCollisionCache* m_collisionCache;
};

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent
{
    enum Status { MANIFOLD_CREATED = 0, MANIFOLD_DESTROYED = 1 };

    hknpManifoldStatusEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(1, sizeof(hknpManifoldStatusEvent), idA, idB)
    {
    }

    hkUint32 m_shapeKeys[2];
    hkUint8 m_status;
    hknpManifoldCollisionCache* m_manifoldCache;
    char pad28[8];
};

class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        void* m_manifold;
    };
    virtual ~hknpModifier() {}
};

struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent
{
    hknpManifoldProcessedEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(2, sizeof(hknpManifoldProcessedEvent), idA, idB)
    {
    }

    hkUint32 m_shapeKeys[2];
    hkUint8 m_manifoldType;
    hkUint8 m_isNewManifold;
    hknpManifoldCollisionCache* m_manifoldCache;
    hknpManifoldBase m_manifold;
};

class hknpManifoldEventCreator : public hknpModifier
{
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x14177fc70
void hknpManifoldEventCreator::manifoldProcessCallback(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    hknpManifold* __restrict manifold)
{
    hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    if (cache->m_bodyAndMaterialFlags & 0x40)
    {
        const hkUint32 shapeKeyB = cdBodyB.m_shapeKey;
        const hkUint32 shapeKeyA = cdBodyA.m_shapeKey;
        hknpManifoldProcessedEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_manifoldType = manifold->m_manifoldType;
        event.m_manifold = *manifold;
        event.m_shapeKeys[0] = shapeKeyA;
        event.m_shapeKeys[1] = shapeKeyB;
        event.m_isNewManifold = 0;
        event.m_manifoldCache = cache;
        tl.execCommand(event);
    }
}
}   // namespace f4m_14177fc70

// @f4 0x14177fd80
namespace f4m_14177fd80 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
    hkUint32 m_serialAndIndex;
};

struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(1), m_primaryType(primaryType),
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

struct hknpBody
{
    char pad0[0x60];
    hknpBodyId m_id;
};

struct hknpManifoldCollisionCache
{
    char pad0[0x24];
    hkUint8 m_bodyAndMaterialFlags;
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    char pad8[0x20];
    hkUint32 m_shapeKey;
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x3a0];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};

class hknpModifierSharedData;

struct hknpCollisionCacheDestructReason
{
    enum Enum { UNKNOWN };
};

struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(3, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent
{
    enum Status { MANIFOLD_CREATED = 0, MANIFOLD_DESTROYED = 1 };

    hknpManifoldStatusEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(1, sizeof(hknpManifoldStatusEvent), idA, idB)
    {
    }

    hkUint32 m_shapeKeys[2];
    hkUint8 m_status;
    hknpManifoldCollisionCache* m_manifoldCache;
    char pad28[8];
};

class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        void* m_manifold;
    };
    virtual ~hknpModifier() {}
};

class hknpManifoldEventCreator : public hknpModifier
{
public:
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* __restrict cache,
        hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x14177fd80
void hknpManifoldEventCreator::manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
    hknpManifoldCollisionCache* __restrict cache, hknpCollisionCacheDestructReason::Enum reason)
{
    if (cache->m_bodyAndMaterialFlags & 0x20)
    {
        const hkUint32 shapeKeyB = cdBodyB.m_shapeKey;
        const hkUint32 shapeKeyA = cdBodyA.m_shapeKey;
        hknpManifoldStatusEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_status = hknpManifoldStatusEvent::MANIFOLD_DESTROYED;
        event.m_manifoldCache = 0;
        event.m_shapeKeys[0] = shapeKeyA;
        event.m_shapeKeys[1] = shapeKeyB;
        tl.execCommand(event);
    }
}
}   // namespace f4m_14177fd80

// @f4 0x14177fe00
namespace f4m_14177fe00 {
class hknpWorld;
class hknpBodyQuality;
class hknpModifierManager;
class hknpShapeTagCodec;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;
class hknpDeactivationStepInfo;
class hknpSpaceSplitterData;
class hkThreadLocalBlockStreamAllocator;
class hknpCsContactJacInjector;
class hknpTriangleShape;
class hknpShape;
class hknpMotion;
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpIdxRange;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;
template <class T> class hknpGrid;

// src: Reasoned from command header size and the event dispatch fields.
class hkCommand {
public:
    enum PrimaryType : uint8_t { TYPE_PHYSICS_EVENT = 1 };
    enum DispatchType : uint16_t { DISPATCH_END_OF_STEP = 2 };

    inline hkCommand(int size, PrimaryType primaryType, uint8_t secondaryType, DispatchType dispatchType)
        : m_size(static_cast<uint16_t>(size)), m_primaryType(primaryType), m_secondaryType(secondaryType),
          m_dispatchType(dispatchType)
    {}

    uint16_t m_size;
    PrimaryType m_primaryType;
    uint8_t m_secondaryType;
    DispatchType m_dispatchType;
};

// src: PC_PDB_2019 0x141769700
class hkBlockStreamCommandWriter : public hkReferencedObject {
public:
    virtual void exec(const hkCommand& command);
};

// src: PC_PDB_2019 0x14177fe00
class hknpSimulationThreadContext {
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
    __declspec(align(16)) std::aligned_storage<240, 16>::type m_triangleShapePrototype1;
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
    __declspec(align(16)) std::aligned_storage<256, 16>::type m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
};

// src: Reasoned body prefix and body ID from the manifold event payload.
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<uint32_t, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

class hknpBody {
public:
    hkTransformf m_transform;
    std::aligned_storage<16, 16>::type m_aabb;
    const hknpShape* m_shape;
    uint32_t m_flags;
    uint32_t m_motionId;
    hknpBodyId m_id;
};

// src: PC_PDB_2019 0x14177fe00
struct hknpCdBodyBase {
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    uint32_t m_shapeKey;
};

// src: PC_PDB_2019 0x14177fe00
struct hknpGskCollisionCache {
    std::aligned_storage<32, 16>::type m_gskData;
};

struct hknpManifoldCollisionCache : hknpGskCollisionCache {
    enum CollisionFlag { ENABLE_MANIFOLD_PROCESSED_EVENTS = 0x40 };

    uint32_t m_manifoldSolverInfo;
    hkFlags<CollisionFlag, uint32_t> m_collisionFlags;
};

// src: PC_PDB_2019 type names. Command construction is inferred from the event fields.
class hknpEvent : public hkCommand {
public:
    inline hknpEvent(int size, uint8_t type)
        : hkCommand(size, TYPE_PHYSICS_EVENT, type, DISPATCH_END_OF_STEP)
    {}
};

class hknpBinaryBodyEvent : public hknpEvent {
public:
    inline hknpBinaryBodyEvent(int size, uint8_t type, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
        : hknpEvent(size, type)
    {
        // Q14: Store the second body ID before the first.
        m_bodyIds[1] = bodyIdB;
        m_bodyIds[0] = bodyIdA;
    }

    hknpBodyId m_bodyIds[2];
};

// src: PC_PDB_2019 0x141739b30 for the event name. Payload names are reasoned.
class hknpManifoldProcessedEvent : public hknpBinaryBodyEvent {
public:
    enum { MANIFOLD_PROCESSED = 3 };
    enum { INVALID_JACOBIAN_INDEX = -1 };

    inline hknpManifoldProcessedEvent(hknpBodyId bodyIdA, hknpBodyId bodyIdB,
                                      uint32_t shapeKeyA, uint32_t shapeKeyB)
        : hknpBinaryBodyEvent(sizeof(*this), MANIFOLD_PROCESSED, bodyIdA, bodyIdB)
    {
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
        m_numContactPoints = 0;
        m_manifoldType = 0;
    }

    uint32_t m_shapeKeys[2];
    uint8_t m_numContactPoints;
    uint8_t m_manifoldType;
    const hknpManifoldCollisionCache* m_collisionCache;
    const hknpStreamContactJacobian* m_contactJacobian;
    int m_contactJacobianIndex;
    __declspec(align(16)) std::aligned_storage<112, 16>::type m_contactPoints;
};

class hknpManifoldEventCreator {
public:
    virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl,
                                           const hknpSolverInfo& solverInfo,
                                           const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB,
                                           hknpManifoldCollisionCache* cache,
                                           hknpStreamContactJacobian* jac);
};

static_assert(sizeof(hknpManifoldProcessedEvent) == 176, "Manifold processed command size");
static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 928, "Command writer offset");
static_assert(offsetof(hknpBody, m_id) == 96, "Body ID offset");

// src: PC_PDB_2019 0x14177fe00
void hknpManifoldEventCreator::postContactJacobianReused(const hknpSimulationThreadContext& tl,
                                                        const hknpSolverInfo&,
                                                        const hknpCdBodyBase& cdBodyA,
                                                        const hknpCdBodyBase& cdBodyB,
                                                        hknpManifoldCollisionCache* cache,
                                                        hknpStreamContactJacobian*)
{
    if (cache->m_collisionFlags.anyIsSet(hknpManifoldCollisionCache::ENABLE_MANIFOLD_PROCESSED_EVENTS)) {
        hknpManifoldProcessedEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id,
                                         cdBodyA.m_shapeKey, cdBodyB.m_shapeKey);
        event.m_collisionCache = cache;
        event.m_contactJacobianIndex = hknpManifoldProcessedEvent::INVALID_JACOBIAN_INDEX;
        tl.m_commandWriter->exec(event);
    }
}
}   // namespace f4m_14177fe00
