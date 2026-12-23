// src/f4staging/f4blk_141890000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141898ab0
namespace f4m_141898ab0 {
struct Visitor_141898ab0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg);
};

struct VisitorVtable_141898ab0 {
    void (*accept)(void* self, void* arg);
};

struct VisitorArg_141898ab0 {
    VisitorVtable_141898ab0* vtable;
};

struct Child_141898ab0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void accept(VisitorArg_141898ab0* visitor);
};

struct Container_141898ab0 {
    uint8_t unk000[0xd0];
    Child_141898ab0** children;
    int childCount;
};

void FUN_141898ab0(Container_141898ab0* container, VisitorArg_141898ab0* visitor)
{
    visitor->vtable->accept(visitor, container);

    int count = container->childCount;
    for (int i = 0; i < count; ++i) {
        Child_141898ab0* child = container->children[i];
        child->accept(visitor);
    }
}
}   // namespace f4m_141898ab0

// @f4 0x141898b30
namespace f4m_141898b30 {
class hkbContext;
class hkbStateMachine;
class StateMachineListener {
public:
  virtual ~StateMachineListener();
  virtual void activate(const hkbContext &, hkbStateMachine *);
};
extern StateMachineListener *DAT_145b06790;
class hkbStateMachine {
public:
  struct TransitionInfo;
  struct TransitionInfoArray : hkReferencedObject {
    hkArray<TransitionInfo> m_transitions;
    bool hasEventlessTransitions() const;
  };
  struct StateInfo {
    char m_bindingAndEventState[80];
    hkRefPtr<TransitionInfoArray> m_transitions;
    void *m_generator;
    hkStringPtr m_name;
    int m_stateId;
    float m_probability;
    hkBool m_enable, m_hasEventlessTransitions;
  };
  virtual void activate(const hkbContext &context);
  char m_bindableState[40];
  hkUlong m_userData;
  char m_generatorAndSettings[144];
  hkBool m_isActive;
  hkArray<StateInfo *> m_states;
  TransitionInfoArray *m_wildcardTransitions;
  void *m_stateIdToIndexMap;
  hkArray<void *> m_activeTransitions;
  hkArray<hkUint8> m_transitionFlags, m_wildcardTransitionFlags;
  hkArray<void *> m_delayedTransitions;
  float m_timeInState, m_lastLocalTime;
  int m_previousStateId, m_nextStartStateIndexOverride;
  hkBool m_stateOrTransitionChanged, m_echoNextUpdate,
      m_hasEventlessWildcardTransitions;

private:
  int getStartStateId(const hkbContext &);
  void setStateInternal(int, bool, const hkbContext &, bool);
  void setSyncVariable(const hkbContext &, int);
};
// src: PC_PDB_2019 0x141898b30
void hkbStateMachine::activate(const hkbContext &context) {
  if (m_isActive)
    return;
  if (m_userData && DAT_145b06790)
    DAT_145b06790->activate(context, this);
  if (m_wildcardTransitions) {
    int count = m_wildcardTransitions->m_transitions.getSize();
    m_wildcardTransitionFlags.reserveExactly(count);
    m_wildcardTransitionFlags.setSize(count);
    m_hasEventlessWildcardTransitions =
        m_wildcardTransitions->hasEventlessTransitions();
  }
  int maximum = 0;
  const int numStates = m_states.getSize();
  for (int i = 0; i < numStates; ++i) {
    StateInfo *state = m_states[i];
    TransitionInfoArray *transitions = state->m_transitions.val();
    int count = !transitions ? 0 : transitions->m_transitions.getSize();
    maximum = hkMath::max2(maximum, count);
    state->m_hasEventlessTransitions =
        count > 0 ? transitions->hasEventlessTransitions() : false;
  }
  if (maximum > 0) {
    m_transitionFlags.reserveExactly(maximum);
    m_transitionFlags.setSize(maximum, 0);
  }
  int stateId = getStartStateId(context);
  setStateInternal(stateId, true, context, false);
  setSyncVariable(context, stateId);
  m_isActive = true;
  m_echoNextUpdate = false;
}
}   // namespace f4m_141898b30
