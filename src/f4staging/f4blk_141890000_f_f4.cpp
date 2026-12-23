// src/f4staging/f4blk_141890000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14189fa20
namespace f4m_14189fa20 {
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbCustomIdSelector;
class hkbEventPayload;
class hkbEventQueue;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
class hkbSyncVariableSetup;
class hkbVariableBindingSet;

// src: reasoned layout of child traversal records
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbBehaviorGraph* m_behavior;
    int m_flags;
    int m_childIndex;
};

// src: reasoned layout of the node's runtime traversal state
struct hkbNodeInfo
{
    bool isActive() const { return ((static_cast<unsigned int>(m_flags) >> 4) & 1) != 0; }

    hkArray<hkbNodeChildInfo> m_children;
    hkArray<hkbNode*> m_parents;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_node;
    hkbGeneratorSyncInfo* m_syncInfo;
    int m_depth;
    signed char m_flags;
};

// src: modding community layouts and virtual names
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);

protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

// src: modding community layouts and virtual names
struct hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

// src: modding community layouts and virtual names
class hkbNode : public hkbBindable
{
public:
    enum GetChildrenFlag
    {
        ACTIVE_ONLY = 1
    };

    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void deactivate(const hkbContext& context);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual hkbNode* cloneNode(hkbBehaviorGraph& behavior) const;
    virtual void precompute(const hkbContext& context);
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void setInternalState(const hkReferencedObject& state);
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    bool isActive() const { return m_nodeInfo && m_nodeInfo->isActive(); }

protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    short m_id;
    signed char m_cloneState;
    signed char m_nodeType;
    hkbNodeInfo* m_nodeInfo;
};

// src: reasoned layout of bone and partition masks
struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    short m_numBones;
    short m_numPartitions;
    short m_numLodBones;
};

// src: modding community layouts and virtual names
class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext& context, hkbGeneratorOutput& output);
    virtual void updateSync(const hkbContext& context);
    virtual void preUpdate(const hkbContext& context, float timestep);
    virtual bool canRecycleOutput() const;
    virtual void setLocalTime(const hkbContext& context, float time);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);

protected:
    hkbGeneratorSyncInfo* m_syncInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
    int m_cachedOutputIndex;
};

class hkbStateMachine;

// src: modding community virtual names
class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& stateMachine);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behavior);
    virtual void setFromGenerator(hkbGenerator* generator);
    virtual bool isDone();
};

// src: PC_PDB_2019 0x14173d880
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

// src: reasoned layout of character setup and drivers
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    short m_currentLod;
    short m_numTracksInLod;
    hkStringPtr m_name;
    class hkbCharacterSetup* m_setup;
    class hkbProjectAssetManager* m_assetManager;
    class hkbRagdollDriver* m_ragdollDriver;
    class hkbCharacterControllerDriver* m_characterControllerDriver;
    class hkbFootIkDriver* m_footIkDriver;
    class hkbHandIkDriver* m_handIkDriver;
    class hkbDockingDriver* m_dockingDriver;
    class hkbAnimationBindingSet* m_animationBindingSet;
    class hkbWorld* m_world;
    hkbGeneratorOutput* m_output;
    hkbBehaviorGraph* m_behaviorGraph;
};

// src: PC_PDB_2019 0x14189fa20
class hkbContext
{
public:
    const hkbBehaviorGraph* getRootBehavior() const
    {
        const hkbBehaviorGraph* rootBehavior = m_rootBehavior;
        if (!rootBehavior) {
            rootBehavior = m_character->m_behaviorGraph;
        }
        return rootBehavior;
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<short, const hkbNodeInternalStateInfo*>* m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager* m_attachmentManager;
};

// src: PC_PDB_2019 0x1416a5aa0
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_initialData = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_initialData == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_initialData, m_initialCapacity);
    }

private:
    T* m_initialData;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14189fa20
class hkbStateMachine : public hkbGenerator
{
    struct StateInfo;
    struct TransitionInfoArray;
    struct DelayedTransitionInfo;
    enum StartStateMode { START_STATE_MODE_DEFAULT };
    enum StateMachineSelfTransitionMode { SELF_TRANSITION_MODE_DEFAULT };

    // src: reasoned layout of an active transition record
    struct ActiveTransitionInfo
    {
        hkRefPtr<hkbTransitionEffect> m_transitionEffect;
        hkbGenerator* m_fromGenerator;
        hkbGenerator* m_toGenerator;
        int m_fromStateId;
        int m_toStateId;
        int m_transitionIndex;
        float m_timeInTransition;
    };

    void updateActiveTransitions(const hkbContext& context);
    void endTransition(int transitionIndex, const hkbContext& context, bool deactivateEffect); // src: PC_PDB_2019 0x14189e970

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, signed char> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    unsigned short m_sCurrentStateIndexAndEntered;
};

static_assert(sizeof(hkbGenerator) == 136, "Generator layout");
static_assert(sizeof(hkbStateMachine) == 328, "State machine layout");
static_assert(sizeof(hkbNodeChildInfo) == 24, "Child record layout");

// src: PC_PDB_2019 0x14189fa20
void hkbStateMachine::updateActiveTransitions(const hkbContext& context)
{
    const int numActiveTransitions = m_activeTransitions.getSize();
    const hkbBehaviorGraph* rootBehavior = context.getRootBehavior();
    for (int i = numActiveTransitions - 1; i >= 0; --i) {
        hkbTransitionEffect* effect = m_activeTransitions[i].m_transitionEffect;
        bool interrupted = false;
        hkbNode* clone = rootBehavior->getNodeClone(effect);
        if (!clone || !clone->isActive() || effect->isDone()) {
            interrupted = true;
        } else if (i < numActiveTransitions - 1) {
            hkbTransitionEffect* nextEffect = m_activeTransitions[i + 1].m_transitionEffect;
            hkLocalArray<hkbNodeChildInfo> childInfos(nextEffect->getMaxNumChildren(hkbNode::ACTIVE_ONLY));
            hkbNode::ChildrenInfo childrenInfo = {childInfos};
            nextEffect->getChildren(hkbNode::ACTIVE_ONLY, childrenInfo);

            const int numChildren = childInfos.getSize();
            for (int childIndex = 0; childIndex < numChildren; ++childIndex) {
                if (childInfos[childIndex].m_node == effect) {
                    goto foundTransitionChild;
                }
            }
            interrupted = true;
        foundTransitionChild:;
        }
        if (interrupted) {
            endTransition(i, context, true);
            break;
        }
    }
}
}   // namespace f4m_14189fa20
