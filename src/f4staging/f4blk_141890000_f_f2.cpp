// src/f4staging/f4blk_141890000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14189f7a0
namespace f4m_14189f7a0 {
struct TransitionInfo {
    int32_t iFromEventId;
    int32_t iFromEventId2;
    float fFromTimeMin;
    float fFromTimeMax;
    int32_t iToEventId;
    int32_t iToEventId2;
    float fToTimeMin;
    float fToTimeMax;
    uint8_t ucPad20[0x22];
    uint8_t ucFlags;
    uint8_t ucPad43[5];
};

struct TransitionInfoArray {
    uint8_t ucPad00[0x10];
    TransitionInfo* pData;
    int32_t iSize;
    uint8_t ucPad1c[5];
    bool bHasTimeBounded;
};

struct ByteArray {
    uint8_t* pData;
    int32_t iSize;
    int32_t iCapacityAndFlags;
};

struct hkbStateMachine {
    uint8_t ucPad00[0x130];
    float fTimeInState;

    void FUN_14189f7a0(float afTimestep, const TransitionInfoArray* apTransitions, ByteArray& arFlags);
};

void hkbStateMachine::FUN_14189f7a0(
    float afTimestep,
    const TransitionInfoArray* apTransitions,
    ByteArray& arFlags) {
    if (apTransitions && apTransitions->bHasTimeBounded) {
        int32_t iCount = apTransitions->iSize;
        for (int32_t i = 0; i < iCount; ++i) {
            const TransitionInfo& rkInfo = apTransitions->pData[i];
            uint8_t& rucFlag = arFlags.pData[i];

            if ((rkInfo.ucFlags & 2) && rkInfo.iToEventId == -1 && rkInfo.iToEventId2 == -1) {
                if (fTimeInState + afTimestep >= rkInfo.fToTimeMin &&
                    (rkInfo.fToTimeMax <= 0.0f || fTimeInState <= rkInfo.fToTimeMax)) {
                    rucFlag |= 2;
                } else {
                    rucFlag &= ~2;
                }
            }

            if ((rkInfo.ucFlags & 1) && rkInfo.iFromEventId == -1 && rkInfo.iFromEventId2 == -1) {
                if (fTimeInState + afTimestep >= rkInfo.fFromTimeMin &&
                    (rkInfo.fFromTimeMax <= 0.0f || fTimeInState <= rkInfo.fFromTimeMax)) {
                    rucFlag |= 1;
                } else {
                    rucFlag &= ~1;
                }
            }
        }
    }
}
}   // namespace f4m_14189f7a0

// @f4 0x14189fe40
namespace f4m_14189fe40 {
class hkbGeneratorSyncInfo {
public:
    char m_syncPoints[128];
    float m_duration, m_localTime;
};
class hkbStateMachine;
class hkbTransitionEffect;
class hkbBehaviorGraph {
public:
    struct GlobalTransitionData {
        char m_transitionData[80];
        hkPointerMap<unsigned short, hkbStateMachine *> m_idToStateMachineTemplateMap;
    };
    char m_generatorData[232];
    GlobalTransitionData *m_globalTransitionData;
};
class hkbStateMachine {
public:
    struct TransitionInfo {
        char m_intervals[32];
        hkbTransitionEffect *m_transition;
        void *m_condition;
        int m_eventId, m_toStateId, m_fromNestedStateId, m_toNestedStateId;
        short m_priority, m_flags;
    };
    struct TransitionInfoArray {
        char m_referenceInfo[16];
        hkArray<TransitionInfo> m_transitions;
    };
    struct StateInfo {
        char m_bindableAndEvents[80];
        TransitionInfoArray *m_transitions;
    };
    struct TransitionInfoReference {
        short m_fromStateIndex, m_transitionIndex, m_stateMachineId;
        const TransitionInfo &get(const hkbStateMachine &machine, const hkbBehaviorGraph &graph) const {
            if (m_fromStateIndex == -1) {
                const hkbStateMachine *owner;
                if (m_stateMachineId == -1)
                    owner = &machine;
                else
                    owner = graph.m_globalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(static_cast<unsigned short>(m_stateMachineId), 0);
                return owner->m_wildcardTransitions->m_transitions[m_transitionIndex];
            }
            return machine.m_states[m_fromStateIndex]->m_transitions->m_transitions[m_transitionIndex];
        }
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
    char m_generatorState[120];
    hkbGeneratorSyncInfo *m_syncInfo;
    char m_stateConfiguration[80];
    hkArray<StateInfo *> m_states;
    TransitionInfoArray *m_wildcardTransitions;
    void *m_stateIdToIndexMap;
    hkArray<void *> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags, m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState, m_lastLocalTime;
private:
    bool isTransitionInAbutmentRange(const hkbGeneratorSyncInfo &, hkbTransitionEffect *) const;
    bool allowDelayedAbuttedTransition(const hkbBehaviorGraph &, float);
};

// src: PC_PDB_2019 0x14189fe40
bool hkbStateMachine::allowDelayedAbuttedTransition(const hkbBehaviorGraph &rootBehavior, float timestep) {
    const hkbGeneratorSyncInfo &syncInfo = *m_syncInfo;
    float localTime = syncInfo.m_localTime;
    bool looped = localTime < m_lastLocalTime;
    bool found = false;
    for (int i = 0; i < m_delayedTransitions.getSize(); ++i) {
        DelayedTransitionInfo &delayed = m_delayedTransitions[i];
        const ProspectiveTransitionInfo &transition = delayed.m_delayedTransition;
        if (!(transition.m_transitionInfoReference.get(*this, rootBehavior).m_flags & 0x4000))
            continue;
        bool allow = syncInfo.m_duration == 0;
        if (!allow) {
            bool inRange = isTransitionInAbutmentRange(syncInfo, transition.m_transitionInfoReferenceForTE.get(*this, rootBehavior).m_transition);
            allow = syncInfo.m_duration == 0 || (!delayed.m_wasInAbutRangeLastFrame && inRange) ||
                (!delayed.m_wasInAbutRangeLastFrame && looped) || (looped && inRange) || delayed.m_timeDelayed > syncInfo.m_duration;
            if (!allow) {
                delayed.m_timeDelayed += timestep;
                delayed.m_wasInAbutRangeLastFrame = inRange;
            }
        }
        if (allow) {
            if (i > 0) {
                DelayedTransitionInfo tmp = m_delayedTransitions[i];
                m_delayedTransitions[i] = m_delayedTransitions[0];
                m_delayedTransitions[0] = tmp;
            }
            found = true;
            break;
        }
    }
    m_lastLocalTime = localTime;
    return found;
}
}   // namespace f4m_14189fe40
