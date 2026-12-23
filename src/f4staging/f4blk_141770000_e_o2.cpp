// src/f4staging/f4blk_141770000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>

// @f4 0x14177e0d0
namespace f4m_14177e0d0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

class hknpBodyQualityLibrary
{
public:
    unsigned char m_pad_0000[544];
};

class hknpWorld
{
public:
    unsigned int getStepCount() const;

    unsigned char m_pad_0000[0x3FC];                         // +0x000
    unsigned int m_stepCount;                                                     // +0x3FC
    unsigned char m_pad_x[0x690 - 0x400];                    // +0x400
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x14177e0d0
unsigned int hknpWorld::getStepCount() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_stepCount;
}
}   // namespace f4m_14177e0d0

// @f4 0x14177e180
namespace f4m_14177e180 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e180 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e180
template <>
void hkRefPtr<Obj_14177e180>::setAndDontIncrementRefCount(Obj_14177e180* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e180

// @f4 0x14177e1f0
namespace f4m_14177e1f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    void setAndDontIncrementRefCount(T* e);
    T* m_pntr;
};

class hknpNarrowPhaseTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177e1f0
template <>
void hkRefPtr<hknpNarrowPhaseTask>::setAndDontIncrementRefCount(hknpNarrowPhaseTask* e) {
    if (m_pntr && m_pntr != e)
        m_pntr->removeReference();
    m_pntr = e;
}
}   // namespace f4m_14177e1f0

// @f4 0x14177e260
namespace f4m_14177e260 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e260 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e260
template <>
void hkRefPtr<Obj_14177e260>::setAndDontIncrementRefCount(Obj_14177e260* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e260

// @f4 0x14177e2d0
namespace f4m_14177e2d0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e2d0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e2d0
template <>
void hkRefPtr<Obj_14177e2d0>::setAndDontIncrementRefCount(Obj_14177e2d0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e2d0

// @f4 0x14177e340
namespace f4m_14177e340 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e340 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e340
template <>
void hkRefPtr<Obj_14177e340>::setAndDontIncrementRefCount(Obj_14177e340* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e340

// @f4 0x14177e3b0
namespace f4m_14177e3b0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e3b0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e3b0
template <>
void hkRefPtr<Obj_14177e3b0>::setAndDontIncrementRefCount(Obj_14177e3b0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e3b0

// @f4 0x14177e490
namespace f4m_14177e490 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpBody;
class hknpMotion;
class hknpShape;
class hknpBodyQuality;
struct hknpManifold;
struct hknpContactJacobian;

// src: reasoned partial material layout and contact impulse fields
class hknpMaterial {
public:
    hkStringPtr m_name;
    hkUlong m_userData;
    hkUint32 m_flags;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
};

// src: reasoned collision body prefix and material member
struct hknpCdBodyBase {
    const hknpBody* m_body;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpBodyQuality* m_quality;
    const hknpMaterial* m_material;
    hkUint32 m_shapeKey;
    hkUint32 m_collisionFilterInfo;
};

// src: PC_PDB_2019
struct hknpCdBody : hknpCdBodyBase {
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

// src: reasoned partial manifold cache layout and contact impulse fields
struct hknpManifoldCollisionCache {
    hkUint32 m_bodyIdA;
    hkUint32 m_bodyIdB;
    hkUint32 m_shapeKeyA;
    hkUint32 m_shapeKeyB;
    hknpContactJacobian* m_jacobian;
    hkVector4f m_separatingNormal;
    float m_linearTim;
    hkHalf m_friction;
    hkHalf m_restitution;
    hkHalf m_maxContactImpulse;
    hkUint8 m_fractionOfClippedImpulseToApply;
};

// src: PC_PDB_2019
class hknpModifier {
public:
    struct ManifoldCreatedCallbackInput {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        hknpManifold* m_manifold;
    };

    virtual ~hknpModifier();
    virtual int getEnabledFunctions();
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info);
};

// src: PC_PDB_2019
class hknpContactImpulseClippedEventCreator : public hknpModifier {
public:
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info);
};

// src: reasoned scale for the cached clipped impulse fraction
extern const float DAT_142c75d78;

// src: PC_PDB_2019 0x14177e490
void hknpContactImpulseClippedEventCreator::manifoldCreatedCallback(
    const hknpSimulationThreadContext&, const hknpModifierSharedData&,
    const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    ManifoldCreatedCallbackInput* __restrict info)
{
    const hknpMaterial& materialA = *cdBodyA.m_material;
    const hknpMaterial& materialB = *cdBodyB.m_material;
    hkSimdFloat32 maxContactImpulse;
    maxContactImpulse.setMin(hkSimdFloat32::fromFloat(materialA.m_maxContactImpulse),
                             hkSimdFloat32::fromFloat(materialB.m_maxContactImpulse));
    const float scaledFraction = hkMath::min2(materialA.m_fractionOfClippedImpulseToApply,
                                              materialB.m_fractionOfClippedImpulseToApply) *
                                 DAT_142c75d78;
    hknpManifoldCollisionCache* cache = info->m_collisionCache;
    maxContactImpulse.store<1>(&cache->m_maxContactImpulse);
    cache->m_fractionOfClippedImpulseToApply = static_cast<hkUint8>(scaledFraction);
}
}   // namespace f4m_14177e490

// @f4 0x14177e510
namespace f4m_14177e510 {
// src: PC_PDB_2019 0x14177e510
// void hknpContactImpulseClippedEventCreator::postContactImpulseClipped(const hknpSimulationThreadContext& tl,
//     const hknpModifier::ContactSolverCallbackInput& input, const hkReal& sumContactImpulseUnclipped,
//     const hkReal& sumContactImpulseClipped)
// (Havok/Physics/Physics/Dynamics/Modifier/EventCreators/ContactImpulseClipped/hknpContactImpulseClippedEventCreator.cpp):
// posts a contact-impulse-clipped event for the contact to the thread's command writer.

typedef float hkReal;

// src: Havok (hkCommand header: padded size, filter bits, primary and secondary type)
class hkCommand
{
public:
    hkCommand(unsigned char primaryType, unsigned short secondaryType, unsigned short sizeInBytes)
    {
        m_sizePaddedTo16 = sizeInBytes;
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    unsigned short m_sizePaddedTo16;   // 00
    unsigned char m_filterBits;        // 02
    unsigned char m_primaryType;       // 03
    unsigned short m_secondaryType;    // 04
};

// src: Havok (hkBlockStreamCommandWriter, reduced to the virtual it uses)
class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void exec(const hkCommand& command);
};

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}

    unsigned int m_serialAndIndex;
};

// src: PC_PDB_2019 (hknpContactSolverType)
struct hknpContactSolverType
{
    enum Enum
    {
        STABILIZED = 0
    };
};

struct hknpContactJacobian;

// src: PC_PDB_2019 (hknpContactJacobianUtil::getBodyIdA / getBodyIdB)
hknpBodyId FUN_141894570(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian);
hknpBodyId FUN_141894580(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian);

// src: PC_PDB_2019 (hknpSimulationThreadContext, fields this function uses)
class hknpSimulationThreadContext
{
public:
    char unk000[0x40];
    hknpContactSolverType::Enum m_contactSolverType;    // 040
    char unk044[0x3a0 - 0x44];
    hkBlockStreamCommandWriter* m_commandWriter;        // 3a0
};

// src: PC_PDB_2019 (hknpModifier)
class hknpModifier
{
public:
    // src: PC_PDB_2019 (hknpModifier::ContactSolverCallbackInput)
    struct ContactSolverCallbackInput
    {
        const hknpContactJacobian* m_contactJacobian;                  // 00
        const hknpContactJacobian* m_contactJacobianInMainMemory;      // 08
        void* m_collisionCache;                                        // 10
        int m_manifoldIndex;                                           // 18
        unsigned int m_wasImpulseClipped;                              // 1c
    };

    virtual ~hknpModifier();
};

// src: Havok (hknpEvent: primary command type 3)
struct hknpEvent : public hkCommand
{
    hknpEvent(unsigned short secondaryType, unsigned short sizeInBytes) : hkCommand(3, secondaryType, sizeInBytes) {}
};

// src: Havok (hknpBinaryBodyEvent)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(unsigned short secondaryType, unsigned short sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
        : hknpEvent(secondaryType, sizeInBytes)
    {
        m_bodyIds[0] = bodyIdA;
        m_bodyIds[1] = bodyIdB;
    }

    hknpBodyId m_bodyIds[2];   // 08
};

// src: Havok (hknpContactSolverEvent)
struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
    hknpContactSolverEvent(unsigned short secondaryType, unsigned short sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB,
                           const hknpSimulationThreadContext& tl, const hknpModifier::ContactSolverCallbackInput& input)
        : hknpBinaryBodyEvent(secondaryType, sizeInBytes, bodyIdA, bodyIdB)
    {
        m_contactJacobian = input.m_contactJacobian;
        m_manifoldIndex = (unsigned char)input.m_manifoldIndex;
        m_contactSolverType = (unsigned char)tl.m_contactSolverType;
    }

    const hknpContactJacobian* m_contactJacobian;   // 10
    unsigned char m_manifoldIndex;                  // 18
    unsigned char m_contactSolverType;              // 19
};

// src: Havok (hknpContactImpulseClippedEvent: event type 4)
struct hknpContactImpulseClippedEvent : public hknpContactSolverEvent
{
    hknpContactImpulseClippedEvent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, const hknpSimulationThreadContext& tl,
                                   const hknpModifier::ContactSolverCallbackInput& input, const hkReal& sumContactImpulseUnclipped)
        : hknpContactSolverEvent(4, 0x30, bodyIdA, bodyIdB, tl, input)
    {
        m_sumContactImpulseUnclipped = sumContactImpulseUnclipped;
    }

    hkReal m_sumContactImpulseUnclipped;   // 20
};

// src: PC_PDB_2019 (hknpContactImpulseClippedEventCreator)
class hknpContactImpulseClippedEventCreator : public hknpModifier
{
public:
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input,
                                           const hkReal& sumContactImpulseUnclipped, const hkReal& sumContactImpulseClipped);
};

void hknpContactImpulseClippedEventCreator::postContactImpulseClipped(const hknpSimulationThreadContext& tl,
    const ContactSolverCallbackInput& input, const hkReal& sumContactImpulseUnclipped, const hkReal& sumContactImpulseClipped)
{
    hknpBodyId bodyIdA = FUN_141894570(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdB = FUN_141894580(tl.m_contactSolverType, input.m_contactJacobian);
    hknpContactImpulseClippedEvent event(bodyIdA, bodyIdB, tl, input, sumContactImpulseUnclipped);
    tl.m_commandWriter->exec(event);
}
}   // namespace f4m_14177e510

// @f4 0x14177e5f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14177e5f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14177e5f0 (symbol map: hknpContactImpulseEventCreator::manifoldDestroyedCallback; the command
//      writer at hknpSimulationThreadContext+0x3a0 is an hkBlockStreamCommandWriter, whose exec(const hkCommand&) is
//      vtable slot 0x20; the event is a 0x40-byte hkCommand of primary type 3 (physics events), sub type 3, laid out
//      as in the sibling postContactSolve 0x14177e690)

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId14177e5f0 : public hknpBodyIdBase
{
    hknpBodyId14177e5f0() {}
};

class hkCommand14177e5f0
{
public:
    hkCommand14177e5f0(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
    {
        m_sizePaddedTo16 = hkUint16(sizeInBytes);
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    hkUint16 m_sizePaddedTo16;   // 00
    hkUint8 m_filterBits;        // 02
    hkUint8 m_primaryType;       // 03
    hkUint16 m_secondaryType;    // 04
};

struct hknpBinaryBodyEvent14177e5f0 : public hkCommand14177e5f0
{
    hknpBinaryBodyEvent14177e5f0(hkUint16 type, int sizeInBytes, hknpBodyId14177e5f0 idA, hknpBodyId14177e5f0 idB)
        : hkCommand14177e5f0(3, type, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }

    hknpBodyId14177e5f0 m_bodyIds[2];   // 08
};

struct hknpManifoldCollisionCache;

struct hknpContactImpulseEvent14177e5f0 : public hknpBinaryBodyEvent14177e5f0
{
    enum Status
    {
        STATUS_NONE = 0,
        STATUS_STARTED = 1,
        STATUS_FINISHED = 2,
        STATUS_CONTINUED = 3
    };

    hknpContactImpulseEvent14177e5f0(hknpBodyId14177e5f0 idA, hknpBodyId14177e5f0 idB)
        : hknpBinaryBodyEvent14177e5f0(3, sizeof(hknpContactImpulseEvent14177e5f0), idA, idB)
    {
    }

    hknpManifoldCollisionCache* m_manifoldCache;   // 10
    hkUint8 m_manifoldIndex;                       // 18
    hkUint8 m_solverStep;                          // 19
    hkUint8 unk1a[6];                              // 1a
    hkUint8 m_status;                              // 20
    hkUint8 unk21[3];                              // 21
    hkReal m_frictionImpulse;                      // 24
    hkUint8 unk28[8];                              // 28
    hkVector4 m_contactImpulses;                   // 30
};

class hkBlockStreamCommandWriter14177e5f0 : public hkReferencedObject
{
public:
    virtual void exec(const hkCommand14177e5f0& command);   // 20
};

class hknpSimulationThreadContext
{
public:
    uint8_t unk000[0x40];
    int m_solverStep;                                // 40
    uint8_t unk044[0x3a0 - 0x44];
    hkBlockStreamCommandWriter14177e5f0* m_commandWriter;     // 3a0
};

class hknpModifierSharedData;

struct hknpBody14177e5f0
{
    uint8_t unk00[0x60];
    hknpBodyId14177e5f0 m_id;   // 60
};

struct hknpCdBodyBase
{
    const hknpBody14177e5f0* m_body;   // 00
};

struct hknpManifoldCollisionCache
{
    enum ImpulseEventFlags
    {
        IMPULSE_EVENT_ENABLED = 1 << 0,
        IMPULSE_EVENT_STARTED = 1 << 1,
        IMPULSE_EVENT_REPORT_FINISHED = 1 << 2
    };

    uint8_t unk00[0x23];
    hkUint8 m_impulseEventFlags;   // 23
};

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        UNKNOWN = 0
    };
};

// src: RTTI
class hknpContactImpulseEventCreator
{
public:
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                           const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* __restrict cache,
                                           hknpCollisionCacheDestructReason::Enum reason);
};

void hknpContactImpulseEventCreator::manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                                               const hknpModifierSharedData& sharedData,
                                                               const hknpCdBodyBase& cdBodyA,
                                                               const hknpCdBodyBase& cdBodyB,
                                                               hknpManifoldCollisionCache* __restrict cache,
                                                               hknpCollisionCacheDestructReason::Enum reason)
{
    const int flags = hknpManifoldCollisionCache::IMPULSE_EVENT_ENABLED |
                      hknpManifoldCollisionCache::IMPULSE_EVENT_REPORT_FINISHED;
    if ((cache->m_impulseEventFlags & flags) == flags) {
        hknpContactImpulseEvent14177e5f0 event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_manifoldCache = 0;
        event.m_manifoldIndex = 0;
        event.m_solverStep = hkUint8(tl.m_solverStep);
        event.m_status = hknpContactImpulseEvent14177e5f0::STATUS_FINISHED;
        event.m_frictionImpulse = 0.0f;
        event.m_contactImpulses = hkVector4::getConstant<HK_QUADREAL_0>();
        tl.m_commandWriter->exec(event);
    }
}
}   // namespace f4m_14177e5f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177e840
namespace f4m_14177e840 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;

class hkHalf {
public:
    operator float() const
    {
        int bits = static_cast<int>(m_value) << 16;
        return *reinterpret_cast<const float*>(&bits);
    }

    int16_t m_value;
};

struct hknpMaterial {
    uint8_t unk00[0x24];
    uint8_t m_massChangerCategory;      // +0x24
    uint8_t unk25;
    hkHalf m_massChangerHeavyObjectFactor; // +0x26
};

struct hknpCdBody {
    void* unk00[4];
    const hknpMaterial* m_material; // +0x20
};

struct hknpManifold {
    uint8_t unk00[0xe0];
    __m128 m_massChangerScaleA; // +0xE0
    __m128 m_massChangerScaleB; // +0xF0
};

class hknpModifier {
public:
    virtual ~hknpModifier();
};

class hknpMassChangerModifier : public hknpModifier {
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                         const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpManifold* manifold);
};

// Scales the contact masses so the debris body of a debris/heavy pair yields to the other body.
void hknpMassChangerModifier::manifoldProcessCallback(const hknpSimulationThreadContext& tl,
                                                      const hknpModifierSharedData& sharedData,
                                                      const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
                                                      hknpManifold* manifold)
// src: PC_PDB_2019 0x14177e840
{
    bool debrisA = cdBodyA.m_material->m_massChangerCategory == 1;
    bool debrisB = cdBodyB.m_material->m_massChangerCategory == 1;
    const hknpMaterial* heavy = debrisB ? cdBodyA.m_material : cdBodyB.m_material;
    float factor = heavy->m_massChangerHeavyObjectFactor;
    float ratio = (factor - 1.0f) / (factor + 1.0f);
    __m128 debrisScale = _mm_set1_ps(1.0f + ratio);
    __m128 heavyScale = _mm_set1_ps(1.0f - ratio);
    if (debrisA) {
        manifold->m_massChangerScaleA = debrisScale;
        manifold->m_massChangerScaleB = heavyScale;
    } else if (debrisB) {
        manifold->m_massChangerScaleA = heavyScale;
        manifold->m_massChangerScaleB = debrisScale;
    }
}
}   // namespace f4m_14177e840

// @f4 0x14177e8e0
namespace f4m_14177e8e0 {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad FUN_14177e8e0(const hkQuad& q);
}

// src: PC_PDB_2019 0x14177e8e0
hkQuad hkMath::FUN_14177e8e0(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace f4m_14177e8e0

// @f4 0x14177e900
namespace f4m_14177e900 {
struct hknpWorld;
struct hknpBodyQuality;
struct hknpMotionProperties;
struct hknpModifierManager;
struct hknpShapeTagCodec;
struct hknpTriangleShape;
struct hknpDeactivationThreadData;
struct hknpSolverStepInfo;
struct hknpDeactivationStepInfo;
struct hknpIdxRange;
template <class T> struct hknpGrid;
struct hknpSpaceSplitterData;
struct hkThreadLocalBlockStreamAllocator;
struct hknpCsContactJacInjector;
struct hknpCommandGrid;
struct hknpMaterial;
class hkCommand;
class hkBlockStreamCommandWriter;
struct hknpShape;
struct hkTransformf;
struct hknpManifold;

enum hknpContactSolverType {
    HKNP_CONTACT_SOLVER_TYPE_INVALID = 0
};

struct hknpBodyId {
    hknpBodyId() {}
    uint32_t m_serialAndIndex;
};

struct __declspec(align(16)) hknpInplaceTriangleShape {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70,
        unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
};

template <class T>
struct __declspec(align(16)) hkBlockStream {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70,
        unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8,
        unkF0, unkF8;
};

struct __declspec(align(16)) hkBlockStreamBaseLinkedRange {
    uint64_t unk00, unk08, unk10, unk18;
};

class hknpSimulationThreadContext {
public:
    hknpWorld* m_world;
    const hknpBodyQuality* m_qualities;
    unsigned int m_numQualities;
    uint32_t unk14;
    const hknpMaterial* m_materials;
    unsigned int m_numMaterials;
    uint32_t unk24;
    const hknpMotionProperties* m_motionProperties;
    hknpModifierManager* m_modifierManager;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpContactSolverType m_contactSolverType;
    uint32_t unk44;
    uint64_t unk48;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hknpTriangleShape* m_triangleShapePrototypes[2];
    hknpDeactivationThreadData* m_deactivationData;
    hknpSolverStepInfo* m_solverStepInfo;
    hknpDeactivationStepInfo* m_deactivationStepInfo;
    hknpGrid<hknpIdxRange>* m_cellIdxToGlobalSolverId;
    hknpSpaceSplitterData* m_spaceSplitterData;
    bool m_useHeapMemoryForJacobians;
    uint8_t unk269, unk26A, unk26B, unk26C, unk26D, unk26E, unk26F;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkBlockStream<hkCommand> m_commandBlockStream;
    hkBlockStreamCommandWriter* m_commandWriter;
    hknpCommandGrid* m_commandGrid;
    hkBlockStreamBaseLinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 0x3a0, "layout");
static_assert(sizeof(hknpSimulationThreadContext) == 0x3e0, "layout");

class hkCommand {
public:
    hkCommand(unsigned char primaryType, unsigned short secondaryType, int sizeInBytes) {
        m_sizePaddedTo16 = static_cast<unsigned short>((sizeInBytes + 15) & ~15);
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

class hkBlockStreamCommandWriter {
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void exec(const hkCommand& command);
};

struct hknpBody {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t m_flags;
    uint32_t unk44;
    uint64_t unk48, unk50, unk58;
    hknpBodyId m_id;
};

struct hknpMaterial {
    uint64_t unk00, unk08;
    uint8_t m_triggerType;
};

struct hknpCdBodyBase {
    const hknpBody* m_body;
    const void* unk08;
    const void* unk10;
    const void* unk18;
    const hknpMaterial* m_material;
    uint32_t m_shapeKey;
    uint32_t unk2C;
};

struct hknpCdBody : public hknpCdBodyBase {
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

static_assert(offsetof(hknpCdBody, m_leafShape) == 48, "layout");
static_assert(offsetof(hknpCdBody, m_transform) == 56, "layout");
static_assert(sizeof(hknpCdBody) == 64, "layout");

struct hknpManifoldCollisionCache {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t m_bodyAndMaterialFlags;
    uint64_t unk10, unk18;
    uint8_t unk20, unk21, unk22;
    uint8_t m_triggerFlags;
    uint32_t m_disabledModifiers;
    uint64_t unk28, unk30;
    uint16_t m_maxNumContacts;
    uint8_t m_numContacts;
};

struct hknpTriggerEvent : public hkCommand {
    enum Source {
        SOURCE_TRIGGER_VOLUME = 1
    };

    enum Status {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1
    };

    hknpTriggerEvent(
        hknpBodyId bodyIdA,
        hknpBodyId bodyIdB,
        Source source,
        Status status,
        uint32_t shapeKeyA,
        uint32_t shapeKeyB)
        : hkCommand(3, 0, sizeof(hknpTriggerEvent))
    {
        m_bodyIds[0] = bodyIdA;
        m_bodyIds[1] = bodyIdB;
        m_source = static_cast<uint8_t>(source);
        m_status = static_cast<uint8_t>(status);
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    hknpBodyId m_bodyIds[2];
    uint8_t m_source;
    uint8_t m_status;
    uint32_t m_shapeKeys[2];
};

class hknpModifierSharedData;

class hknpModifier {
public:
    struct ManifoldCreatedCallbackInput {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        hknpManifold* m_manifold;
    };

    virtual ~hknpModifier();
    virtual void v1();
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA,
        const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info) = 0;
};

class hknpTriggerModifier : public hknpModifier {
public:
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA,
        const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info);
};

// src: PC_PDB_2019 0x14177e900
void hknpTriggerModifier::manifoldCreatedCallback(
    const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData&,
    const hknpCdBody& cdBodyA,
    const hknpCdBody& cdBodyB,
    ManifoldCreatedCallbackInput* __restrict info)
{
    hknpManifoldCollisionCache* __restrict cache = info->m_collisionCache;
    cache->m_bodyAndMaterialFlags |= 4;
    if ((cdBodyA.m_body->m_flags | cdBodyB.m_body->m_flags) & 0x10) {
        if (((cdBodyA.m_body->m_flags & 0x10) && cdBodyA.m_material->m_triggerType == 3) ||
            ((cdBodyB.m_body->m_flags & 0x10) && cdBodyB.m_material->m_triggerType == 3)) {
            cache->m_maxNumContacts = 0;
            cache->m_numContacts = 0;
            return;
        }
        cache->m_disabledModifiers |= 0x200;
        hknpTriggerEvent event(
            cdBodyA.m_body->m_id,
            cdBodyB.m_body->m_id,
            hknpTriggerEvent::SOURCE_TRIGGER_VOLUME,
            hknpTriggerEvent::STATUS_ENTERED,
            cdBodyA.m_shapeKey,
            cdBodyB.m_shapeKey);
        tl.m_commandWriter->exec(event);
        cache->m_triggerFlags |= 8;
    } else {
        cache->m_disabledModifiers |= 0x200;
    }
}
}   // namespace f4m_14177e900

// @f4 0x14177ec00
namespace f4m_14177ec00 {
// src: PC_PDB_2019 0x14177ec00 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and enumerator names, layouts and virtual slots of the stand-in types below); the hknp classes are in source files the
// Havok 2014.1.0 SDK does not ship

struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155 (class, members m_sizePaddedTo16, m_filterBits, m_primaryType and m_secondaryType, the constructor): the header of a queued command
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

// src: PDB 1.10.155 (struct, the event type enumeration with its first enumerator, the constructor)
struct hknpEvent : public hkCommand
{
    enum EventType
    {
        TRIGGER = 0
    };

    hknpEvent(EventType type, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, static_cast<unsigned short>(type), sizeInBytes) {}
};

// src: PDB 1.10.155 (struct, member m_bodyIds, the constructor)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(EventType type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpEvent(type, sizeInBytes)
    {
        m_bodyIds[0] = bodyIdA;
        m_bodyIds[1] = bodyIdB;
    }

    hknpBodyId m_bodyIds[2];
};

// src: PDB 1.10.155 (struct, enumerations Source and Status, members m_source, m_status and m_shapeKeys, the constructor)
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

// src: PDB 1.10.155 (class, the command writer's exec slot): the stream the physics threads queue their commands into
class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void exec(const hkCommand& command);

    unsigned char unknown008b[0x30];
};

// src: PDB 1.10.155 (class, member m_commandWriter)
class hknpSimulationThreadContext
{
public:
    unsigned char unknown000[0x3a0];
    hkBlockStreamCommandWriter* m_commandWriter;
    unsigned char unknown3a8[0x38];
};

class hknpModifierSharedData
{
public:
    unsigned char unknown000[0x30];
};

class hknpBody
{
public:
    unsigned char unknown000[0x60];
    hknpBodyId m_id;
    unsigned char unknown064[0x1c];
};

// src: PDB 1.10.155 (struct, members m_body and m_shapeKey)
struct hknpCdBodyBase
{
    const hknpBody* m_body;
    unsigned char unknown008[0x20];
    unsigned int m_shapeKey;
    unsigned char unknown02c[4];
};

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        AABBS_DONT_OVERLAP = 0
    };
};

// src: PDB 1.10.155 (struct, members m_qualityFlagsOrTriggerFlags and m_manifoldSolverInfo with its flags byte, the two enumerations)
struct hknpManifoldCollisionCache
{
    enum QualityFlag
    {
        CUSTOM_NO_SHAPE_KEY_IN_CACHE = 0x4000
    };

    enum SolverFlag
    {
        WAS_TRIGGER_ENTERED = 8,
        WAS_TRIGGER_PENETRATING = 0x10
    };

    unsigned char unknown000[0xe];
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char unknown010[0x13];
    unsigned char m_solverFlags;
    unsigned char unknown024[0x2c];
};

// src: PDB 1.10.155 (class, base, manifoldDestroyedCallback)
class hknpModifier
{
public:
    virtual ~hknpModifier();
};

class hknpTriggerModifier : public hknpModifier
{
public:
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason);
};

void hknpTriggerModifier::manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                                    const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason)
{
    if (cache->m_solverFlags & hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED)
    {
        const unsigned int keyB = (cache->m_qualityFlagsOrTriggerFlags & hknpManifoldCollisionCache::CUSTOM_NO_SHAPE_KEY_IN_CACHE) ? 0xffffffff : cdBodyB.m_shapeKey;
        const unsigned int keyA = (cache->m_qualityFlagsOrTriggerFlags & hknpManifoldCollisionCache::CUSTOM_NO_SHAPE_KEY_IN_CACHE) ? 0xffffffff : cdBodyA.m_shapeKey;

        hknpTriggerEvent event(cdBodyA.m_body->m_id, keyA, cdBodyB.m_body->m_id, keyB, hknpTriggerEvent::SOURCE_NARROW_PHASE, hknpTriggerEvent::STATUS_EXITED);
        tl.m_commandWriter->exec(event);
    }

    cache->m_solverFlags &= ~(hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED | hknpManifoldCollisionCache::WAS_TRIGGER_PENETRATING);
}
}   // namespace f4m_14177ec00

// @f4 0x14177eca0
namespace f4m_14177eca0 {
extern uint64_t FUN_141894870(uint32_t, uint64_t, uint32_t);

void FUN_14177eca0(uint64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,uint64_t argument5,uint64_t argument6,int * argument7,uint64_t argument8)
{
  uint32_t *value1;
  int value2;

  value2 = 0;
  if (0 < *argument7) {
    do {
      value1 = (uint32_t *)FUN_141894870((uint32_t)(*(uint32_t *)(argument2 + 0x40)), (uint64_t)(argument8), (uint32_t)(value2));
      value2 = value2 + 1;
      *value1 = 0x3f800000;
    } while (value2 < *argument7);
  }
  return;
}
}   // namespace f4m_14177eca0

// @f4 0x14177eec0
namespace f4m_14177eec0 {
extern __m128 DAT_143828470;

void* FUN_1418eb650(void* allocator, uint32_t count, uint32_t size, uint32_t alignment);

void FUN_14177eec0(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4, void** holder)
{
    void** slot = holder;
    void* alloc = *slot;
    uint32_t count = 1;
    void* buffer = FUN_1418eb650(alloc, count, count + 0x1f, count + 0xf);
    __m128 value = DAT_143828470;
    __m128* values = static_cast<__m128*>(buffer);
    values[0] = value;
    values[1] = value;
}
}   // namespace f4m_14177eec0
