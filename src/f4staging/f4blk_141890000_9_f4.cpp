// src/f4staging/f4blk_141890000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418996b0
namespace f4m_1418996b0 {
class hkbCharacter;
class hkbCondition;
class hkbEventPayload;
class hkbEventPropertyArray;
class hkbGeneratorSyncInfo;
class hkbNodeInfo;
class hkbStateListener;
class hkbStateMachineStateIdSelector;
class hkbTransitionEffect;
class hkbVariableBindingSet;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbEventBase
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEvent : public hkbEventBase
{
    hkbNode* m_sender;
};

class hkbStateMachine : public hkbGenerator
{
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    class TransitionInfo
    {
    public:
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
        bool m_hasEventlessTransitions;
        bool m_hasTimeBoundedTransitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkRefPtr<hkbStateListener>> m_listeners;
        hkRefPtr<hkbEventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<hkbEventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
    };

    enum StartStateMode
    {
        START_STATE_MODE_DEFAULT = 0,
        START_STATE_MODE_CHOOSER = 3
    };
    enum StateMachineSelfTransitionMode : int;

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbStateMachineStateIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, hkInt8> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;

    static_assert(sizeof(TransitionInfo) == 0x48, "TransitionInfo layout");

public:
    int getStateIndex(int stateId) const;
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");

// src: PC_PDB_2019 0x1418996b0
bool hkbStateMachine::isValid(const hkbCharacter*, hkStringPtr& errorString) const
{
    if (m_states.getSize() == 0) {
        errorString = "There must be at least one state.";
        return false;
    }
    if (m_startStateMode.val() == START_STATE_MODE_DEFAULT && getStateIndex(m_startStateId) == -1) {
        errorString = "The start state ID is invalid.";
        return false;
    }
    if (m_startStateMode.val() == START_STATE_MODE_CHOOSER && !m_startStateIdSelector.val()) {
        errorString = "You must provide a start state chooser.";
        return false;
    }
    if (m_states.getSize() > 32768) {
        errorString = "You have too many states in this graph for a state machine optimization.";
        return false;
    }

    hkStringBuf errors;
    for (int stateIndex = 0; stateIndex < m_states.getSize(); ++stateIndex) {
        const StateInfo* state = m_states[stateIndex];
        const TransitionInfoArray* transitions = state->m_transitions;
        if (transitions) {
            for (int transitionIndex = 0; transitionIndex < transitions->m_transitions.getSize(); ++transitionIndex) {
                const TransitionInfo& transition = transitions->m_transitions[transitionIndex];
                if (transition.m_eventId == -1 && !transition.m_condition.val()) {
                    hkStringBuf message("Transition from state ");
                    message += state->m_name.cString();
                    message += " to state ";
                    message += m_states[getStateIndex(transition.m_toStateId)]->m_name.cString();
                    message += " should have either have a valid event or a condition.\n";
                    errors += message.cString();
                }
            }
        }
    }

    const TransitionInfoArray* wildcardTransitions = m_wildcardTransitions;
    if (wildcardTransitions) {
        for (int transitionIndex = 0; transitionIndex < wildcardTransitions->m_transitions.getSize(); ++transitionIndex) {
            const TransitionInfo& transition = wildcardTransitions->m_transitions[transitionIndex];
            if (transition.m_eventId == -1 && !transition.m_condition.val()) {
                hkStringBuf message("Wildcard transition to state ");
                message += m_states[getStateIndex(transition.m_toStateId)]->m_name.cString();
                message += " should have either have a valid event or a condition.\n";
                errors += message.cString();
            }
        }
    }

    if (errors.getLength() == 0) {
        return true;
    }
    errorString = errors.cString();
    return false;
}
}   // namespace f4m_1418996b0

// @f4 0x141899a70
namespace f4m_141899a70 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void* blockAlloc(int32_t a_numBytes);
};

struct hkMemoryRouter
{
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
	uint64_t unk50;
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

class hkbBehaviorGraph;
class hkbNode;

class hkbStateMachine
{
public:
	static void* operator new(size_t a_size)
	{
		hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
		return router->heap->blockAlloc(static_cast<int32_t>(a_size));
	}
	static void operator delete(void*, size_t) {}

	virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

	uint8_t unk08[0x140];

protected:
	hkbStateMachine(const hkbStateMachine& sm, hkbBehaviorGraph& rootBehavior);
};

// src: PC_PDB_2019 0x141899a70
hkbNode* hkbStateMachine::cloneNode(hkbBehaviorGraph& rootBehavior) const
{
	return reinterpret_cast<hkbNode*>(new hkbStateMachine(*this, rootBehavior));
}
}   // namespace f4m_141899a70

// @f4 0x141899ad0
namespace f4m_141899ad0 {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbNodeInternalStateInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

private:
    unsigned char m_bindingData[0x28];
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    unsigned char m_childData[0x2c];
    char m_flags;

    enum FlagBit
    {
        ACTIVE = 4,
        SAVED_STATE_FLAG = 6
    };

    bool getFlag(FlagBit bit) const { return (static_cast<unsigned int>(m_flags) >> bit) & 1; }
};

class hkbNode : public hkbBindable
{
public:
    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren();
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state,
        hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& stateInfo);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& graph) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;

    hkStringPtr m_name;
    short m_id;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    unsigned char m_generatorData[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    unsigned char m_partitionData[0x18];
};

class hkbTransitionEffect : public hkbGenerator
{};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;

    bool isActive(const hkbNode* node) const
    {
        const hkbNode* clone = getNodeClone(const_cast<hkbNode*>(node));
        return clone && clone->m_nodeInfo && clone->m_nodeInfo->getFlag(hkbNodeInfo::ACTIVE);
    }
};

class hkbGeneratorSyncInfo
{
    unsigned char m_syncState[0xa8];
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject
{
public:
    explicit hkbReferencedGeneratorSyncInfo(const hkbGeneratorSyncInfo& syncInfo);

private:
    hkbGeneratorSyncInfo m_syncInfo;
};

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkbNodeInternalStateInfo() {}
    virtual ~hkbNodeInternalStateInfo();

    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
    hkStringPtr m_name;
    hkRefPtr<hkReferencedObject> m_internalState;
    short m_nodeId;
    bool m_isActive;
    bool m_savedStateFlag;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalState;
        unsigned char m_transitionData[0x18];
    };

    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;

private:
    unsigned char m_stateMachineData[0x58];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;

private:
    unsigned char m_stateData[0x48];
};

static_assert(sizeof(hkbNodeInfo) == 0x40, "node info layout");
static_assert(sizeof(hkbNodeInternalStateInfo) == 0x30, "node snapshot layout");
static_assert(sizeof(hkbReferencedGeneratorSyncInfo) == 0xb8, "sync snapshot layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "active transition layout");
static_assert(sizeof(hkbStateMachineInternalState) == 0x68, "state machine snapshot layout");

// src: shared symbol map (hkbStateMachine::getInternalStateUser)
void hkbStateMachine::getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const
{
    hkbStateMachineInternalState& stateMachineState = static_cast<hkbStateMachineInternalState&>(state);
    for (int index = m_activeTransitions.getSize() - 1; index >= 0; --index) {
        hkbTransitionEffect* effect = m_activeTransitions[index].m_transitionEffect;
        if (graph.isActive(effect)) {
            hkReferencedObject* effectState = effect->createInternalState();
            if (effectState) {
                effect->getInternalState(*effectState);
                hkbNodeInternalStateInfo* stateInfo = new hkbNodeInternalStateInfo;
                stateInfo->m_internalState.setAndDontIncrementRefCount(effectState);
                const hkbNodeInfo& nodeInfo = *effect->m_nodeInfo;
                stateInfo->m_syncInfo.setAndDontIncrementRefCount(new hkbReferencedGeneratorSyncInfo(*effect->m_syncInfo));
                stateInfo->m_isActive = nodeInfo.getFlag(hkbNodeInfo::ACTIVE);
                stateInfo->m_savedStateFlag = nodeInfo.getFlag(hkbNodeInfo::SAVED_STATE_FLAG);
                stateInfo->m_name = effect->m_name;
                stateInfo->m_nodeId = effect->m_id;
                stateMachineState.m_activeTransitions[index].m_transitionEffectInternalState = stateInfo;
            }
        } else {
            stateMachineState.m_activeTransitions.removeAtAndCopy(index);
        }
    }
}
}   // namespace f4m_141899ad0
