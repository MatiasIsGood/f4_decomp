// src/f4staging/f4blk_141a60000_c_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a6c890
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace f4m_141a6c890 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h, .inl (layout PC_PDB_2019 hkMonitorStream)
class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance();

    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime();
    };
};
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h getInstance
// @f4-second-body 0x1414d41e0
inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl setTime (x64)
// @f4-second-body 0x140254ad0
__forceinline void hkMonitorStream::TimerCommand::setTime()
{
    m_time0 = static_cast<hkUint32>(__rdtsc());
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl HK_TIMER_INTERN / HK_TIMER_BEGIN / HK_TIMER_END
#define HK_TIMER_INTERN(STREAM, NAME, COMMAND, OBJECT) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME, "T", OBJECT); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, "", "E", HK_NULL); }

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h:22-63 (CPU)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 hkSurfaceConstraintInfo
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

// src: PC_PDB_2019 hkSurfaceConstraintInteraction; Havok 2014.1.0 Common/Internal/SimplexSolver/hkSimplexSolver.h
struct hkSurfaceConstraintInteraction
{
    enum hkStatus
    {
        HK_STATUS_OK = 0,
        HK_STATUS_3D_FAILURE = 1,
        HK_STATUS_2D_FAILURE = 2
    };

    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    hkStatus m_status;
};

// src: PC_PDB_2019 hkSimplexSolverInput
struct hkSimplexSolverInput
{
    // src: Havok 2014.1.0 SDK Common/Internal/SimplexSolver/hkSimplexSolver.h
    inline hkSimplexSolverInput()
    {
        m_upVector.setConstant<HK_QUADREAL_0100>();
        m_maxSurfaceVelocity.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        m_position.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
    int m_numConstraints;
};

// src: PC_PDB_2019 hkSimplexSolverOutput
struct hkSimplexSolverOutput
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

extern "C"
{
    void hkSimplexSolverSolve(const hkSimplexSolverInput& input, hkSimplexSolverOutput& output);
}

// src: PC_PDB_2019 hknpCharacterSurfaceInfo
struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, hkUint8> m_supportedState;
    hkReal m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

class hknpAllHitsCollector;
class hknpCharacterProxyInternals;

// src: PC_PDB_2019 hknpCharacterProxy
class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct Contact
    {
        hkVector4f m_position, m_normal;
        hkReal m_distance, m_fraction;
        hknpBodyId m_bodyB;
        hkUint32 m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
        hkBool m_debugWasBodyBRemoved;
    };

    void refreshManifold(hknpAllHitsCollector& collector);
    void checkSupportWithCollector(const hkVector4f& direction, hknpCharacterSurfaceInfo& ground, hknpAllHitsCollector& startCollector);

protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);

public:
    hkArray<Contact> m_manifold;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_bodyId;
    hkUint32 m_collisionFilterInfo;
    class hknpWorld* m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity, m_lastDisplacement;
    hkReal m_dynamicFriction, m_staticFriction;
    hkVector4f m_up;
    hkReal m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
    int m_userPlanes;
    hkReal m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
    hkArray<class hknpCharacterProxyListener*> m_listeners;
    hkArray<hknpBodyId> m_overlappingTriggers;
    hkReal m_maxSlopeCosine, m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
    void validateManifold();
    void createConstraintsFromManifold(hkReal timeTravelled, hkArray<hkSurfaceConstraintInfo>& constraints) const;
    void fireConstraintsProcessed(const hkArray<Contact>& manifold, hkSimplexSolverInput& input) const;
};

static_assert(sizeof(hknpCharacterProxy) == 304, "proxy size");
static_assert(sizeof(hkSurfaceConstraintInfo) == 64 && sizeof(hkSurfaceConstraintInteraction) == 16, "solver elements");
static_assert(sizeof(hkSimplexSolverInput) == 96 && sizeof(hknpCharacterSurfaceInfo) == 48, "solver input");

// src: PC_PDB_2019 0x141a6c890
void hknpCharacterProxy::checkSupportWithCollector(const hkVector4f& direction, hknpCharacterSurfaceInfo& ground, hknpAllHitsCollector& startCollector)
{
    HK_TIMER_BEGIN("checkSupport", HK_NULL);

    if (m_refreshManifoldInCheckSupport)
    {
        refreshManifold(startCollector);
    }

    if (m_manifold.getSize() == 0)
    {
        ground.m_supportedState = hknpCharacterSurfaceInfo::UNSUPPORTED;
        HK_TIMER_END();
        return;
    }

    hknpCharacterProxyInternals* internals = getInternals(this);
    if (!m_refreshManifoldInCheckSupport)
    {
        internals->validateManifold();
    }

    hkLocalArray<hkSurfaceConstraintInfo> constraints(m_manifold.getSize() + m_userPlanes + 10);
    internals->createConstraintsFromManifold(0.0f, constraints);

    hkLocalArray<hkSurfaceConstraintInteraction> interactions(constraints.getSize() + m_userPlanes);
    hkLocalArray<hkVector4f> storedVelocities(constraints.getSize() + m_userPlanes);

    hkSimplexSolverInput input;
    hkSimplexSolverOutput output;
    {
        input.m_position.setZero();
        input.m_constraints = constraints.begin();
        input.m_numConstraints = constraints.getSize();
        input.m_velocity = direction;
        input.m_deltaTime = 1.0f / 60.0f;
        input.m_minDeltaTime = 1.0f / 60.0f;
        input.m_upVector = m_up;
        input.m_maxSurfaceVelocity.setAll(m_maxCharacterSpeedForSolver);

        internals->fireConstraintsProcessed(m_manifold, input);

        storedVelocities.setSize(input.m_numConstraints);
        interactions.setSize(input.m_numConstraints);
        constraints.setSize(input.m_numConstraints);

        for (int i = 0; i < input.m_numConstraints; ++i)
        {
            storedVelocities[i] = constraints[i].m_velocity;
            constraints[i].m_velocity.setZero();
        }

        output.m_planeInteractions = interactions.begin();
        hkSimplexSolverSolve(input, output);
    }

    ground.m_surfaceVelocity.setZero();
    ground.m_surfaceNormal.setZero();
    ground.m_surfaceDistanceExcess = 0.0f;
    const hkSimdReal eps = hkSimdReal::fromFloat(0.001f);
    const hkVector4f dir = direction;

    if (output.m_velocity.allEqual<3>(dir, eps))
    {
        ground.m_supportedState = hknpCharacterSurfaceInfo::UNSUPPORTED;
        HK_TIMER_END();
        return;
    }

    if (output.m_velocity.lengthSquared<3>() < eps)
    {
        ground.m_supportedState = hknpCharacterSurfaceInfo::SUPPORTED;
    }
    else
    {
        output.m_velocity.normalize<3>();
        // src: Havok 2014.1.0 Common/Base/Math/Vector/Sse/hkSseVector4.inl hkVector4f::dot<3> (SSE body), dir.dot<3>(output.m_velocity)
        const hkQuadFloat32 x2 = _mm_mul_ps(dir.m_quad, output.m_velocity.m_quad);
        const hkQuadFloat32 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0));
        const hkQuadFloat32 z = _mm_shuffle_ps(x2, x2, 0xaa);
        const hkQuadFloat32 result = _mm_add_ps(z, xySum);
        const hkReal angleSin = hkSimdFloat32::convert(result).getReal();
        const hkReal cosSqr = 1.0f - angleSin * angleSin;
        if (cosSqr < m_maxSlopeCosine * m_maxSlopeCosine)
        {
            ground.m_supportedState = hknpCharacterSurfaceInfo::SLIDING;
        }
        else
        {
            ground.m_supportedState = hknpCharacterSurfaceInfo::SUPPORTED;
        }
    }

    int numTouching = 0;
    for (int i = 0; i < input.m_numConstraints; i++)
    {
        if (interactions[i].m_touched && direction.dot<3>(constraints[i].m_plane).getReal() < -0.08f)
        {
            ground.m_surfaceNormal.add(constraints[i].m_plane);
            ground.m_surfaceVelocity.add(storedVelocities[i]);
            numTouching++;
        }
    }

    if (numTouching > 0)
    {
        ground.m_surfaceNormal.normalize<3>();
        ground.m_surfaceVelocity.mul(hkSimdReal::fromFloat(1.0f / numTouching));
    }
    else
    {
        ground.m_supportedState = hknpCharacterSurfaceInfo::UNSUPPORTED;
    }

    HK_TIMER_END();
}
}   // namespace f4m_141a6c890
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")
