// src/f4staging/f4blk_141890000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14189b350
namespace f4m_14189b350 {
class hkbVariableBindingSet;
class hkbStateListener;
class hkbEventPropertyArray;
class hkbEventPayload;
class hkbStateChooser;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

protected:
    hkbBindable() : m_variableBindingSet(0), m_areBindablesCached(false), m_hasEnableChanged(false) {}

private:
    hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual ~hkbNode();

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    virtual ~hkbGenerator();

private:
    hkUint32 m_partitionInfo[10];
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[8];
};

class hkbEvent
{
private:
    int m_id;
    hkbEventPayload* m_payload;
    const hkbNode* m_sender;
};

class hkbStateMachine : public hkbGenerator
{
public:
    class TransitionInfoArray;

    class StateInfo : public hkbBindable
    {
    public:
        StateInfo(int stateId, hkbGenerator* generator, const char* name);
        virtual ~StateInfo();

        hkArray<hkbStateListener*> m_listeners;
        hkbEventPropertyArray* m_enterNotifyEvents;
        hkbEventPropertyArray* m_exitNotifyEvents;
        TransitionInfoArray* m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        hkReal m_probability;
        hkBool m_enable;
        hkBool m_hasEventlessTransitions;
    };

    void addState(int stateId, hkbGenerator* generator, const char* name);

private:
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
    hkPointerMap<hkUlong, hkUlong>* m_stateIdToIndexMap;
    // Runtime transition state follows; it is not used by addState.
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbStateMachine::StateInfo) == 0x78, "StateInfo layout");
static_assert(offsetof(hkbStateMachine::StateInfo, m_stateId) == 0x68, "StateInfo state ID offset");

__forceinline hkbStateMachine::StateInfo::StateInfo(int stateId, hkbGenerator* generator, const char* name)
    : m_enterNotifyEvents(0), m_exitNotifyEvents(0), m_transitions(0), m_generator(generator), m_name(name),
      m_stateId(stateId), m_probability(1.0f), m_enable(true), m_hasEventlessTransitions(false)
{
}

// src: PC_PDB_2019 0x14189b350
void hkbStateMachine::addState(int stateId, hkbGenerator* generator, const char* name)
{
    if (stateId == 0) {
        // Slot zero is reserved for state ID zero.
        const int index = m_states.getSize();
        if (index != 0) {
            StateInfo* firstState = m_states[0];
            m_states.pushBack(firstState);
            m_stateIdToIndexMap->insert(firstState->m_stateId, index);
        } else {
            m_states.pushBack(0);
        }
        m_states[0] = new StateInfo(stateId, generator, name);
    } else {
        const int index = m_states.getSize();
        m_states.pushBack(new StateInfo(stateId, generator, name));
        m_stateIdToIndexMap->insert(stateId, index);
    }
}
}   // namespace f4m_14189b350

// @f4 0x14189b740
namespace f4m_14189b740 {
class hkbSymbolIdMap;
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
  void requestUpdateActiveNodes(const class hkbContext &context, class hkbNode *nodeClone, bool ifThisIsTrue);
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
  char m_pad[0x28];
  hkBool m_shouldUpdateActiveNodes;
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
  char m_pad0[0xc0 - sizeof(hkbNode)];
  int m_currentStateId;
  char m_pad1[4];
  hkBool m_isActive;
  char m_pad2[0xf8 - 0xc9];
  int m_numActiveTransitions;
  char m_pad3[0x128 - 0xfc];
  int m_timeInState;
  char m_pad4[0x140 - 0x12c];
  hkBool m_stateOrTransitionChanged;

  void setState(int stateId, const hkbContext &context, bool ignoreTransitions, bool forceTransition,
                bool clearStateHistory);

private:
  bool canTransition(const hkbBehaviorGraph &rootBehavior) const;
  void findBestTransitions(const hkbBehaviorGraph &behaviorGraph, int eventId, int fromStateId, int toStateId,
                           bool ignoreEvents, bool ignoreToState, hkbSymbolIdMap *eventIdMap,
                           const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis);
  void requestTransitions(const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis, int eventId,
                          bool setClearHistory, bool clearHistoryValue, bool isGlobal);
  void endTransition(int activeTransitionIndex, const hkbContext &context, bool callRequestUpdateActiveNodes);
  void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext &context, bool isGlobal);
  void setSyncVariable(const hkbContext &context, int stateId);
};

// src: PC_PDB_2019 0x14189b740
void hkbStateMachine::setState(int stateId, const hkbContext &context, bool ignoreTransitions,
                               bool forceTransition, bool clearStateHistory) {
  hkbBehaviorGraph *rootBehavior = context.root();
  if (m_isActive && !ignoreTransitions) {
    if (canTransition(*rootBehavior)) {
      hkArray<ProspectiveTransitionInfo> ptis;
      findBestTransitions(*rootBehavior, -1, m_currentStateId, stateId, true, false, context.m_behavior->m_eventIdMap,
                          context, ptis);
      if (ptis.getSize() > 0) {
        requestTransitions(context, ptis, -1, true, clearStateHistory, false);
        return;
      }
    }
    if (!forceTransition) {
      return;
    }
  }
  endTransition(m_numActiveTransitions - 1, context, true);
  m_timeInState = 0;
  m_stateOrTransitionChanged = true;
  setStateInternal(stateId, clearStateHistory, context, false);
  setSyncVariable(context, stateId);
  rootBehavior->requestUpdateActiveNodes(context, this, true);
  const_cast<hkbContext &>(context).m_shouldUpdateActiveNodes = true;
}
}   // namespace f4m_14189b740
