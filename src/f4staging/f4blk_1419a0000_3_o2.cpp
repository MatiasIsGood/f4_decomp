// src/f4staging/f4blk_1419a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a34c0
namespace f4m_1419a34c0 {
// src: PC_PDB_2019 0x1419a34c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter
{
    unsigned char m_pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator& heap()
    {
        return *m_heap;
    }
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
    virtual ~hkReferencedObject();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
};

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u)) {}
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<unsigned char> m_delayedTransitions;
    hkArray<unsigned char> m_activeTransitions;
    unsigned char m_pad[0x68 - 0x50];

    hkbStateMachineInternalState() {}
    virtual ~hkbStateMachineInternalState();
};

class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
};

class hkbStateMachine : public hkbGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbStateMachine::createInternalState()
{
    return new hkbStateMachineInternalState();
}
}   // namespace f4m_1419a34c0

// @f4 0x1419a3550
namespace f4m_1419a3550 {
class hkbEventPayload;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbStateChooser;
class hkbTransitionEffect;

class hkbEventBase
{
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase
{
    const hkbNode* m_sender;
};

class hkbGenerator : public hkReferencedObject
{
    // Inherited node and generator data is not used by state capture.
    hkUint8 m_generatorData[0x78];
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        hkReal m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState;
        hkBool m_wasInAbutRangeLastFrame;
    };

    virtual ~hkbStateMachine();
    virtual void getInternalState(hkReferencedObject& stateOut) const;

private:
    class StateInfo;
    class TransitionInfoArray;

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkbStateChooser* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    hkUint16 m_sCurrentStateIndexAndEntered;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    virtual ~hkbStateMachineInternalState();

    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkbStateMachine::DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_currentStateId;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "Active transition layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "Delayed transition layout");
static_assert(sizeof(hkbStateMachine) == 0x148, "State machine layout");
static_assert(sizeof(hkbStateMachineInternalState) == 0x68, "Internal state layout");

// src: shared Havok behavior symbol
void hkbStateMachine::getInternalState(hkReferencedObject& stateOut) const
{
    hkbStateMachineInternalState& state = static_cast<hkbStateMachineInternalState&>(stateOut);
    state.m_activeTransitions = m_activeTransitions;
    state.m_transitionFlags = m_transitionFlags;
    state.m_wildcardTransitionFlags = m_wildcardTransitionFlags;
    state.m_delayedTransitions = m_delayedTransitions;
    state.m_timeInState = m_timeInState;
    state.m_lastLocalTime = m_lastLocalTime;
    state.m_currentStateId = m_currentStateId;
    state.m_previousStateId = m_previousStateId;
    state.m_nextStartStateIndexOverride = m_nextStartStateIndexOverride;
    state.m_stateOrTransitionChanged = m_stateOrTransitionChanged;
    state.m_echoNextUpdate = m_echoNextUpdate;
    state.m_hasEventlessWildcardTransitions = m_hasEventlessWildcardTransitions;
}
}   // namespace f4m_1419a3550

// @f4 0x1419a3920
namespace f4m_1419a3920 {
class hkbNodeInternalStateInfo;
class hkbTransitionEffect;

class hkbStateMachine : public hkReferencedObject
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        hkReal m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState;
        hkBool m_wasInAbutRangeLastFrame;
    };

    virtual void setInternalState(const hkReferencedObject& internalState);

private:
    void setCurrentStateID(int stateId);

    // The generator and state-machine configuration precede the runtime state.
    hkUint8 m_generatorAndConfiguration[0xe0];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkbStateMachine::DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_currentStateId;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "Active transition layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "Delayed transition layout");

// src: PC_PDB_2019 0x1419a3920
void hkbStateMachine::setInternalState(const hkReferencedObject& internalState)
{
    const hkbStateMachineInternalState& state = static_cast<const hkbStateMachineInternalState&>(internalState);
    m_activeTransitions = state.m_activeTransitions;
    m_transitionFlags = state.m_transitionFlags;
    m_wildcardTransitionFlags = state.m_wildcardTransitionFlags;
    m_delayedTransitions = state.m_delayedTransitions;
    m_timeInState = state.m_timeInState;
    m_lastLocalTime = state.m_lastLocalTime;
    setCurrentStateID(state.m_currentStateId);
    m_previousStateId = state.m_previousStateId;
    m_nextStartStateIndexOverride = state.m_nextStartStateIndexOverride;
    m_stateOrTransitionChanged = state.m_stateOrTransitionChanged;
    m_echoNextUpdate = state.m_echoNextUpdate;
    m_hasEventlessWildcardTransitions = state.m_hasEventlessWildcardTransitions;
}
}   // namespace f4m_1419a3920

// @f4 0x1419a3f30
namespace f4m_1419a3f30 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419a3f30(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419a3f30

// @f4 0x1419a3f60
namespace f4m_1419a3f60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419a3f60(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419a3f60

// @f4 0x1419a3fb0
namespace f4m_1419a3fb0 {
// src: placeholder name FUN_1419a3fb0 (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
struct hkArrayStub_1419a3fb0 {
    char *data; int size; int capacityAndFlags;
    hkArrayStub_1419a3fb0 &FUN_1419a3fb0(const hkArrayStub_1419a3fb0 &other);
};
hkArrayStub_1419a3fb0 &hkArrayStub_1419a3fb0::FUN_1419a3fb0(const hkArrayStub_1419a3fb0 &other)
{
    if ((capacityAndFlags & 0x3fffffff) < other.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = other.size;
        data = (char *)static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = other.size;
    size = n;
    char *dst = data;
    const char *src = other.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace f4m_1419a3fb0
