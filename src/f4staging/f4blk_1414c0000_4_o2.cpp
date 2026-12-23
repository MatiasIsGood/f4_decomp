// src/f4staging/f4blk_1414c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1414c41f0
namespace f4m_1414c41f0 {
struct hknpIslandIdDiscriminant;
typedef hkHandle<hkUint16, 0xFFFF, hknpIslandIdDiscriminant> hknpIslandId;

struct hknpBodyId
{
    hkInt32 m_serialAndIndex;
};

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
};

struct hknpActivationMode
{
    enum Enum
    {
        ACTIVATE_IF_NECESSARY = 0,
        FORCE_ACTIVATE = 1
    };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    hkUint8 pad0[0x40];
    hkFlags<int, hkUint32> m_flags;
    hkUint8 pad44[0x28];
    hkUint32 m_motionId;
    hkUint8 pad70[8];
    hknpIslandId m_islandId;
    hkUint8 pad7a[0x16];
};

struct hknpIsland
{
    hkUint8 pad0[0x52];
    hknpIslandId m_next;
    hknpIslandId m_root;
    hkUint8 pad56[3];
    bool m_isQueued;
};

class hknpDeactivationManager
{
public:
    void connectDeactivatedIslands(hknpIslandId a, hknpIslandId b);

    hkUint8 pad0[0x18];
    hkArray<hknpIsland*> m_islands;
    hkUint8 pad28[0x30];
    hkArray<hknpIslandId> m_islandsToActivate;

    __forceinline void requestIslandActivation(hknpIslandId id)
    {
        hknpIslandId cur = m_islands[id.valueUnchecked()]->m_root;
        do
        {
            hknpIsland* isl = m_islands[cur.valueUnchecked()];
            if (!isl->m_isQueued)
            {
                isl->m_isQueued = true;
                m_islandsToActivate.pushBack(cur);
            }
            cur = isl->m_next;
        }
        while (cur != hknpIslandId::invalid());
    }
};

class hknpWorld
{
public:
    hkUint8 pad0[0x20];
    hknpBody* m_bodies;
    hkUint8 pad28[0x470];
    hkUint8 m_enableDeactivation;
    hkUint8 pad499[7];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 pad4a8[0x1e8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[id.m_serialAndIndex];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    // src: PC_PDB_2019 0x1414c41f0
    void handleConstraintActivationMode(hknpConstraint* constraint, hknpActivationMode::Enum activationMode);
};

static __forceinline bool CanActivateBody(const hknpBody& body)
{
    union
    {
        hkUint32 u;
        hkUint8 b[4];
    } maskedFlags;
    maskedFlags.u = body.m_flags.get(9);
    return maskedFlags.b[0] == 0 && (body.m_motionId + 1) != 0;
}

void hknpWorldEx::handleConstraintActivationMode(hknpConstraint* constraint, hknpActivationMode::Enum activationMode)
{
    hknpThreadSafetyCheck& tsc = m_threadSafetyCheck;
    tsc.acquireReadAccess();
    int enabled = m_enableDeactivation != 0;
    tsc.releaseReadAccess();
    if (!enabled)
        return;

    const hknpBody& bodyA = getBody(constraint->m_bodyIdA);
    const hknpBody& bodyB = getBody(constraint->m_bodyIdB);

    bool canA = CanActivateBody(bodyA);
    bool canB = CanActivateBody(bodyB);

    if (activationMode == hknpActivationMode::ACTIVATE_IF_NECESSARY && canA && canB)
    {
        hknpIslandId islandA = bodyA.m_islandId;
        hknpIslandId islandB = bodyB.m_islandId;
        if (islandA != islandB)
        {
            m_deactivationManager->connectDeactivatedIslands(islandA, islandB);
        }
        return;
    }

    if (canA && (bodyB.m_flags.anyIsSet(8) || activationMode == hknpActivationMode::FORCE_ACTIVATE))
    {
        m_deactivationManager->requestIslandActivation(bodyA.m_islandId);
    }

    if (canB && (bodyA.m_flags.anyIsSet(8) || activationMode == hknpActivationMode::FORCE_ACTIVATE))
    {
        m_deactivationManager->requestIslandActivation(bodyB.m_islandId);
    }
}
}   // namespace f4m_1414c41f0

// @f4 0x1414c4430
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414c4430 {
#define g_vectorfConstants DAT_143828450

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};







struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};



class hknpMotion { public:
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpMotionId {unsigned value;};
struct hknpBody {unsigned __int64 field00;unsigned __int64 field08;unsigned __int64 field10;unsigned __int64 field18;unsigned __int64 field20;unsigned __int64 field28;unsigned __int64 field30;unsigned __int64 field38;unsigned __int64 field40;unsigned __int64 field48;unsigned __int64 field50;unsigned __int64 field58;unsigned field60; hknpBodyId nextAttachedBodyId;hknpMotionId motionId; unsigned broadPhaseId;unsigned __int64 field70;unsigned __int64 field78;unsigned __int64 field80;unsigned __int64 field88;};
struct hknpMotionManager {void* field00; hknpMotion* motions; void removeActiveMotion(hknpMotion&,hknpMotionId);};
struct hknpWorldEx {unsigned __int64 field00,field08,field10; hknpMotionManager* motionManager; hknpBody* bodies; void removeActiveMotionIfNoAddedBodies(hknpMotionId);};
// src: PC_PDB_2019 0x1414c4430
void hknpWorldEx::removeActiveMotionIfNoAddedBodies(hknpMotionId id){
 if(id.value==0) return;
 hknpMotion& motion=motionManager->motions[static_cast<int>(id.value)];
 if(motion.m_solverId.value()==0x7fffffff) return;
 hknpBodyId first=motion.m_firstAttachedBodyId;
 hknpBodyId current=first;
 do {
  const hknpBody& body=bodies[static_cast<int>(current.m_value)];
  if(body.broadPhaseId+1) return;
  current=body.nextAttachedBodyId;
 } while(current.m_value!=first.m_value);
 motionManager->removeActiveMotion(motion,id);
}
}   // namespace f4m_1414c4430
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414c4a80
namespace f4m_1414c4a80 {
// src: PC_PDB_2019 0x1414c4a80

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

namespace hkBlockStreamBase
{
    class Block
    {
    public:
        typedef hkUint16 CountType;

        unsigned char m_unknown000[8];
        int m_blockIndexInStream;
    };

    class Stream
    {
    public:
        void* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
    };

    class Range
    {
    public:
        __forceinline void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            Block::CountType startByteLocation = Block::CountType(writer->m_currentByteLocation);
            Block::CountType startBlockNumElements = Block::CountType(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);

            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        // align(16): without it the function differs on both unit flag sets (measured)
        __declspec(align(16)) Block* m_startBlock;
        Block::CountType m_startByteLocation;
        Block::CountType m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };
}
// src: Havok 2014.1.0 SDK, hkBlockStreamBaseRange.h / hkBlockStreamBaseRange.inl

class hkCommand;
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
    virtual void exec(const hkCommand& command) = 0;
    virtual void print(const hkCommand& command, hkOstream& stream) const {}
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    void exec(const hkCommand& command);

    hkBlockStreamBase::Writer m_writer;
};

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;
class hknpEventDispatcher;
class hkPrimaryCommandDispatcher;

struct hkSignal
{
    __forceinline bool hasSubscriptions()
    {
        return (m_slots & ~(unsigned __int64)3) != 0;
    }

    unsigned __int64 m_slots;
};

template <typename TArg1, typename TArg2>
class hkSignal2 : public hkSignal
{
public:
    void fire(TArg1 arg1, TArg2 arg2);
};

class hknpWorldSignals
{
public:
    unsigned char m_unknown000[0xd0];
    hkSignal2<hknpWorld*, hknpSolverData*> m_postCollide;
    unsigned char m_unknown0d8[0x10];
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    void exec(const hkCommand& command);

    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpInternalCommandProcessor
{
public:
    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    unsigned char m_unknown000[0x18];
    hknpSolverData* m_solverData;
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpCommandGrid;

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    unsigned char m_unknown008[0x3a0 - 8];
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
    hkPadSpu<hknpCommandGrid*> m_commandGrid;
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher* primaryDispatcher, hknpEventDispatcher* eventDispatcher);

    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
};

class hknpSolverData
{
public:
    unsigned char m_unknown000[0x150];
    hknpSimulationContext* m_simulationContext;
};

class hknpWorld
{
public:
    unsigned char m_unknown000[0x4b0];
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    unsigned char m_unknown5a0[0x648 - 0x5a0];
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    unsigned char m_unknown658[0x670 - 0x658];
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
};

class hknpWorldEx : public hknpWorld
{
public:
    void postCollide(hknpSolverData* solverData);
};

void hknpWorldEx::postCollide(hknpSolverData* solverData)
{
    if (m_simulationStage != 8)
    {
        return;
    }

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 616 B without
    monitorStream->timerCommand("TtPostCollide");

    hknpSimulationThreadContext* threadContext = m_simulationContext->getThreadContext();

    {
        monitorStream->timerCommand("TtDispatchCommands");
        m_eventDispatcher->beginDispatch(solverData, threadContext);
        m_internalPhysicsCommandDispatcher->beginDispatch(solverData, threadContext);
        m_simulationContext->dispatchPostCollideCommands(threadContext->m_world.val()->m_commandDispatcher, m_eventDispatcher.val());
        m_internalPhysicsCommandDispatcher->endDispatch();
        m_eventDispatcher->endDispatch();
        monitorStream->timerCommand("Et");
    }

    for (int i = 0; i < m_simulationContext->m_numCpuThreads; ++i)
    {
        hknpSimulationThreadContext& context = m_simulationContext->m_threadContexts[i];   // Q14: the current thread context, kept for the bytes (the PDB lists no such local); 551 B with it, 568 B without
        context.m_currentGridEntryRange.setStartPoint(&context.m_commandWriter.val()->m_writer);
    }

    if (m_signals.m_postCollide.hasSubscriptions())
    {
        monitorStream->timerCommand("TtPostCollideSignal");
        m_signals.m_postCollide.fire(this, solverData);
        monitorStream->timerCommand("Et");
    }

    monitorStream->timerCommand("EtPostCollide");
}
}   // namespace f4m_1414c4a80

// @f4 0x1414c4f20
namespace f4m_1414c4f20 {
// src: PC_PDB_2019 0x1414c4f20
// hknpWorldEx::postSolve: after the solver, applies the scheduled body changes, dispatches the commands, fires the
// post-solve signal, keeps the contact caches and deletes the solver data and the simulation context, all inside
// the "PostSolve" timer (Havok/Physics/Physics/Dynamics/World/hknpWorldEx.cpp).

extern unsigned long DAT_145b02f18;   // thread-local slot of the monitor stream

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream& getInstance() { return *(hkMonitorStream*)TlsGetValue(DAT_145b02f18); }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    __forceinline void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = (TimerCommand*)m_end;
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = (char*)(h + 1);
        }
    }

    // a timer command that takes the time before advancing the end pointer and stores it after
    __forceinline void timerBegin(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = (TimerCommand*)m_end;
            h->m_commandAndMonitor = command;
            unsigned int time = (unsigned int)__rdtsc();
            m_end = (char*)(h + 1);
            h->m_time0 = time;
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkThreadLocalBlockStreamAllocator;
class hkPrimaryCommandDispatcher;

namespace hkBlockStreamBase
{
    class Stream
    {
    public:
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);

        char m_data[0x100];
    };
}

class hknpSimulationThreadContext
{
public:
    char m_pad[0x270];
    void* m_270;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    void* m_280;
};

class hknpSimulationContext
{
public:
    ~hknpSimulationContext();
    void clear();
    hknpSimulationThreadContext* getThreadContext();
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);

    void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes); }

    char m_data[0x2fb0];
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        char m_pad[0x100];
        hkBlockStreamBase::Stream m_contactCacheStream;
        hkBlockStreamBase::Stream m_childContactCacheStream;
        char m_pad300[0x200];
    };

    virtual void clear(void* a, void* b);

    char m_pad8[0x138];
    ThreadData* m_threadDataData;
    int m_threadDataSize;
    int m_threadDataCapacityAndFlags;
    hknpSimulationContext* m_simulationContext;
    char m_pad158[0x8];
};

class hknpWorld;

template <typename T>
class hkSignal1
{
public:
    bool hasSubscriptions() const { return (m_slots & ~(unsigned __int64)3) != 0; }
    void fire(T t);

    unsigned __int64 m_slots;
};

class hknpBodyManager
{
    friend class hknpWorld;
    friend class hknpWorldEx;
protected:
    void clearAllScheduledBodyChanges();
public:
    char m_data[0xc8];
};

class hknpVirtualA
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};

class hknpWorld
{
public:
    char m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    char m_padd8[0x160 - 0xd8];
    hknpVirtualA* m_160;
    char m_pad168[0x208 - 0x168];
    bool m_keepContactCaches;
    char m_pad209[7];
    hkBlockStreamBase::Stream m_contactCacheStream;
    char m_pad310[0x3fc - 0x310];
    int m_postSolveCount;
    char m_pad400[0x590 - 0x400];
    hkSignal1<hknpWorld*> m_postSolveSignal;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    char m_pad5a0[0x648 - 0x5a0];
    hknpVirtualA* m_648;
    char m_pad650[0x670 - 0x650];
    int m_simulationStage;
};

class hknpWorldEx : public hknpWorld
{
public:
    void postSolve(hknpSolverData* solverData);
};

void hknpWorldEx::postSolve(hknpSolverData* solverData)
{
    if (m_simulationStage != 0x40)
    {
        return;
    }

    hkMonitorStream::getInstance().timerCommand("TtPostSolve");

    hknpSimulationContext* simulationContext = solverData->m_simulationContext;
    hknpSimulationThreadContext* threadContext = simulationContext->getThreadContext();

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtclearAllScheduledBodyChanges");
        m_bodyManager.clearAllScheduledBodyChanges();
        timerStream.timerCommand("Et");
    }

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtDispatchCommands");
        simulationContext->dispatchCommands(m_commandDispatcher);
        m_648->vf6();
        timerStream.timerCommand("Et");
    }

    m_postSolveCount++;

    if (m_postSolveSignal.hasSubscriptions())
    {
        hkMonitorStream::getInstance().timerBegin("TtPostSolveSignal");
        m_postSolveSignal.fire(this);
        hkMonitorStream::getInstance().timerCommand("Et");
    }

    if (m_keepContactCaches)
    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtcopyContactCaches");
        m_contactCacheStream.clear(threadContext->m_tempAllocator);
        for (int i = 0, n = solverData->m_threadDataSize; i < n; i++)
        {
            hknpSolverData::ThreadData& threadData = solverData->m_threadDataData[i];
            m_contactCacheStream.append(threadContext->m_tempAllocator, &threadData.m_childContactCacheStream);
            m_contactCacheStream.append(threadContext->m_tempAllocator, &threadData.m_contactCacheStream);
        }
        timerStream.timerCommand("Et");
    }

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtDeleteSimulationContext");
        solverData->clear(threadContext->m_280, threadContext->m_270);
        delete solverData;
        simulationContext->clear();
        delete simulationContext;
        timerStream.timerCommand("Et");
    }

    m_160->vf9();

    hkMonitorStream::getInstance().timerCommand("EtPostSolve");
}
}   // namespace f4m_1414c4f20
