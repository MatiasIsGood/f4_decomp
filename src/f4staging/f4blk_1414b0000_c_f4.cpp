// src/f4staging/f4blk_1414b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414bc970
namespace f4m_1414bc970 {
struct hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

struct hkSimdFloat32 {
    __m128 m_real;
};

struct hkReferencedObject {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void deleteThis() = 0;

    union RefCount {
        struct {
            unsigned int m_referenceCount : 16;
            unsigned int m_memSizeAndFlags : 16;
        };
        long m_atomic;
    };
    mutable RefCount m_ref;

    __forceinline void addReference() const {
        if (m_ref.m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_ref.m_atomic;
                long diff = (oldVal + 1) ^ oldVal;
                newVal = (diff & 0xffff) ^ oldVal;
            } while (_InterlockedCompareExchange(&m_ref.m_atomic, newVal, oldVal) != oldVal);
        }
    }

    __forceinline void removeReference() const {
        if (m_ref.m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_ref.m_atomic;
                long diff = (oldVal - 1) ^ oldVal;
                newVal = (diff & 0xffff) ^ oldVal;
            } while (_InterlockedCompareExchange(&m_ref.m_atomic, newVal, oldVal) != oldVal);
            if ((unsigned short)newVal == 0) {
                const_cast<hkReferencedObject*>(this)->deleteThis();
            }
        }
    }
};

template <typename T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline void operator=(const hkRefPtr<T>& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
    __forceinline void operator=(T* e) {
        if (e) {
            e->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadLock {
    hknpThreadSafetyCheck* m_check;
    __forceinline hknpReadLock(const hknpThreadSafetyCheck& c) : m_check(const_cast<hknpThreadSafetyCheck*>(&c)) {
        m_check->acquireReadAccess();
    }
    __forceinline ~hknpReadLock() {
        m_check->releaseReadAccess();
    }
};

struct hknpMaterialLibrary : public hkReferencedObject {};
struct hknpMotionPropertiesLibrary : public hkReferencedObject {};
struct hknpBodyQualityLibrary : public hkReferencedObject {};
struct hknpCollisionFilter : public hkReferencedObject {};
struct hknpBroadPhaseConfig : public hkReferencedObject {};

struct hknpSimulationContext {
    unsigned char m_fields[0x5e8];
    hknpCollisionFilter* m_collisionFilter;
};

struct hknpSolverInfo {
    unsigned char m_fields[0x94];
    unsigned int m_solverIterations;
};

struct __declspec(align(16)) hknpWorldCinfo {
    int m_bodyBufferCapacity;
    unsigned int m_r0[3];
    int m_motionBufferCapacity;
    unsigned int m_r1[3];
    int m_constraintBufferCapacity;
    unsigned int m_r2[3];
    void* m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_bodyQualityLibrary;
    unsigned char m_simulationType;
    unsigned char m_r3[15];
    hkVector4f m_gravity;
    unsigned char m_enableDeactivation;
    unsigned char m_enableWelding;
    unsigned char m_enableContactCaching;
    unsigned char m_r4[13];
    hkVector4f m_broadPhaseAabbMin;
    hkVector4f m_broadPhaseAabbMax;
    unsigned char m_r5[8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    float m_collisionTolerance;
    unsigned int m_r6[2];
    int m_solverTau;
    float m_solverDamp;
    int m_solverMicrosteps;
    int m_solverIterations;
    int m_maxApproachVelocity;
    unsigned int m_r7;
    unsigned char m_enableSolverDynamicScheduling;
    unsigned char m_r8[3];
    int m_unitScale;
};

class hknpWorld {
public:
    unsigned char m_f0[0x2c];
    int m_bodyCapacityAndFlags;
    unsigned char m_f1[0xbc];
    int m_motionCapacityAndFlags;
    unsigned char m_f2[0x40];
    int m_constraintCapacity;
    unsigned char m_f3[0x1c];
    hknpSimulationContext* m_simContext;
    void* m_persistentStreamAllocator;
    unsigned char m_f4[0x60];
    hkVector4f m_broadPhaseAabbMin;
    hkVector4f m_broadPhaseAabbMax;
    hkSimdFloat32 m_collisionTolerance;
    unsigned char m_f5[0x18];
    unsigned char m_enableDeactivation;
    unsigned char m_f6[0x127];
    int m_solverTau;
    unsigned char m_f7[0xc];
    hkSimdFloat32 m_solverDamp;
    unsigned char m_f8[0x94];
    int m_solverMicrosteps;
    unsigned int m_f9;
    int m_solverIterations;
    unsigned int m_f10[2];
    int m_maxApproachVelocity;
    unsigned char m_f11[0x9c];
    unsigned char m_enableSolverDynamicScheduling;
    unsigned char m_f12[7];
    hknpSolverInfo* m_solverInfo;
    unsigned char m_f13[0x108];
    hkVector4f m_gravity;
    unsigned char m_f14[8];
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_bodyQualityLibrary;
    unsigned char m_f15[0x58];
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    hkRefPtr<hknpBroadPhaseConfig> m_defaultBroadPhaseConfig;
    unsigned char m_f16[0x40];
    unsigned char m_simulationType;
    unsigned char m_enableWelding;
    unsigned char m_enableContactCaching;
    unsigned char m_f17[5];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void getCinfo(hknpWorldCinfo& cinfo) const;
};

// src: PC_PDB_2019 0x1414bc970
void hknpWorld::getCinfo(hknpWorldCinfo& cinfo) const {
    hknpReadLock lock(m_threadSafetyCheck);
    cinfo.m_bodyBufferCapacity = m_bodyCapacityAndFlags & 0x3fffffff;
    cinfo.m_motionBufferCapacity = m_motionCapacityAndFlags & 0x3fffffff;
    cinfo.m_constraintBufferCapacity = m_constraintCapacity;
    cinfo.m_persistentStreamAllocator = m_persistentStreamAllocator;
    cinfo.m_materialLibrary = m_materialLibrary;
    cinfo.m_motionPropertiesLibrary = m_motionPropertiesLibrary;
    cinfo.m_bodyQualityLibrary = m_bodyQualityLibrary;
    cinfo.m_enableWelding = m_enableWelding;
    cinfo.m_simulationType = m_simulationType;
    cinfo.m_broadPhaseAabbMin = m_broadPhaseAabbMin;
    cinfo.m_broadPhaseAabbMax = m_broadPhaseAabbMax;
    cinfo.m_collisionFilter = m_simContext->m_collisionFilter;
    cinfo.m_collisionTolerance = _mm_cvtss_f32(m_collisionTolerance.m_real);
    cinfo.m_enableDeactivation = m_enableDeactivation;
    cinfo.m_unitScale = m_solverInfo->m_solverIterations;
    cinfo.m_enableSolverDynamicScheduling = m_enableSolverDynamicScheduling;
    cinfo.m_gravity = m_gravity;
    cinfo.m_solverTau = m_solverTau;
    cinfo.m_solverDamp = _mm_cvtss_f32(m_solverDamp.m_real);
    cinfo.m_maxApproachVelocity = m_maxApproachVelocity;
    cinfo.m_solverMicrosteps = m_solverMicrosteps;
    cinfo.m_solverIterations = m_solverIterations;
    if (m_broadPhaseConfig.m_pntr == m_defaultBroadPhaseConfig.m_pntr) {
        cinfo.m_broadPhaseConfig = 0;
    } else {
        cinfo.m_broadPhaseConfig = m_broadPhaseConfig;
    }
    cinfo.m_enableContactCaching = m_enableContactCaching;

}
}   // namespace f4m_1414bc970

// @f4 0x1414bcd90
namespace f4m_1414bcd90 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream__m_instance: the thread-local monitor stream slot

// src: Havok 2014.1.0 SDK, hkMonitorStream.h / hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    __forceinline hkBool memoryAvailable()
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end.val());
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: PDB 1.10.155 (class, the write and release access calls; the size, 0x38)
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_unknown000[0x38];
};

class hknpWriteAccessGuard
{
public:
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }

    hknpThreadSafetyCheck& m_check;
};

// src: Havok 2014.1.0 SDK, hkTask.h
class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

// src: Havok 2014.1.0 SDK, hkTaskGraph.h (the task array and its entry; the dependency array is a gap named by its offset)
struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    unsigned char m_unknown010[0x10];
};

struct hknpStepInput;
class hknpSolverData;
class hknpWorld;

// src: PDB 1.10.155 (class, the base and the world and solver data pointers; the size, 0x20)
class hknpPostCollideTask : public hkTask
{
public:
    const hknpWorld* m_world;
    hknpSolverData* m_solverData;
};

// src: PDB 1.10.155 (class, the task graph pointer; the rest is a gap named by its offset; the size, 0x2fb0)
class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;
};

// src: PDB 1.10.155 (class, the simulation context pointer; the rest is a gap named by its offset; the size, 0x160)
class hknpSolverData
{
public:
    unsigned char m_unknown000[0x150];
    hknpSimulationContext* m_simulationContext;
};

// src: PDB 1.10.155 (class, the destructor and collide slots; the size, 0x8)
class hknpSimulation
{
public:
    virtual ~hknpSimulation();
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut) = 0;
};

// src: PDB 1.10.155 (class, the stage enumeration, the simulation, the post-collide task, the stage, the simulation context and the thread safety check; the size, 0x6d0; untouched ranges are gaps named by their offset)
class hknpWorld
{
public:
    enum SimulationStage
    {
        SIMULATION_DONE = 1,
        SIMULATION_PRE_COLLIDE = 2,
        SIMULATION_COLLIDE = 4,
        SIMULATION_POST_COLLIDE = 8,
        SIMULATION_PRE_SOLVE = 0x10,
        SIMULATION_SOLVE = 0x20,
        SIMULATION_POST_SOLVE = 0x40
    };

    void generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut);

    unsigned char m_unknown000[0x168];
    hknpSimulation* m_simulation;
    unsigned char m_unknown170[0x4f0];
    hknpPostCollideTask* m_postCollideTask;
    unsigned char m_unknown668[8];
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    unsigned char m_unknown674[4];
    hknpSimulationContext* m_simulationContext;
    unsigned char m_unknown680[0x10];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (class, the base and the pre-collide member)
class hknpWorldEx : public hknpWorld
{
public:
    void preCollide(const hknpStepInput& stepInput);
};

// src: PC_PDB_2019 0x1414bcd90
void hknpWorld::generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut)
{
    hknpWriteAccessGuard access(m_threadSafetyCheck);

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 544 B without
    monitorStream->timerCommand("TtCollide");

    switch (m_simulationStage)
    {
    case SIMULATION_DONE:
        static_cast<hknpWorldEx*>(this)->preCollide(stepInput);
        m_simulationStage = SIMULATION_COLLIDE;
    case SIMULATION_COLLIDE:
        {
            hknpSolverData* solverData;
            m_simulationContext->m_taskGraph = taskGraph;
            m_simulation->collide(*m_simulationContext, solverData);
            if (taskGraph->m_tasks.getSize() != 0)
                break;
            solverData->m_simulationContext = m_simulationContext;
            m_postCollideTask->m_world = this;
            m_postCollideTask->m_solverData = solverData;
            hknpPostCollideTask* taskObject = m_postCollideTask;   // Q14: the post-collide task pointer, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 535 B without
            hkTaskGraph::TaskInfo& entry = taskGraph->m_tasks.expandOne();
            entry.m_task = taskObject;
            entry.m_multiplicity = 1;
            m_simulationStage = SIMULATION_POST_COLLIDE;
        }
        break;
    case SIMULATION_POST_COLLIDE:
        solverDataOut = m_postCollideTask->m_solverData;
        break;
    }

    monitorStream->timerCommand("EtCollide");
}
}   // namespace f4m_1414bcd90
