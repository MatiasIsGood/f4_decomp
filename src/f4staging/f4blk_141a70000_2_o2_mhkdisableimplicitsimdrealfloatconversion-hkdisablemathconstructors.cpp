// src/f4staging/f4blk_141a70000_2_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141a728c0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
namespace f4m_141a728c0 {
// hknpCharacterRigidBody::getGround (three-argument overload): averages the supporting
// contacts into ground -- surface normal and velocity are accumulated over the contact
// indices, each contact's point velocity (or its material's surface velocity) scaled by
// its sticky factor, then the normal is normalized and the sums divided by the count.
// Written after the Havok 2014.1.0 SDK headers (hkMonitorStream.h/.inl, hkThreadLocalData.h,
// hkContactPoint.h/.inl, hkFreeListArray.h, hkVector4f and hkSimdFloat32 in the shared
// prelude), whose HK_FORCE_INLINE is __forceinline on this compiler. The hknp world, body,
// motion, material and surface-velocity types are private stand-ins from their recorded
// layouts until include/ has them; the thread-local monitor slot is a placeholder global.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and .inl
class hkMonitorStream
{
public:
    static inline hkMonitorStream* getInstancePtr();
    static inline hkMonitorStream& getInstance();

    __forceinline char* getEnd() { return m_end; }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_time1;
        __forceinline void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;   // hkMonitorStream::hkMonitorStream__m_instance

inline hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return DAT_145b02f18.getData();
}

inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *getInstancePtr();
}

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (HK_TIMER_BEGIN / HK_TIMER_END)
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Tt" NAME; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Et"; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Physics/ContactPoint/hkContactPoint.h and .inl
class hkContactPoint
{
public:
    const hkVector4f& getPosition() const { return m_position; }
    const hkVector4f& getNormal() const { return m_separatingNormal; }
    hkReal getDistance() const { return m_separatingNormal(3); }

    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpShape;
struct hknpMaterial;
struct hknpMotionId
{
    operator int() const { return m_id; }
    int m_id;
};
struct hknpBodyId
{
    operator int() const { return m_id; }
    int m_id;
};
struct hknpMaterialId
{
    operator int() const { return m_id; }
    uint16_t m_id;
};

// Private stand-in from the recorded layout (size 0x38).
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
        ~ReadAccess() { m_check->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_check;
    };

    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };

    State m_state;
    uint8_t unknown004[4];
    uint8_t unknown008[0x28];
    hkBool m_enabled;
    uint8_t unknown031[7];
};

// Private stand-in from the recorded layout (size 0x90).
struct hknpBody
{
    enum Flags { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4, IS_ACTIVE = 8 };

    hkTransformf m_transform;
    int m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint8_t unknown050[0x10];
    uint32_t m_id;
    uint32_t m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    uint32_t m_broadPhaseId;
    hknpMaterialId m_materialId;
    uint8_t unknown072[0x1e];
};

// Private stand-in: only the size (0x80) and getPointVelocity are needed here.
class hknpMotion
{
public:
    void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const;

    uint8_t unknown000[0x80];
};

// Private stand-in from the recorded layout (size 0x50); only m_surfaceVelocity is read here.
class hknpSurfaceVelocity;
struct hknpMaterial
{
    uint8_t unknown000[0x30];
    hknpSurfaceVelocity* m_surfaceVelocity;
    uint8_t unknown038[0x18];
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/FreeListArray/hkFreeListArray.h
struct hknpMaterialEntries
{
    const hknpMaterial& operator[](int index) const { return m_elements[index]; }

    hkArray<hknpMaterial, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

// Private stand-in from the recorded layout (entries at 0x28).
class hknpMaterialLibrary
{
public:
    uint8_t unknown000[0x28];
    hknpMaterialEntries m_entries;
};

// Private stand-in: calcSurfaceVelocity sits in slot 4 (byte offset 0x20) of the recorded
// vtable; the slots before it are named by their byte offsets.
class hknpSurfaceVelocity
{
public:
    virtual ~hknpSurfaceVelocity();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void calcSurfaceVelocity(const hkVector4f& point, const hkVector4f& normal, const hkTransformf& transform, hkVector4f* linearVelocity, hkVector4f* angularVelocity) const = 0;
};

// Private stand-in from the recorded member offsets; total size not proven.
class hknpWorld
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_bodies[bodyId];
    }
    const hknpMotion& getMotionUnchecked(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_motions[motionId];
    }
    hknpMaterialLibrary* getMaterialLibraryUnchecked() const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    uint8_t unknown000[0x20];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown030[0xb0];
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    uint8_t unknown0f0[0x4d8];
    hknpMaterialLibrary* m_materialLibrary;
    uint8_t unknown5d0[0xc0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (member layout)
// Private stand-in for the listener member type, which this function does not touch.
struct hknpCharacterRigidBodyListener;
struct hknpCharacterSurfaceInfo
{
    enum SupportedState { };

    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, unsigned char> m_supportedState;
    uint8_t unknown002[2];
    float m_surfaceDistanceExcess;
    uint8_t unknown008[8];
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    struct ContactPointInfo
    {
        enum ContactType { };

        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        uint32_t m_characterShapeKey;
        uint32_t m_otherBodyShapeKey;
        hkEnum<ContactType, unsigned char> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
        uint8_t unknown032[0xe];
    };

protected:
    void getGround(const hkArray<int, hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground, const hkArray<ContactPointInfo, hkContainerHeapAllocator>& manifold) const;   // src: PC_PDB_2019 0x141a728c0

private:
    hknpBodyId m_bodyId;
    uint8_t unknown014[4];
    const hknpShape* m_shape;
    hknpWorld* m_world;
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
    hkVector4f m_up;
    float m_maxSlopeCosine;
    float m_maxSpeedForSimplexSolver;
    float m_supportDistance;
    float m_hardSupportDistance;
    hkVector4f m_acceleration;
    float m_maxForce;
    uint8_t unknown064[4];
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

void hknpCharacterRigidBody::getGround(const hkArray<int, hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground, const hkArray<ContactPointInfo, hkContainerHeapAllocator>& manifold) const
{
    HK_TIMER_BEGIN("getGround", HK_NULL);

    ground.m_surfaceVelocity.setZero();
    ground.m_surfaceNormal.setZero();
    ground.m_surfaceDistanceExcess = 0.0f;
    ground.m_isSurfaceDynamic = false;

    const int numContactIndices = contactIndices.getSize();
    for (int i = 0; i < numContactIndices; ++i)
    {
        const ContactPointInfo& contactPointInfo = manifold[contactIndices[i]];

        ground.m_surfaceNormal.add(contactPointInfo.m_contactPoint.getNormal());
        ground.m_surfaceDistanceExcess += contactPointInfo.m_contactPoint.getDistance();

        const hknpBody& otherBody = m_world->getBodyUnchecked(contactPointInfo.m_otherBodyId);
        if ((otherBody.m_flags & hknpBody::IS_STATIC) == 0)
        {
            const hknpMotion& otherMotion = m_world->getMotionUnchecked(otherBody.m_motionId);

            hkVector4f pointVelocity;
            otherMotion.getPointVelocity(contactPointInfo.m_contactPoint.getPosition(), pointVelocity);

            ground.m_surfaceVelocity.addMul(hkSimdFloat32::fromFloat(contactPointInfo.m_stickyFactor), pointVelocity);

            if ((otherBody.m_flags & hknpBody::IS_KEYFRAMED) == 0)
            {
                ground.m_isSurfaceDynamic = true;
            }
        }

        const hknpMaterialLibrary* materialLibrary = m_world->getMaterialLibraryUnchecked();
        const hknpMaterial& material = materialLibrary->m_entries[otherBody.m_materialId];
        if (material.m_surfaceVelocity)
        {
            hkVector4f surfLinVel = hkVector4f::getZero();
            hkVector4f surfAngVel = hkVector4f::getZero();
            material.m_surfaceVelocity->calcSurfaceVelocity(contactPointInfo.m_contactPoint.getPosition(), contactPointInfo.m_contactPoint.getNormal(), otherBody.m_transform, &surfLinVel, &surfAngVel);

            ground.m_surfaceVelocity.addMul(hkSimdFloat32::fromFloat(contactPointInfo.m_stickyFactor), surfLinVel);
        }
    }

    ground.m_surfaceNormal.normalize3();

    hkSimdFloat32 portion;
    portion.setFromInt32(numContactIndices);
    portion.setReciprocal(portion);

    ground.m_surfaceVelocity.mul(portion);
    ground.m_surfaceDistanceExcess *= portion.getReal();

    if (ground.m_isSurfaceDynamic)
    {
        ground.m_surfaceDistanceExcess = 0.01f;
    }
    else
    {
        ground.m_surfaceDistanceExcess -= m_hardSupportDistance;
    }

    HK_TIMER_END();
}
}   // namespace f4m_141a728c0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
