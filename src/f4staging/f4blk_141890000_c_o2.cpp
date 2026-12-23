// src/f4staging/f4blk_141890000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14189c060
namespace f4m_14189c060 {
// src: PC_PDB_2019 0x14189c060
// Minimal stand-ins for the state machine and its state records.
struct hkbStateMachineStateInfo {
    char reserved[0x68];
    int m_stateId;
};

class hkbStateMachine {
public:
    char reserved0[0xb4];
    int m_transitionToNextLowerStateEventId;
    char reserved1[8];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    char reserved2[0xb];
    hkbStateMachineStateInfo** m_states;
    int m_numStates;

private:
    bool isThereNextClosestStateId(int stateId, int eventId, int& nextClosestStateId);
};

bool hkbStateMachine::isThereNextClosestStateId(int stateId, int eventId, int& nextClosestStateId)
{
    int minStateId = m_states[0]->m_stateId;
    int maxStateId = minStateId;
    nextClosestStateId = m_currentStateId;

    const bool goToHigher = (m_transitionToNextLowerStateEventId != eventId);

    for (int i = 0; i < m_numStates; ++i)
    {
        const int candidateId = m_states[i]->m_stateId;
        if (candidateId < minStateId) minStateId = candidateId;
        if (candidateId > maxStateId) maxStateId = candidateId;

        if (goToHigher)
        {
            if (candidateId < m_currentStateId &&
                (m_currentStateId == nextClosestStateId || candidateId > nextClosestStateId))
            {
                nextClosestStateId = candidateId;
            }
        }
        else
        {
            if (candidateId > m_currentStateId &&
                (m_currentStateId == nextClosestStateId || candidateId < nextClosestStateId))
            {
                nextClosestStateId = candidateId;
            }
        }
    }

    if (m_currentStateId == nextClosestStateId)
    {
        nextClosestStateId = goToHigher ? maxStateId : minStateId;
    }

    if (m_wrapAroundStateId)
        return true;

    if (!goToHigher)
    {
        if (nextClosestStateId > m_currentStateId)
            return true;
    }
    else if (nextClosestStateId < m_currentStateId)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_14189c060

// @f4 0x14189c170
namespace f4m_14189c170 {
template <class K>
struct hkMapOperations {};

template <class K, class V, class Ops = hkMapOperations<K> >
class hkMapBase {
public:
    V getWithDefault(K key, V defaultValue) const;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T& operator[](int index) const {
        return m_data[index];
    }
};

template <class K, class V>
class hkPointerMap {
public:
    V getWithDefault(K key, V defaultValue) const {
        return reinterpret_cast<V>(m_map.getWithDefault(static_cast<uint64_t>(key), reinterpret_cast<uint64_t>(defaultValue)));
    }

    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> > m_map;
};

class hkbStateMachine;

struct hkbBehaviorGraphGlobalTransitionData {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48;
    hkPointerMap<uint16_t, hkbStateMachine*> m_stateMachineIdToTemplateMap;
};

class hkbBehaviorGraph {
public:
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8, fD0, fD8, fE0;
    hkbBehaviorGraphGlobalTransitionData* m_globalTransitionData;
};

class hkbStateMachine {
public:
    struct TransitionInfoReference {
        int16_t m_fromStateIndex;
        int16_t m_transitionIndex;
        int16_t m_stateMachineId;
    };

    struct TransitionInfo {
        uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
        uint16_t m_eventId;
        int16_t m_flags;
        uint32_t m_pad44;
    };

    struct TransitionInfoArray {
        uint64_t f00;
        uint64_t f08;
        hkArray<TransitionInfo> m_transitions;
    };

    struct StateInfo {
        uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48;
        TransitionInfoArray* m_transitions;
    };

    struct ActiveTransitionInfo {
        uint64_t f00;
        uint64_t f08;
        TransitionInfoReference m_transitionInfoReference;
        uint16_t m_pad16;
        uint64_t f18;
        uint64_t f20;
    };

    struct DelayedTransitionInfo {
        TransitionInfoReference m_delayedTransition;
        uint16_t m_pad06;
        uint64_t f08;
        uint64_t f10;
    };

    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    void* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<uint8_t> m_transitionFlags;
    hkArray<uint8_t> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;

private:
    bool canTransition(const hkbBehaviorGraph& rootBehavior) const;
};

// src: PC_PDB_2019 0x14189c170
bool hkbStateMachine::canTransition(const hkbBehaviorGraph& rootBehavior) const {
    const ActiveTransitionInfo* active =
        (m_activeTransitions.m_size > 0) ? &m_activeTransitions[m_activeTransitions.m_size - 1] : 0;
    bool canTrans = (active == 0) ||
        ((((active->m_transitionInfoReference.m_fromStateIndex == -1)
            ? &((active->m_transitionInfoReference.m_stateMachineId == -1)
                ? this
                : rootBehavior.m_globalTransitionData->m_stateMachineIdToTemplateMap.getWithDefault(
                      static_cast<uint16_t>(active->m_transitionInfoReference.m_stateMachineId), 0))
                   ->m_wildcardTransitions->m_transitions[active->m_transitionInfoReference.m_transitionIndex]
            : &m_states[active->m_transitionInfoReference.m_fromStateIndex]
                   ->m_transitions->m_transitions[active->m_transitionInfoReference.m_transitionIndex])->m_flags & 4) == 0);

    for (int i = 0; i < m_delayedTransitions.m_size; ++i) {
        const TransitionInfoReference& ref = m_delayedTransitions[i].m_delayedTransition;
        const TransitionInfo* info;
        if (ref.m_fromStateIndex == -1) {
            const hkbStateMachine* sm = (ref.m_stateMachineId == -1)
                ? this
                : rootBehavior.m_globalTransitionData->m_stateMachineIdToTemplateMap.getWithDefault(
                      static_cast<uint16_t>(ref.m_stateMachineId), 0);
            info = &sm->m_wildcardTransitions->m_transitions[ref.m_transitionIndex];
        } else {
            info = &m_states[ref.m_fromStateIndex]->m_transitions->m_transitions[ref.m_transitionIndex];
        }
        canTrans &= ((info->m_flags & 8) == 0);
    }

    return canTrans;
}
}   // namespace f4m_14189c170
