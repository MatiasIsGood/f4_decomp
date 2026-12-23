// src/f4staging/f4blk_141890000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14189e280
namespace f4m_14189e280 {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbCondition;
class hkbContext;
class hkbEvent;
class hkbEventQueue;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbStateListener;
class hkbStateMachine;
class hkbVariableBindingSet;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    virtual ~hkbNodeInternalStateInfo();
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior, bool force);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);

    hkbVariableBindingSet* getVariableBindingSet() const { return m_variableBindingSet.val(); }

protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;
    typedef hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*> NodeStateMap;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timeStep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void restoreInternalState(const hkbContext& context, const hkReferencedObject& state, NodeStateMap& states);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& behavior) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& behavior, hkReferencedObject& state) const;
    virtual void setInternalState(const hkbContext& context, const hkReferencedObject& state);
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state, NodeStateMap& states);
    virtual void getActiveEvents(hkPointerMap<int, bool>& events) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    void setId(hkUint16 id) { m_id = id; }

protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    struct hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** children,
        hkbGeneratorOutput& output, float timeOffset) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& context);
    virtual void setLocalTime(const hkbContext& context, float time);
    virtual void startEcho(float duration);
    virtual void preUpdate(const hkbContext& context, float timeStep);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);

protected:
    hkUint8 m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual bool isDone() = 0;
    virtual void setFromGenerator(hkbGenerator* generator) = 0;
    virtual void setToGenerator(hkbGenerator* generator) = 0;
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& stateMachine);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behavior);

    hkInt8 m_selfTransitionMode;
    hkInt8 m_eventMode;
    hkInt8 m_defaultEventMode;
    struct hkbPatchedBindingInfo* m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct StateMachineInfo
    {
        const hkbStateMachine* m_stateMachineTemplate;
        hkbBehaviorGraph* m_behavior;
        hkUint8 m_nestedStateInfo[0x20];
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkUint8 m_transitionTables[0x10];
        hkPointerMap<const hkbNode*, int> m_stateMachineTemplateToIndex;
        hkUint8 m_stateMachineLinks[0x10];
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachineTemplate;
    };

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
    hkbNode* getOrCreateNodeClone(const hkbContext& context, hkbNode* nodeTemplate, bool createIfInactive);
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;
    hkUint16 getUniqueIdForTransitionEffect();
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool stateOrTransitionChanged);
    static void traverseActiveStates(const hkbContext& context, hkbNode* node, bool entering);

    hkbStateMachine* getStateMachineTemplate(hkUint16 id) const
    {
        return m_globalTransitionData->m_idToStateMachineTemplate.getWithDefault(id, nullptr);
    }

    int getStateMachineIndex(const hkbNode* stateMachineTemplate) const
    {
        return m_globalTransitionData->m_stateMachineTemplateToIndex.getWithDefault(stateMachineTemplate, -1);
    }

    const StateMachineInfo& getStateMachineInfo(int index) const
    {
        return m_globalTransitionData->m_stateMachineInfos[index];
    }

private:
    friend class hkbStateMachine;
    hkUint8 m_behaviorConfiguration[0x60];
    GlobalTransitionData* m_globalTransitionData;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph.val(); }

private:
    hkUint8 m_characterConfiguration[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph& getRootBehavior() const
    {
        return *(m_rootBehavior.val() ? m_rootBehavior.val() : m_character->getBehaviorGraph());
    }

    hkbCharacter* m_character;
    hkRefPtr<hkbBehaviorGraph> m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    mutable bool m_eventTriggeredTransition;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    enum TransitionFlags
    {
        FLAG_DELAY_STATE_CHANGE = 0x10,
        FLAG_TO_NESTED_STATE_ID_IS_VALID = 0x2000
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
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkRefPtr<hkbNodeInternalStateInfo> m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        bool m_isReturnToPreviousState;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        float m_timeDelayed;
        bool m_isDelayedTransitionReturnToPreviousState;
        bool m_wasInAbutRangeLastFrame;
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
        hkArray<hkbStateListener*> m_listeners;
        class EventPropertyArray* m_enterNotifyEvents;
        class EventPropertyArray* m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    int getStateIndex(int stateId) const;

    __forceinline TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& behavior,
        const TransitionInfoReference& reference) const
    {
        if (reference.m_fromStateIndex == -1) {
            const hkbStateMachine* stateMachine = reference.m_stateMachineId == -1
                ? this
                : behavior.getStateMachineTemplate(static_cast<hkUint16>(reference.m_stateMachineId));
            return &stateMachine->m_wildcardTransitions->m_transitions.begin()[reference.m_transitionIndex];
        }
        return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions.begin()[reference.m_transitionIndex];
    }

    __forceinline hkbTransitionEffect* createTransitionEffect(const hkbContext& context,
        const TransitionInfoReference& reference) const
    {
        hkbBehaviorGraph& behavior = context.getRootBehavior();
        hkbTransitionEffect* effect = static_cast<hkbTransitionEffect*>(
            getTransitionInfo(behavior, reference)->m_transition->cloneNode(behavior));
        effect->setParentStateMachine(context, *this);
        if (reference.m_stateMachineId != -1 && effect->getVariableBindingSet()) {
            const int ownIndex = behavior.getStateMachineIndex(behavior.getNodeTemplate(this));
            const hkbBehaviorGraph::GlobalTransitionData& transitions = *behavior.m_globalTransitionData;
            const hkUint16 effectStateMachineId = static_cast<hkUint16>(reference.m_stateMachineId);
            hkbBehaviorGraph* ownBehavior = transitions.m_stateMachineInfos[ownIndex].m_behavior;
            const hkbStateMachine* effectTemplate =
                transitions.m_idToStateMachineTemplate.getWithDefault(effectStateMachineId, nullptr);
            const int effectIndex = behavior.getStateMachineIndex(effectTemplate);
            hkbBehaviorGraph* effectBehavior = behavior.getStateMachineInfo(effectIndex).m_behavior;
            if (effectBehavior != ownBehavior) {
                effect->computePatchedBindings(context, *effectBehavior);
            }
        }
        effect->addReference();
        effect->setId(behavior.getUniqueIdForTransitionEffect());
        return effect;
    }

private:
    void beginTransition(const hkbContext& context, ProspectiveTransitionInfo& prospectiveTransition,
        bool isReturnToPreviousState, bool suppressStateTraversal);
    void endTransition(int transitionIndex, const hkbContext& context, bool force);
    void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext& context, bool inTransition);
    void setSyncVariable(const hkbContext& context, int stateId);
    hkbStateMachine* getNestedStateMachineTemplate(const hkbBehaviorGraph& behavior, int stateIndex);

    hkUint8 m_stateMachineConfiguration[0x38];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    bool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    bool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbNode) == 0x50, "hkbNode layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbTransitionEffect) == 0xa8, "hkbTransitionEffect layout");
static_assert(sizeof(hkbBehaviorGraph::StateMachineInfo) == 0x30, "StateMachineInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfoReference) == 6, "TransitionInfoReference layout");
static_assert(sizeof(hkbStateMachine::ProspectiveTransitionInfo) == 0x10, "ProspectiveTransitionInfo layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "ActiveTransitionInfo layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "DelayedTransitionInfo layout");

// src: PC_PDB_2019 0x14189e280
void hkbStateMachine::beginTransition(const hkbContext& context, ProspectiveTransitionInfo& prospectiveTransition,
    bool isReturnToPreviousState, bool suppressStateTraversal)
{
    hkbBehaviorGraph& behavior = context.getRootBehavior();
    if (getTransitionInfo(behavior, prospectiveTransition.m_transitionInfoReference)
            ->m_flags.anyIsSet(FLAG_TO_NESTED_STATE_ID_IS_VALID)) {
        hkbStateMachine* stateMachine;
        int stateIndex;
        if (prospectiveTransition.m_transitionInfoReference.m_stateMachineId == -1) {
            stateMachine = this;
            stateIndex = getStateIndex(prospectiveTransition.m_toStateId);
        } else {
            stateMachine = static_cast<hkbStateMachine*>(behavior.getNodeClone(behavior.getStateMachineTemplate(
                static_cast<hkUint16>(prospectiveTransition.m_transitionInfoReference.m_stateMachineId))));
            stateIndex = stateMachine->m_nextStartStateIndexOverride;
        }
        hkbStateMachine* nestedTemplate = stateMachine->getNestedStateMachineTemplate(behavior, stateIndex);
        if (nestedTemplate) {
            hkbStateMachine* nestedClone = static_cast<hkbStateMachine*>(
                behavior.getOrCreateNodeClone(context, nestedTemplate, true));
            nestedClone->m_nextStartStateIndexOverride = nestedClone->getStateIndex(
                getTransitionInfo(behavior, prospectiveTransition.m_transitionInfoReference)->m_toNestedStateId);
        }
    }

    if (m_isActive && !suppressStateTraversal) {
        hkbBehaviorGraph::traverseActiveStates(context, this, false);
    }
    setSyncVariable(context, prospectiveTransition.m_toStateId);

    if (getTransitionInfo(behavior, prospectiveTransition.m_transitionInfoReferenceForTE)->m_transition.val() == nullptr) {
        endTransition(m_activeTransitions.getSize() - 1, context, true);
        setStateInternal(prospectiveTransition.m_toStateId, isReturnToPreviousState, context, false);
    } else {
        if (m_activeTransitions.getSize() == m_maxSimultaneousTransitions) {
            endTransition(0, context, true);
        }
        hkbTransitionEffect* effect = createTransitionEffect(context, prospectiveTransition.m_transitionInfoReferenceForTE);
        const int transitionIndex = m_activeTransitions.getSize();
        m_activeTransitions.setSize(transitionIndex + 1);
        ActiveTransitionInfo& activeTransition = m_activeTransitions[transitionIndex];
        activeTransition.m_fromStateId = m_currentStateId;
        activeTransition.m_transitionInfoReference = prospectiveTransition.m_transitionInfoReference;
        activeTransition.m_transitionInfoReferenceForTE = prospectiveTransition.m_transitionInfoReferenceForTE;
        activeTransition.m_transitionEffect = effect;
        activeTransition.m_isReturnToPreviousState = isReturnToPreviousState;
        activeTransition.m_toStateId = prospectiveTransition.m_toStateId;
        effect->m_toGenerator = m_states[getStateIndex(activeTransition.m_toStateId)]->m_generator.val();
        if (transitionIndex == 0) {
            effect->m_fromGenerator = m_states[getStateIndex(activeTransition.m_fromStateId)]->m_generator.val();
        } else {
            effect->m_fromGenerator = m_activeTransitions[transitionIndex - 1].m_transitionEffect;
        }
        if (getTransitionInfo(behavior, prospectiveTransition.m_transitionInfoReference)
                ->m_flags.noneIsSet(FLAG_DELAY_STATE_CHANGE)) {
            setStateInternal(activeTransition.m_toStateId, isReturnToPreviousState, context, true);
        }
    }

    m_delayedTransitions.clear();
    m_stateOrTransitionChanged = true;
    context.getRootBehavior().requestUpdateActiveNodes(context, this, true);
    if (!suppressStateTraversal) {
        hkbBehaviorGraph::traverseActiveStates(context, this, true);
    }
    context.m_eventTriggeredTransition = true;
}
}   // namespace f4m_14189e280

// @f4 0x14189e970
namespace f4m_14189e970 {
class hkbBehaviorGraph;
class hkbContext;
class hkbStateMachine;
class hkbVariableBindingSet;
class hkbStateListener;
class hkbCondition;
class hkbEventPropertyArray;
struct hkbNodeInfo;
struct hkbGeneratorSyncInfo;

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    virtual ~hkbNodeInternalStateInfo();
};

class hkbBindable : public hkReferencedObject
{
protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
protected:
    hkUint8 m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    hkInt8 m_selfTransitionMode;
    hkInt8 m_eventMode;
    hkInt8 m_defaultEventMode;
    struct hkbPatchedBindingInfo* m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbStateMachine* getStateMachineTemplate(hkUint16 id) const
    {
        return m_globalTransitionData->m_idToStateMachineTemplate.getWithDefault(id, nullptr);
    }

    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool stateOrTransitionChanged);

private:
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkUint8 m_stateMachineTables[0x40];
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachineTemplate;
    };

    hkUint8 m_behaviorConfiguration[0x60];
    GlobalTransitionData* m_globalTransitionData;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph.val(); }

private:
    hkUint8 m_characterConfiguration[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph& getRootBehavior() const
    {
        return *(m_rootBehavior.val() ? m_rootBehavior.val() : m_character->getBehaviorGraph());
    }

private:
    hkbCharacter* m_character;
    hkRefPtr<hkbBehaviorGraph> m_rootBehavior;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    enum TransitionFlags
    {
        FLAG_DELAY_STATE_CHANGE = 0x10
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
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkRefPtr<hkbNodeInternalStateInfo> m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct DelayedTransitionInfo;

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
        hkArray<hkbStateListener*> m_listeners;
        hkbEventPropertyArray* m_enterNotifyEvents;
        hkbEventPropertyArray* m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    int getStateIndex(int stateId) const;

private:
    __forceinline TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& behavior,
        const TransitionInfoReference& reference) const
    {
        if (reference.m_fromStateIndex == -1) {
            const hkbStateMachine* stateMachine = reference.m_stateMachineId == -1
                ? this
                : behavior.getStateMachineTemplate(static_cast<hkUint16>(reference.m_stateMachineId));
            return &stateMachine->m_wildcardTransitions->m_transitions[reference.m_transitionIndex];
        }
        return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions[reference.m_transitionIndex];
    }

    void endTransition(int transitionIndex, const hkbContext& context, bool updateActiveNodes);
    void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext& context, bool inTransition);

    hkUint8 m_stateMachineConfiguration[0x38];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    bool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    bool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "ActiveTransitionInfo layout");

// src: PC_PDB_2019 0x14189e970
void hkbStateMachine::endTransition(int transitionIndex, const hkbContext& context, bool updateActiveNodes)
{
    if (transitionIndex < 0) {
        return;
    }

    hkbBehaviorGraph& behavior = context.getRootBehavior();
    const int numActiveTransitions = m_activeTransitions.getSize();
    const int lastTransition = numActiveTransitions - 1;
    const ActiveTransitionInfo* currentTransition = &m_activeTransitions[transitionIndex];
    const int toStateId = currentTransition->m_toStateId;
    while (transitionIndex < lastTransition && currentTransition[1].m_toStateId == toStateId) {
        ++transitionIndex;
        ++currentTransition;
    }

    const ActiveTransitionInfo& transition = m_activeTransitions[transitionIndex];
    if (transitionIndex == lastTransition &&
        getTransitionInfo(behavior, transition.m_transitionInfoReference)->m_flags.anyIsSet(FLAG_DELAY_STATE_CHANGE)) {
        setStateInternal(transition.m_toStateId, transition.m_isReturnToPreviousState, context, false);
    }

    if (transitionIndex < lastTransition) {
        const int stateIndex = getStateIndex(transition.m_toStateId);
        m_activeTransitions[transitionIndex + 1].m_transitionEffect->m_fromGenerator = m_states[stateIndex]->m_generator.val();
        m_activeTransitions[transitionIndex + 1].m_fromStateId = transition.m_toStateId;
    }

    for (int index = 0; index <= transitionIndex; ++index) {
        m_activeTransitions[index].m_transitionEffect->removeReference();
    }

    const int numEndedTransitions = transitionIndex + 1;
    for (int index = numEndedTransitions; index < numActiveTransitions; ++index) {
        memcpy(&m_activeTransitions[index - numEndedTransitions], &m_activeTransitions[index],
            sizeof(ActiveTransitionInfo));
    }
    m_activeTransitions.setSize(numActiveTransitions - numEndedTransitions);
    m_stateOrTransitionChanged = true;

    if (updateActiveNodes) {
        hkbNode* activeNode = this;
        if (m_activeTransitions.getSize() != 0) {
            activeNode = m_activeTransitions[0].m_transitionEffect;
        }
        behavior.requestUpdateActiveNodes(context, activeNode, true);
    }
}
}   // namespace f4m_14189e970

// @f4 0x14189ed00
namespace f4m_14189ed00 {
void FUN_14189ed50(void*, void*, int, int);
void FUN_14189f9b0(void*, int, int);

void FUN_14189ed00(void* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 != -1)
    {
        FUN_14189f9b0(apArg1, apArg3, apArg3);
    }
    FUN_14189ed50(apArg1, apArg2, apArg3, 0);
}
}   // namespace f4m_14189ed00

// @f4 0x14189ed50
namespace f4m_14189ed50 {
class hkbSymbolIdMap;
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
};
class hkbCharacter {
public:
  char m_characterData[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
  hkbBehaviorGraph *root() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }
};
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbStateMachine : public hkbNode {
public:
  struct TransitionInfoReference {
    short m_fromStateIndex, m_transitionIndex, m_stateMachineId;
  };
  struct ProspectiveTransitionInfo {
    TransitionInfoReference m_transitionInfoReference, m_transitionInfoReferenceForTE;
    int m_toStateId;
  };
  struct DelayedTransitionInfo {
    ProspectiveTransitionInfo m_delayedTransition;
    float m_timeDelayed;
    hkBool m_isDelayedTransitionReturnToPreviousState, m_wasInAbutRangeLastFrame;
  };
  char m_pad0[0xb4 - sizeof(hkbNode)];
  int m_transitionToNextHigherStateEventId;
  int m_transitionToNextLowerStateEventId;
  int m_syncVariableIndex;
  int m_currentStateId;
  hkBool m_wrapAroundStateId;
  hkInt8 m_maxSimultaneousTransitions;
  hkInt8 m_startStateMode;
  hkInt8 m_selfTransitionMode;
  hkBool m_isActive;
  char m_pad1[0xd0 - 0xc9];
  hkArray<void *> m_states;
  void *m_wildcardTransitions;
  void *m_stateIdToIndexMap;
  hkArray<char[0x30]> m_activeTransitions;
  hkArray<hkUint8> m_transitionFlags;
  hkArray<hkUint8> m_wildcardTransitionFlags;
  hkArray<DelayedTransitionInfo> m_delayedTransitions;
  char m_pad2[0x141 - 0x130];
  hkBool m_pendingStartState;

  void setState(int stateId, const hkbContext &context, bool ignoreTransitions, bool forceTransition,
                bool clearStateHistory) throw();
  void updateTransitions(const hkbContext &context, int eventId, bool startDelayedAbuttedTransition);

private:
  int getStartStateId(const hkbContext &context) throw();
  bool canTransition(const hkbBehaviorGraph &rootBehavior) const throw();
  void findBestTransitions(const hkbBehaviorGraph &behaviorGraph, int eventId, int fromStateId, int toStateId,
                           bool ignoreEvents, bool ignoreToState, hkbSymbolIdMap *eventIdMap,
                           const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis) throw();
  void requestTransitions(const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis, int eventId,
                          bool setClearHistory, bool clearHistoryValue, bool isGlobal) throw();
  void beginTransition(const hkbContext &context, ProspectiveTransitionInfo &pti, bool isReturnToPreviousState,
                       bool isGlobal) throw();
  bool isThereNextClosestStateId(int stateId, int eventId, int &nextClosestStateId) throw();
};

// src: PC_PDB_2019 0x14189ed50
void hkbStateMachine::updateTransitions(const hkbContext &context, int eventId, bool startDelayedAbuttedTransition) {
  if (m_pendingStartState && eventId == -1) {
    int startStateId = getStartStateId(context);
    if (startStateId != m_currentStateId && m_selfTransitionMode != 0) {
      setState(startStateId, context, false, m_selfTransitionMode == 2, false);
    }
    m_pendingStartState = false;
  }
  const int numDelayed = m_delayedTransitions.getSize();
  for (int i = 0; i < numDelayed; i++) {
    bool begin = startDelayedAbuttedTransition;
    if (!begin && m_delayedTransitions[i].m_delayedTransition.m_transitionInfoReference.m_stateMachineId == -1) {
      const TransitionInfoReference &ref = m_delayedTransitions[i].m_delayedTransition.m_transitionInfoReference;
      hkUint8 *flags;
      if (ref.m_fromStateIndex == -1)
        flags = &m_wildcardTransitionFlags[ref.m_transitionIndex];
      else
        flags = &m_transitionFlags[ref.m_transitionIndex];
      if (*flags & 2) begin = true;
    }
    if (begin) {
      beginTransition(context, m_delayedTransitions[i].m_delayedTransition,
                      m_delayedTransitions[i].m_isDelayedTransitionReturnToPreviousState, false);
      m_delayedTransitions.clear();
      break;
    }
  }
  if (eventId == -1) return;
  if (m_transitionToNextHigherStateEventId == eventId || m_transitionToNextLowerStateEventId == eventId) {
    if (m_states.getSize() > 1) {
      int nextStateId;
      if (isThereNextClosestStateId(m_currentStateId, eventId, nextStateId)) {
        setState(nextStateId, context, false, true, false);
      }
    }
  } else if (canTransition(*context.root())) {
    hkArray<ProspectiveTransitionInfo> ptis;
    hkbSymbolIdMap *eventIdMap = context.m_behavior->m_eventIdMap;
    findBestTransitions(*context.root(), eventId, m_currentStateId, 0, false, true, eventIdMap, context, ptis);
    if (ptis.getSize() > 0) {
      requestTransitions(context, ptis, eventId, false, false, false);
    }
  }
}
}   // namespace f4m_14189ed50

// @f4 0x14189efc0
namespace f4m_14189efc0 {
struct Object_14189efc0 {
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
    void* target;
};

struct Owner_14189efc0 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    Object_14189efc0** entries;
    int32_t count;
    uint32_t unkdc;
    void* fallback;
};

void FUN_14189f050(uint32_t mode, void* target);

void FUN_14189efc0(Owner_14189efc0* owner, uint32_t mode)
{
    for (int32_t i = 0; i < owner->count; ++i) {
        Object_14189efc0* entry = owner->entries[i];
        FUN_14189f050(mode, entry->target);
    }

    if (owner->fallback != 0)
        FUN_14189f050(mode, owner->fallback);
}
}   // namespace f4m_14189efc0
