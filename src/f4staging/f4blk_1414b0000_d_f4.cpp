// src/f4staging/f4blk_1414b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414bd2b0
namespace f4m_1414bd2b0 {
// src: PC_PDB_2019 0x1414bd2b0

extern unsigned long DAT_145b02f18;   // hkMonitorStream__m_instance: the thread-local monitor stream slot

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
// src: Havok 2014.1.0 SDK, hkMonitorStream.h / hkMonitorStream.inl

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

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    ~hkTaskGraph();

    const hkArray<TaskInfo, hkContainerHeapAllocator>& getTasks() const
    {
        return m_tasks;
    }

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};
// src: Havok 2014.1.0 SDK, hkTaskGraph.h / hkTask.h

struct hkTaskGraph::TaskIdDiscriminant
{
};

class hkTaskScheduler
{
public:
    enum ExecutionPolicy
    {
        EXECUTION_POLICY_DEFAULT,
        EXECUTION_POLICY_BREADTH_FIRST,
        EXECUTION_POLICY_DEPTH_FIRST
    };
};

class hkTaskQueue
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<unsigned char, 255, GraphIdDiscriminant> GraphId;

    enum WaitingMode
    {
        WAIT_UNTIL_ALL_TASKS_FINISHED,
        WAIT_UNTIL_NO_TASKS_REMAIN,
        WAIT_UNTIL_QUEUE_CLOSED,
        DONT_WAIT
    };

    GraphId addGraph(const hkTaskGraph* taskGraph, unsigned char leastNumTasksToRunOnMainThread, hkTaskScheduler::ExecutionPolicy executionPolicy);
    void processGraph(GraphId graphId, WaitingMode waitingMode);
    void removeGraph(GraphId graphId);
};

struct hkTaskQueue::GraphIdDiscriminant
{
};

struct hknpStepInput;
class hknpSolverData;

class hknpWorld
{
public:
    void stepCollide(const hknpStepInput& stepInput, hkTaskQueue* taskQueue, hknpSolverData*& solverDataOut);
    void generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut);

    unsigned char m_unknown000[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::stepCollide(const hknpStepInput& stepInput, hkTaskQueue* taskQueue, hknpSolverData*& solverDataOut)
{
    hknpWriteAccessGuard access(m_threadSafetyCheck);

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 571 B with it (exact), 684 B without
    monitorStream->timerCommand("TtPhysics");

    solverDataOut = 0;

    for (;;)
    {
        hkTaskGraph taskGraph;
        generateCollideTasks(stepInput, &taskGraph, solverDataOut);

        if (taskGraph.getTasks().getSize() == 0)
        {
            break;
        }

        if (taskGraph.getTasks().getSize() == 1 && taskGraph.getTasks()[0].m_multiplicity == 1)
        {
            const hkTaskGraph::TaskInfo& task = taskGraph.getTasks()[0];   // Q14: the single task entry, kept for the bytes (the PDB lists no such local); 571 B with it, 575 B without
            monitorStream->timerCommand("TtCollide");
            task.m_task->process();
            monitorStream->timerCommand("Et");
        }
        else
        {
            hkTaskQueue::GraphId graphId = taskQueue->addGraph(&taskGraph, 0, hkTaskScheduler::EXECUTION_POLICY_DEFAULT);
            monitorStream->timerCommand("TtCollide");
            taskQueue->processGraph(graphId, hkTaskQueue::WAIT_UNTIL_ALL_TASKS_FINISHED);
            monitorStream->timerCommand("Et");
            taskQueue->removeGraph(graphId);
        }
    }

    monitorStream->timerCommand("EtPhysics");
}
}   // namespace f4m_1414bd2b0

// @f4 0x1414bd500
namespace f4m_1414bd500 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned __int64 __rdtsc(void);

extern unsigned long DAT_145b02f18;

class hkTaskQueue;
class hknpSolverData;
class hknpWorld;
struct hknpThreadSafetyCheck {
    char m_pad[8];
};

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned m_time0;
    };
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    void timer(const char* name)
    {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hkTask {
    virtual ~hkTask();
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void process();
};

struct hkTaskGraphNode {
    hkTask* m_task;
    int m_numDependencies;
};

struct hkTaskGraph {
    hkTaskGraph()
        : m_nodes(0), m_numNodes(0), m_nodesCapacityAndFlags(0x80000000), m_deps(0), m_numDeps(0), m_depsCapacityAndFlags(0x80000000)
    {
    }
    ~hkTaskGraph();
    hkTaskGraphNode* m_nodes;
    int m_numNodes;
    int m_nodesCapacityAndFlags;
    void* m_deps;
    int m_numDeps;
    int m_depsCapacityAndFlags;
};

struct hkTaskGraphId {
    unsigned char m_value;
};

extern void FUN_1414b2700(hknpThreadSafetyCheck* self);
extern void FUN_1414bcfc0(hknpWorld* self, hknpSolverData*& solverData, hkTaskGraph* taskGraph);
extern void FUN_141761f40(hkTaskQueue* self, hkTaskGraphId* result, const hkTaskGraph* taskGraph, unsigned char priority, int executionPolicy);
extern void FUN_141762200(hkTaskQueue* self, hkTaskGraphId graphId, int waitingMode);
extern void FUN_1417620e0(hkTaskQueue* self, hkTaskGraphId graphId);
extern void FUN_1414b28c0(hknpThreadSafetyCheck* self);

struct hknpWriteGuard {
    hknpWriteGuard(hknpThreadSafetyCheck* c) : m_check(c) { FUN_1414b2700(c); }
    ~hknpWriteGuard() { FUN_1414b28c0(m_check); }
    hknpThreadSafetyCheck* m_check;
};

class hknpWorld {
public:
    void stepSolve(hknpSolverData*& solverData, hkTaskQueue* taskQueue);
    char m_pad[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414bd500
void hknpWorld::stepSolve(hknpSolverData*& solverData, hkTaskQueue* taskQueue)
{
    hknpWriteGuard guard(&m_threadSafetyCheck);
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    stream.timer("TtPhysics");

    for (;;) {
        hkTaskGraph taskGraph;
        FUN_1414bcfc0(this, solverData, &taskGraph);
        if (taskGraph.m_numNodes == 0)
            break;
        int numNodes = taskGraph.m_numNodes;
        if (numNodes == 1 && taskGraph.m_nodes->m_numDependencies == numNodes) {
            hkTaskGraphNode* node = taskGraph.m_nodes;
            stream.timer("TtSolve");
            node->m_task->process();
            stream.timer("Et");
        } else {
            hkTaskGraphId graphId;
            FUN_141761f40(taskQueue, &graphId, &taskGraph, 0, 0);
            stream.timer("TtSolve");
            FUN_141762200(taskQueue, graphId, 0);
            stream.timer("Et");
            FUN_1417620e0(taskQueue, graphId);
        }
    }
    stream.timer("EtPhysics");
}
}   // namespace f4m_1414bd500

// @f4 0x1414bd740
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414bd740 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1414bd740 (symbol map: hknpWorld::reserveBodyId(), hknpThreadSafetyCheck::acquire/release
//      Read/WriteAccess, hknpBodyManager::freeDestroyedBodyIds and allocateBody, hkSignal2<hknpWorld*,
//      hknpBodyManager*>::fire for the world's body-buffer-full signal)

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId : public hknpBodyIdBase
{
    hknpBodyId() {}
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unk00[0x10];
};

class hknpBodyManager
{
public:
    int freeDestroyedBodyIds();
    hknpBodyId allocateBody();

    uint8_t unk00[0x24];
    hknpBodyId m_firstFreeBodyId;   // 24
};

// Holds read access to a world for its lifetime.
class hknpReadAccess1414bd740
{
public:
    hknpReadAccess1414bd740(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccess1414bd740() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// Holds write access to a world for its lifetime.
class hknpWriteAccess1414bd740
{
public:
    hknpWriteAccess1414bd740(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccess1414bd740() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

template <typename P0, typename P1>
class hkSignal2
{
public:
    void fire(P0 p0, P1 p1);

    void* m_slots;
};

class hknpWorld
{
public:
    hknpBodyId reserveBodyId();

    const hknpBodyManager* getBodyManager() const
    {
        hknpReadAccess1414bd740 access(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return &m_bodyManager;
    }

    uint8_t unk000[0x10];
    hknpBodyManager m_bodyManager;                                  // 10
    uint8_t unk038[0x4c0 - 0x38];
    hkSignal2<hknpWorld*, hknpBodyManager*> m_bodyBufferFullSignal; // 4c0
    uint8_t unk4c8[0x690 - 0x4c8];
    hknpThreadSafetyCheck m_threadSafetyCheck;                      // 690
};

hknpBodyId hknpWorld::reserveBodyId()
{
    hknpWriteAccess1414bd740 access(m_threadSafetyCheck);

    if (!getBodyManager()->m_firstFreeBodyId.isValid()) {
        // No free body left: free the destroyed ones, and tell the listeners when that did not help
        if (m_bodyManager.freeDestroyedBodyIds() == 0) {
            m_bodyBufferFullSignal.fire(this, &m_bodyManager);
            m_bodyManager.freeDestroyedBodyIds();
        }
    }

    return m_bodyManager.allocateBody();
}
}   // namespace f4m_1414bd740
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414bd9d0
namespace f4m_1414bd9d0 {
struct hknpBodyIdBaseDiscriminant;
// src: PDB 1.10.155 (base class, the default constructor)
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

struct hknpMotionIdBaseDiscriminant;
// src: PDB 1.10.155 (base class, the default constructor)
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
};

class hknpShapeSignals;
// src: PDB 1.10.155 (base class, the virtual slots in slot order up to the mutation-signal getter)
class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape() {}
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals() const;
};

// src: PDB 1.10.155 (base class)
struct hknpCollisionFlags : hkFlags<void, int>
{
};

// src: PDB 1.10.155 (the size, 0x90; the static-motion sync)
class hknpBody
{
public:
    enum SpuFlagsEnum { SPU_FLAG_0 = 0 };
    unsigned char unk_0000_0090[0x90];

    void syncStaticMotionToBodyTransform();
};

// src: PDB 1.10.155 (members at their offsets; the size, 0x60)
struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    unsigned short m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
    unsigned char unk_0051_0058[7];
    void* m_localFrame;
};

// src: PDB 1.10.155 (acquire and release of the read and write access; the size, 0x38)
class hknpThreadSafetyCheck
{
    unsigned int m_state;
    unsigned char unk_0004_0008[4];
    unsigned char unk_0008_0030[0x28];
    hkBool m_enabled;
    unsigned char unk_0031_0038[7];
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int ACCESS>
    struct Accessor;
};

// src: PDB 1.10.155 (the scoped accessor, access one is the write access, and its reference member)
template <>
struct hknpThreadSafetyCheck::Accessor<1>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
    ~Accessor() { m_owner.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_owner;
};

// src: PDB 1.10.155 (the scoped accessor, access zero is the read access, and its reference member)
template <>
struct hknpThreadSafetyCheck::Accessor<0>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_owner;
};

class hknpWorld;
class hknpMotionManager;
// src: PDB 1.10.155 (members m_world, m_motionManager, m_bodies and m_firstFreeBodyId and the methods used; the size, 0xc8)
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    unsigned char unk_0021_0024[3];
    hknpBodyId m_firstFreeBodyId;
    unsigned char unk_0028_00c8[0xa0];

    int freeDestroyedBodyIds();
    hknpBodyId allocateBody();
    void initializeStaticBody(hknpBody* __restrict body, hknpBodyId bodyId, const hknpBodyCinfo& cInfo);
    void initializeDynamicBody(hknpBody* __restrict body, hknpBodyId bodyId, const hknpBodyCinfo& cInfo);
};

// src: PDB 1.10.155 (registerBodyWithMutableShape; the size, 0x28)
class hknpShapeManager
{
    unsigned char unk_0000_0028[0x28];
public:
    void registerBodyWithMutableShape(hknpBody& body);
};

// src: Havok 2014.1.0 SDK, hkPtrAndInt.h / hkPtrAndInt.inl, hkSignalSlots.h / hkSignalSlots.hxx
template <class PTYPE>
class hkPtrAndInt
{
    unsigned __int64 m_ptrAndInt;
public:
    PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~unsigned __int64(0x3)); }
    unsigned int getInt() const { return (unsigned int)m_ptrAndInt & 0x3u; }
    void setPtr(PTYPE* p) { m_ptrAndInt = reinterpret_cast<unsigned __int64>(p) | getInt(); }
    void setInt(unsigned int p) { m_ptrAndInt = reinterpret_cast<unsigned __int64>(getPtr()) | p; }
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the slot base: its next link and its subscription test)
struct hkSlot
{
    virtual ~hkSlot() {}
    virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;
    hkBool32 hasNoSubscription() const { return (hkBool32)m_next.getInt(); }
    hkSlot* getNext() const { return m_next.getPtr(); }

    mutable hkPtrAndInt<hkSlot> m_next;
    void* m_object;
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the signal base: its slot list)
struct hkSignal
{
    hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable hkPtrAndInt<hkSlot> m_slots;
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the two-argument signal and its slot)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual void call(P0 p0, P1 p1) = 0;
    };
    void fire(P0 p0, P1 p1);
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the three-argument signal, its slot and the firing walk)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };
    void fire(P0 p0, P1 p1, P2 p2);

    __forceinline void _fire(P0 p0, P1 p1, P2 p2)
    {
        m_slots.setInt(1);

        hkPtrAndInt<hkSlot>* pPrevLink = &m_slots;
        for (hkSlot* pSlot = getSlots(); pSlot;)
        {
            hkSlot* pNextSlot = pSlot->getNext();
            if (pSlot->hasNoSubscription())
            {
                delete pSlot;
                pPrevLink->setPtr(pNextSlot);
            }
            else
            {
                ((Slot*)pSlot)->call(p0, p1, p2);

                if (pSlot->hasNoSubscription())
                {
                    delete pSlot;
                    pPrevLink->setPtr(pNextSlot);
                }
                else
                {
                    pPrevLink = &pSlot->m_next;
                }
            }
            pSlot = pNextSlot;
        }

        m_slots.setInt(0);
    }
};

// src: PDB 1.10.155 (the buffer-full signal at 0x10 and the body-created signal at 0x20; the other signals stand as gaps)
struct hknpWorldSignals
{
    unsigned char unk_0000_0010[0x10];
    hkSignal2<hknpWorld*, hknpBodyManager*> m_bodyBufferFull;
    unsigned char unk_0018_0020[8];
    hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId> m_bodyCreated;
};

// src: PDB 1.10.155 (members at their offsets, createBody and the callees used; the size, 0x6d0)
class hknpWorld
{
    unsigned char unk_0000_0010[0x10];
public:
    enum AdditionMode
    {
        DO_NOT_ADD_BODY = 0,
        ADD_BODY_NOW = 1,
        ADD_BODY_IN_NEXT_STEP = 2
    };
    enum AdditionFlagsEnum
    {
        NO_FLAGS = 0,
        START_INACTIVE = 1
    };

    hknpBodyManager m_bodyManager;
    unsigned char unk_00d8_04b0[0x3d8];
    hknpWorldSignals m_signals;
    unsigned char unk_04d8_0610[0x138];
    hknpShapeManager m_shapeManager;
    unsigned char unk_0638_0690[0x58];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpBodyId createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags);
    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags);

protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* worldQbody);
};

// src: PC_PDB_2019 0x1414bd9d0
hknpBodyId hknpWorld::createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags)
{
    hknpThreadSafetyCheck::Accessor<1> writeAccess(m_threadSafetyCheck); // Q14: scoped write access, kept for the bytes (the PDB lists no such local); with it and the read-access guard below 495 B (exact), with both as direct calls 491 B (either alone as a direct call is identical)
    {
        hknpThreadSafetyCheck::Accessor<0> readAccess(m_threadSafetyCheck); // Q14: scoped read access, kept for the bytes (the PDB lists no such local); the pair measured on the write-access line: 495 B with both guards (exact), 491 B with both as direct calls
    }

    hknpBodyId bodyId;
    if (!bodyCinfo.m_reservedBodyId.isValid())
    {
        if (!m_bodyManager.m_firstFreeBodyId.isValid())
        {
            if (m_bodyManager.freeDestroyedBodyIds() == 0)
            {
                m_signals.m_bodyBufferFull.fire(this, &m_bodyManager);
                m_bodyManager.freeDestroyedBodyIds();
            }
        }
        hknpBodyId allocatedBodyId = m_bodyManager.allocateBody(); // Q14: the newly allocated body id, kept for the bytes (the PDB lists no such local); 495 B with it (exact), 511 B without
        bodyId = allocatedBodyId;
    }
    else
    {
        bodyId = bodyCinfo.m_reservedBodyId;
    }

    hknpBody* body = &m_bodyManager.m_bodies[(int)bodyId.valueUnchecked()];
    if (bodyCinfo.m_motionId.valueUnchecked() == 0)
    {
        m_bodyManager.initializeStaticBody(body, bodyId, bodyCinfo);
        body->syncStaticMotionToBodyTransform();
    }
    else
    {
        m_bodyManager.initializeDynamicBody(body, bodyId, bodyCinfo);
        addBodyToMotion(bodyId, bodyCinfo.m_motionId, &bodyCinfo.m_orientation);
    }

    m_signals.m_bodyCreated._fire(this, &bodyCinfo, bodyId);

    if (additionMode)
        addBodies(&bodyId, 1, additionMode, additionFlags);

    if (bodyCinfo.m_shape->getMutationSignals() && !bodyCinfo.m_flags.anyIsSet(0x80000))
        m_shapeManager.registerBodyWithMutableShape(*body);

    return bodyId;
}
}   // namespace f4m_1414bd9d0
