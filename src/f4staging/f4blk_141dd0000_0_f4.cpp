// src/f4staging/f4blk_141dd0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dd0570
namespace f4m_141dd0570 {
class hclCollidable;
class hclAction;
class hclWorldListener;
class hclClothInstance;

enum hkJobType
{
    kClothJob = 8   // name is a guess; the cloth job constructor writes this type
};

class hkJobQueue
{
public:
    struct JobQueueEntry;

    enum JobPriority
    {
        kJobPriority0,   // meaning unknown
        kJobPriority1    // meaning unknown
    };

    void setQueueCapacityForJobType(hkJobType type, int queueCapacity);
    void addJob(JobQueueEntry& job, JobPriority priority);
};

class hclWorld : public hkReferencedObject
{
public:
    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_worldCollidables;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;
    hkArray<void*, hkContainerHeapAllocator> m_buffers;
    hkArray<bool, hkContainerHeapAllocator> m_bufferInUse;
    // m_buffersCriticalSection (0x70, 40 bytes): its type is not in the shared headers
    hkUint64 uiUnknown70;   // meaning unknown
    hkUint64 uiUnknown78;   // meaning unknown
    hkUint64 uiUnknown80;   // meaning unknown
    hkUint64 uiUnknown88;   // meaning unknown
    hkUint64 uiUnknown90;   // meaning unknown
    hkBool m_useLockedCache;
    hkBool m_onTheFlyNotifications;

private:
    void _operatorSequenceInitStep(hkJobQueue* jobQueue, float timestep, bool onlyValid, void* buffer);
};

class hclClothState : public hkReferencedObject
{
public:
    hkUint64 uiUnknown10;                                              // meaning unknown
    hkArray<unsigned int, hkContainerHeapAllocator> operatorIndices;   // name is a guess
};

class hclClothData : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkUint64 uiUnknown28;   // meaning unknown
    hkUint64 uiUnknown30;   // meaning unknown
    hkUint64 uiUnknown38;   // meaning unknown
    hkUint64 uiUnknown40;   // meaning unknown
    hkUint64 uiUnknown48;   // meaning unknown
    hkUint64 uiUnknown50;   // meaning unknown
    hkArray<hclClothState*, hkContainerHeapAllocator> clothStates;   // name is a guess
};

class hclOperatorExecutionData
{
public:
    float m_timeStep;
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};

class hclClothInstance : public hkReferencedObject
{
public:
    hkBool _checkInstanceValidity() const;

    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
};

class hclOperatorSequenceJob
{
public:
    hclOperatorSequenceJob(const hclOperatorExecutionData& executionData);

    hkUint8 uiUnknown00;                        // meaning unknown
    hkUint8 uiUnknown01;                        // meaning unknown
    hkUint8 uiUnknown02;                        // meaning unknown
    hkUint8 uiUnknown03;                        // meaning unknown
    hkUint16 uiUnknown04;                       // meaning unknown
    hkInt16 iUnknown06;                         // meaning unknown
    hkUint64 uiUnknown08;                       // meaning unknown
    hclOperatorExecutionData executionData;     // name is a guess
    hkUint64 uiUnknown38;                       // meaning unknown
    hkInt32 iUnknown40;                         // meaning unknown
    hkUint32 uiUnknown44;                       // meaning unknown
    hkUint64 uiUnknown48;                       // meaning unknown
    const char* pUnknown50;                     // meaning unknown
    hkUint64 uiUnknown58;                       // meaning unknown
};

// hkError::messageAssert
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 0x141dd0570
void hclWorld::_operatorSequenceInitStep(hkJobQueue* jobQueue, float timestep, bool onlyValid, void* buffer)
{
    const int numInstances = m_clothInstances.getSize();
    jobQueue->setQueueCapacityForJobType(kClothJob, numInstances);

    for (int i = 0; i < numInstances; i++)
    {
        hclClothInstance* clothInstance = m_clothInstances[i];
        if (onlyValid && !clothInstance->_checkInstanceValidity())
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid \"" << clothInstance->m_clothData->m_name.cString() << "\" cloth instance. Ignoring.";
            FUN_1416ddfb0(0xabba7812, assertBuf, "World\\hclWorld.cpp", 414);
            continue;
        }

        const hclClothState* state = clothInstance->m_clothData->clothStates[clothInstance->m_currentState];
        if (state->operatorIndices.getSize() == 0)
        {
            clothInstance->m_stateTiming = 0.0f;
            continue;
        }

        hclOperatorExecutionData runtimeData;
        runtimeData.m_timeStep = timestep;
        runtimeData.m_stateTiming = 0.0f;
        runtimeData.m_clothInstance = clothInstance;
        runtimeData.m_world = this;
        runtimeData.m_onTheFlyNotifications = m_onTheFlyNotifications;
        runtimeData.m_runtimeBuffer = nullptr;

        hclOperatorSequenceJob operatorSequenceJob(runtimeData);
        jobQueue->addJob(reinterpret_cast<hkJobQueue::JobQueueEntry&>(operatorSequenceJob), hkJobQueue::kJobPriority1);
    }
}
}   // namespace f4m_141dd0570
