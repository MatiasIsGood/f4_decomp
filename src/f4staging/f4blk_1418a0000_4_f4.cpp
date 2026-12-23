// src/f4staging/f4blk_1418a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1418a4450
namespace f4m_1418a4450 {
// A string owned when the low bit of the pointer is set.
class hkStringPtr {
public:
    hkStringPtr();
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

// A boolean stored in one byte.
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

// A set of bit flags stored in an integer of type S.
template <typename E, typename S>
class hkFlags {
public:
    S get(S mask) const { return m_storage & mask; }

    S m_storage;
};

template <typename T>
class hkArray {
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    unsigned int m_memSizeAndRefCount;
};

class hkbCharacter;
class hkbContext;

// A behavior graph; only the node-validity switch is used here.
class hkbBehaviorGraph {
public:
    char unk000[0x1ae];
    hkBool m_checkNodeValidity;
};

// A character driven by behavior graphs; only its behavior graph is used here.
class hkbCharacter {
public:
    char unk000[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

// A node of a behavior graph that produces a pose.
class hkbGenerator : public hkReferencedObject {
public:
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    char unk010[0x78];
};

// A condition that gates a transition.
class hkbCondition : public hkReferencedObject {
public:
    virtual bool isTrue(const hkbContext& context) const;
};

class hkbTransitionEffect;
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;

// The objects a behavior update works on.
class hkbContext {
public:
    // The root behavior of the update, or the character's behavior graph when none is set.
    hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    void* m_nodeIdToInternalState;
    void* m_physicsInterface;
    char unk058[0x8];
};

// A generator that switches between child states on events and conditions.
class hkbStateMachine : public hkbGenerator {
public:
    // A time span in which a transition may be triggered or initiated.
    struct TimeInterval {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    // A transition from one state to another.
    class TransitionInfo {
    public:
        enum TransitionFlags {
            FLAG_USE_TRIGGER_INTERVAL = 0x1,
            FLAG_USE_INITIATE_INTERVAL = 0x2,
            FLAG_UNINTERRUPTIBLE_WHILE_PLAYING = 0x4,
            FLAG_UNINTERRUPTIBLE_WHILE_DELAYED = 0x8,
            FLAG_DELAY_STATE_CHANGE = 0x10,
            FLAG_DISABLED = 0x20,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 0x40,
            FLAG_DISALLOW_RANDOM_TRANSITION = 0x80,
            FLAG_DISABLE_CONDITION = 0x100,
            FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 0x200,
            FLAG_IS_GLOBAL_WILDCARD = 0x400,
            FLAG_IS_LOCAL_WILDCARD = 0x800,
            FLAG_FROM_NESTED_STATE_ID_IS_VALID = 0x1000,
            FLAG_TO_NESTED_STATE_ID_IS_VALID = 0x2000,
            FLAG_ABUT_AT_END_OF_FROM_GENERATOR = 0x4000,
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        short m_priority;
        hkFlags<TransitionFlags, short> m_flags;
    };

    // One state of the machine; only the members used here are named.
    class StateInfo {
    public:
        char unk000[0x58];
        hkbGenerator* m_generator;
        char unk060[0x10];
        hkBool m_enable;
    };

    int getStateIndex(int stateId) const;

private:
    bool shouldTransition(const hkbStateMachine* currentNestedStateMachine, TransitionInfo& t, int eventId, int toStateId,
                          bool ignoreEvents, bool ignoreToState, bool fromAnyState, bool isInTriggerInterval,
                          const hkbContext& context);

    char m_eventToSendWhenStateOrTransitionChanges[0x18];
    void* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    signed char m_startStateMode;
    signed char m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    void* m_wildcardTransitions;
    void* m_stateIdToIndexMap;
    char m_activeTransitions[0x10];
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    char m_delayedTransitions[0x10];
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    unsigned short m_sCurrentStateIndexAndEntered;
};

// Whether transition t may be taken now for eventId (and toStateId), checking its flags, the target state's generator
// and the transition's condition.
// src: PC_PDB_2019 0x1418a4450
bool hkbStateMachine::shouldTransition(const hkbStateMachine* currentNestedStateMachine, TransitionInfo& t, int eventId,
                                       int toStateId, bool ignoreEvents, bool ignoreToState, bool fromAnyState,
                                       bool isInTriggerInterval, const hkbContext& context)
{
    if ((ignoreEvents || t.m_eventId == eventId ||
         (eventId != -1 &&
          ((eventId == m_returnToPreviousStateEventId && t.m_toStateId == m_previousStateId &&
            m_previousStateId != m_currentStateId && !t.m_flags.get(TransitionInfo::FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE)) ||
           (eventId == m_randomTransitionEventId && !t.m_flags.get(TransitionInfo::FLAG_DISALLOW_RANDOM_TRANSITION))))) &&
        (ignoreToState || t.m_toStateId == toStateId) &&
        (!fromAnyState ||
         (t.m_flags.get(TransitionInfo::FLAG_IS_LOCAL_WILDCARD) &&
          (m_currentStateId != t.m_toStateId ||
           t.m_flags.get(TransitionInfo::FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE)))) &&
        (!t.m_flags.get(TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) || isInTriggerInterval) &&
        !t.m_flags.get(TransitionInfo::FLAG_DISABLED) &&
        (!t.m_flags.get(TransitionInfo::FLAG_FROM_NESTED_STATE_ID_IS_VALID) ||
         (currentNestedStateMachine != 0 && t.m_fromNestedStateId == currentNestedStateMachine->m_currentStateId))) {
        hkStringPtr errorStr;

        StateInfo* toState = m_states[getStateIndex(t.m_toStateId)];
        if (!toState->m_enable)
            return false;

        if (context.getRootBehavior()->m_checkNodeValidity) {
            if (toState->m_generator == 0 || !toState->m_generator->isValid(context.m_character, errorStr))
                return false;
        }

        if (t.m_condition != 0 && !t.m_flags.get(TransitionInfo::FLAG_DISABLE_CONDITION)) {
            if (!t.m_condition->isTrue(context))
                return false;
        }

        return true;
    }

    return false;
}
}   // namespace f4m_1418a4450
