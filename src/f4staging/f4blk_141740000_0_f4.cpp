// src/f4staging/f4blk_141740000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141740660
namespace f4m_141740660 {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbCondition : public hkReferencedObject
{
public:
    virtual bool isTrue(const hkbContext& context) const;
};

struct hkbNodeInfo
{
    unsigned char reserved[0x3c];
    signed char m_flags;
};

class hkbNode : public hkReferencedObject
{
public:
    __forceinline bool isActive() const
    {
        return m_nodeInfo && (static_cast<char>(static_cast<unsigned int>(m_nodeInfo->m_flags) >> 4) & 1);
    }

    unsigned char reserved[0x30];
    unsigned short m_id;
    unsigned char nodeMetadata[6];
    hkbNodeInfo* m_nodeInfo;
};

class hkbStateMachine : public hkbNode
{
public:
    struct TransitionInfo
    {
        enum Flag
        {
            FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 0x200
        };

        unsigned char intervalsAndEffect[0x28];
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        short m_priority;
        hkFlags<Flag, unsigned short> m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    struct StateInfo : public hkReferencedObject
    {
        unsigned char properties[0x58];
        int m_stateId;
    };

    struct TransitionInfoReference
    {
        short m_fromStateIndex;
        short m_transitionIndex;
        short m_stateMachineId;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    int getStateIndex(int stateId) const;
    void beginGlobalTransition(const hkbContext&, ProspectiveTransitionInfo&);

    unsigned char generatorState[0x70];
    int m_currentStateId;
    unsigned char stateMachineSettings[0xc];
    hkArray<hkRefPtr<StateInfo>> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    unsigned char runtimeTransitionState[0x54];
    int m_nextStartStateIndexOverride;
};

class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char characterState[0x70];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbContext(const hkbContext&);
    ~hkbContext();
    __forceinline hkbBehaviorGraph* getBehavior() const
    {
        return m_behavior ? m_behavior : m_character->m_behaviorGraph;
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
    mutable hkbBehaviorGraph* m_behaviorForVariables;
    unsigned char contextState[0x48];
};

class hkbBehaviorGraph : public hkbNode
{
public:
    hkbNode* getNodeClone(hkbNode*) const;
    hkbNode* getOrCreateNodeClone(const hkbContext&, hkbNode*, bool);
    static void traverseActiveStates(const hkbContext&, hkbNode*, bool);

    __forceinline bool isActive(const hkbNode* node) const
    {
        const hkbNode* clone = getNodeClone(const_cast<hkbNode*>(node));
        return clone && clone->isActive();
    }

private:
    struct StateMachineInfo
    {
        hkbStateMachine* m_stateMachine;
        hkbBehaviorGraph* m_behavior;
        void* m_transitions;
        void* m_eventToTransitionIndex;
        void* m_nestedStateMachineIndices;
        int m_parentStateMachineIndex;
        int m_parentStateIndex;
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;

        static StateMachineInfo* getStateMachineInfo(hkArray<StateMachineInfo>& infos, int index)
        {
            return index >= 0 && index < infos.getSize() ? &infos[index] : 0;
        }
    };

    bool processGlobalTransition(const hkbContext&, StateMachineInfo*, int);

    unsigned char graphState[0x98];
    GlobalTransitionData* m_globalTransitionData;
};

bool hkbBehaviorGraph::processGlobalTransition(const hkbContext& context, StateMachineInfo* target, int transitionIndex)
{
    // src: paired hkbBehaviorGraph::processGlobalTransitions call
    const hkbStateMachine::TransitionInfoArray* wildcardTransitions = target->m_stateMachine->m_wildcardTransitions;
    const hkArray<hkbStateMachine::TransitionInfo>* transitions = wildcardTransitions ? &wildcardTransitions->m_transitions : 0;
    if (!transitions || transitionIndex < 0 || transitionIndex >= transitions->getSize()) {
        return false;
    }

    const hkbStateMachine::TransitionInfo* transition = &(*transitions)[transitionIndex];
    hkbBehaviorGraph* savedBehavior = context.m_behaviorForVariables;
    bool transitioned = false;
    context.m_behaviorForVariables = target->m_behavior
        ? static_cast<hkbBehaviorGraph*>(getOrCreateNodeClone(context, target->m_behavior, true))
        : context.getBehavior();
    const hkbCondition* condition = transition->m_condition;
    if (!condition || condition->isTrue(context)) {
        hkArray<StateMachineInfo>& stateMachineInfos = m_globalTransitionData->m_stateMachineInfos;
        StateMachineInfo* traversalRoot = target;
        StateMachineInfo* child = target;
        StateMachineInfo* info = target;
        while (info) {
            hkbStateMachine* clone = static_cast<hkbStateMachine*>(getNodeClone(info->m_stateMachine));
            if (!isActive(info->m_stateMachine) ||
                (clone && clone->m_currentStateId !=
                    (info == target ? transition->m_toStateId : clone->m_states[child->m_parentStateIndex]->m_stateId))) {
                hkbContext cloneContext(context);
                if (info->m_behavior) {
                    cloneContext.m_behaviorForVariables =
                        static_cast<hkbBehaviorGraph*>(getOrCreateNodeClone(context, info->m_behavior, true));
                } else if (context.m_behavior) {
                    cloneContext.m_behaviorForVariables = context.m_behavior;
                } else {
                    cloneContext.m_behaviorForVariables = context.m_character->m_behaviorGraph;
                }
                clone = static_cast<hkbStateMachine*>(getOrCreateNodeClone(cloneContext, info->m_stateMachine, true));
                clone->m_nextStartStateIndexOverride = info == target
                    ? target->m_stateMachine->getStateIndex(transition->m_toStateId)
                    : child->m_parentStateIndex;
            }

            if (isActive(info->m_stateMachine) && info != child) {
                hkbStateMachine* activeClone = static_cast<hkbStateMachine*>(getNodeClone(info->m_stateMachine));
                if (activeClone->m_currentStateId != activeClone->m_states[child->m_parentStateIndex]->m_stateId) {
                    traversalRoot = info;
                }
            }
            int parentIndex = info->m_parentStateMachineIndex;
            child = info;
            info = GlobalTransitionData::getStateMachineInfo(stateMachineInfos, parentIndex);
        }

        hkbBehaviorGraph* traversalBehavior = traversalRoot->m_behavior;
        hkbStateMachine::ProspectiveTransitionInfo prospective;
        prospective.m_transitionInfoReference.m_stateMachineId = -1;
        prospective.m_transitionInfoReferenceForTE.m_transitionIndex = -1;
        prospective.m_transitionInfoReferenceForTE.m_stateMachineId = -1;
        prospective.m_transitionInfoReferenceForTE.m_fromStateIndex = -2;
        prospective.m_transitionInfoReference.m_fromStateIndex = -1;
        prospective.m_transitionInfoReference.m_transitionIndex = static_cast<short>(transitionIndex);
        context.m_behaviorForVariables = !traversalBehavior ? context.getBehavior()
            : static_cast<hkbBehaviorGraph*>(getNodeClone(traversalBehavior));
        traverseActiveStates(context, getNodeClone(traversalRoot->m_stateMachine), false);

        child = target;
        info = target;
        for (;;) {
            hkbStateMachine* clone = isActive(info->m_stateMachine)
                ? static_cast<hkbStateMachine*>(getNodeClone(info->m_stateMachine)) : 0;
            prospective.m_transitionInfoReference.m_stateMachineId = static_cast<short>(target->m_stateMachine->m_id);
            prospective.m_toStateId = info != target && clone
                ? clone->m_states[child->m_parentStateIndex]->m_stateId : transition->m_toStateId;
            prospective.m_transitionInfoReferenceForTE = prospective.m_transitionInfoReference;
            if (clone && clone->m_currentStateId != prospective.m_toStateId) {
                context.m_behaviorForVariables = !info->m_behavior ? context.getBehavior()
                    : static_cast<hkbBehaviorGraph*>(getNodeClone(info->m_behavior));
                clone->beginGlobalTransition(context, prospective);
                transitioned = true;
            }
            int parentIndex = info->m_parentStateMachineIndex;
            child = info;
            if (parentIndex < 0) {
                break;
            }
            info = &stateMachineInfos[parentIndex];
        }

        if (!transitioned && (transition->m_flags.get() &
                                   hkbStateMachine::TransitionInfo::FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE) &&
            isActive(target->m_stateMachine)) {
            hkbStateMachine* clone = static_cast<hkbStateMachine*>(getNodeClone(target->m_stateMachine));
            prospective.m_transitionInfoReference.m_stateMachineId = static_cast<short>(target->m_stateMachine->m_id);
            prospective.m_toStateId = transition->m_toStateId;
            prospective.m_transitionInfoReferenceForTE = prospective.m_transitionInfoReference;
            context.m_behaviorForVariables = !target->m_behavior ? context.getBehavior()
                : static_cast<hkbBehaviorGraph*>(getNodeClone(target->m_behavior));
            clone->beginGlobalTransition(context, prospective);
        }

        context.m_behaviorForVariables = !traversalRoot->m_behavior ? context.getBehavior()
            : static_cast<hkbBehaviorGraph*>(getNodeClone(traversalRoot->m_behavior));
        traverseActiveStates(context, getNodeClone(traversalRoot->m_stateMachine), true);
        transitioned = true;
    }
    context.m_behaviorForVariables = savedBehavior;
    return transitioned;
}
}   // namespace f4m_141740660
