// src/f4staging/f4blk_141890000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14189c300
namespace f4m_14189c300 {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbBindableCollector;
class hkbEvent;
class hkbStateListener;
class hkbTransitionEffect;
class hkbStateChooser;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

private:
    hkUint8 m_bindableData[0x20];
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    hkUint8 m_nodeData[0x20];
};

class hkbGenerator : public hkbNode
{
private:
    hkUint8 m_generatorData[0x38];
};

class hkbCharacter : public hkReferencedObject
{
public:
    __forceinline const hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph; }

private:
    hkUint8 m_characterData[0x70];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    __forceinline bool shouldValidateGenerators() const { return m_validateGenerators; }

private:
    hkUint8 m_behaviorGraphData[0x126];
    bool m_validateGenerators;
};

class hkbContext
{
public:
    __forceinline hkbCharacter* getCharacter() const { return m_character; }
    __forceinline const hkbBehaviorGraph* getBehavior() const
    {
        return m_behavior ? m_behavior : m_character->getBehaviorGraph();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class hkbCondition : public hkReferencedObject
{
public:
    virtual bool isTrue(const hkbContext& context) const = 0;
};

class hkbStateMachine : public hkbGenerator
{
public:
    int getStateIndex(int stateId) const;

    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        hkReal m_enterTime;
        hkReal m_exitTime;
    };

    class TransitionInfo
    {
    public:
        enum TransitionFlags
        {
            FLAG_USE_TRIGGER_INTERVAL = 0x1,
            FLAG_DISABLED = 0x20,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 0x40,
            FLAG_DISALLOW_RANDOM_TRANSITION = 0x80,
            FLAG_DISABLE_CONDITION = 0x100,
            FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 0x200,
            FLAG_IS_LOCAL_WILDCARD = 0x800,
            FLAG_FROM_NESTED_STATE_ID_IS_VALID = 0x1000,
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkRefPtr<hkbStateListener> > m_listeners;
        hkRefPtr<hkReferencedObject> m_enterNotifyEvents;
        hkRefPtr<hkReferencedObject> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        hkReal m_probability;
        hkBool m_enable;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

private:
    void findValidTransitions(const hkbStateMachine* nestedStateMachine, hkInt16 fromStateIndex, int eventId,
        int toStateId, bool ignoreEventId, bool ignoreToStateId, bool isLocalWildcard, const hkbContext& context,
        hkArray<TransitionInfoReference>& validTransitions);

    hkUint8 m_startStateData[0x24];
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    hkUint8 m_stateChangeEvents[0xc];
    int m_currentStateId;
    hkUint8 m_transitionSettings[0xc];
    hkArray<hkRefPtr<StateInfo> > m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkUint8 m_activeTransitionData[0x18];
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkUint8 m_delayedTransitionData[0x18];
    int m_previousStateId;
};

static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfoReference) == 6, "TransitionInfoReference layout");

// src: reasoned from the assigned decorated symbol
void hkbStateMachine::findValidTransitions(const hkbStateMachine* nestedStateMachine, hkInt16 fromStateIndex, int eventId,
    int toStateId, bool ignoreEventId, bool ignoreToStateId, bool isLocalWildcard, const hkbContext& context,
    hkArray<TransitionInfoReference>& validTransitions)
{
    const TransitionInfoArray* transitionArray =
        fromStateIndex == -1 ? m_wildcardTransitions.val() : m_states[fromStateIndex]->m_transitions.val();
    const hkArray<hkUint8>& transitionFlags = fromStateIndex == -1 ? m_wildcardTransitionFlags : m_transitionFlags;
    if (!transitionArray) {
        return;
    }

    for (int i = 0; i < transitionArray->m_transitions.getSize(); ++i) {
        const TransitionInfo& transition = transitionArray->m_transitions[i];
        const bool inTriggerInterval = (transitionFlags[i] & TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) != 0;
        if (!ignoreEventId && transition.m_eventId != eventId) {
            if (eventId == -1) {
                continue;
            }
            if (!(eventId == m_returnToPreviousStateEventId && transition.m_toStateId == m_previousStateId &&
                    m_previousStateId != m_currentStateId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE)) &&
                !(eventId == m_randomTransitionEventId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_DISALLOW_RANDOM_TRANSITION))) {
                continue;
            }
        }
        if (!ignoreToStateId && transition.m_toStateId != toStateId) {
            continue;
        }
        if (isLocalWildcard &&
            (transition.m_flags.noneIsSet(TransitionInfo::FLAG_IS_LOCAL_WILDCARD) ||
                (m_currentStateId == transition.m_toStateId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE)))) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) && !inTriggerInterval) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_DISABLED)) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_FROM_NESTED_STATE_ID_IS_VALID) &&
            (!nestedStateMachine || transition.m_fromNestedStateId != nestedStateMachine->m_currentStateId)) {
            continue;
        }

        bool isValid;
        {
            hkStringPtr errorString;
            const StateInfo& toState = *m_states[getStateIndex(transition.m_toStateId)].val();
            isValid = toState.m_enable &&
                (!context.getBehavior()->shouldValidateGenerators() ||
                    (toState.m_generator.val() && toState.m_generator->isValid(context.getCharacter(), errorString))) &&
                (!transition.m_condition.val() || transition.m_flags.anyIsSet(TransitionInfo::FLAG_DISABLE_CONDITION) ||
                    transition.m_condition->isTrue(context));
        }
        if (isValid) {
            TransitionInfoReference& reference = validTransitions.expandOne();
            reference.m_transitionIndex = static_cast<hkInt16>(i);
            reference.m_fromStateIndex = fromStateIndex;
        }
    }
}
}   // namespace f4m_14189c300
