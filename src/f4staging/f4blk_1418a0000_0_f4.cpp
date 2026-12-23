// src/f4staging/f4blk_1418a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a0160
#pragma push_macro("s_alloc")
namespace f4m_1418a0160 {
#define s_alloc DAT_14382a4c8
extern hkError *DAT_145b03130;
extern const char DAT_142c4bb83[], DAT_142dcdc00[];
struct hkbVariableValueSet {
  char base[16];
  int *m_wordVariableValues;
};
class hkbBehaviorGraph {
public:
  char m_node[56];
  hkStringPtr m_name;
  char m_graph[208];
  hkbVariableValueSet *m_variableValueSet;
  char m_runtime[96];
  int *m_variableIdMap;
};
struct hkbCharacter {
  char m_setup[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() throw() { hkDeallocateStack(begin(), getSize()); }
};

class hkbStateMachine;
struct hkbCustomIdSelector {
  virtual ~hkbCustomIdSelector();
  virtual void firstVirtual();
  virtual const hkClass *getClassType() const;
  virtual void deleteThisReferencedObject() const;
  virtual void activate(const hkbContext &);
  virtual int select(const hkbContext &, hkbStateMachine *, int);
};
class hkbStateMachine {
public:
  struct StateInfo {
    char m_node[104];
    int m_stateId;
    float m_probability;
    hkBool m_enable;
  };
  char m_node[56];
  hkStringPtr m_name;
  char m_events[96];
  hkbCustomIdSelector *m_startStateIdSelector;
  int m_startStateId, m_returnToPreviousStateEventId, m_randomTransitionEventId,
      m_transitionToNextHigherStateEventId, m_transitionToNextLowerStateEventId;
  int m_syncVariableIndex;
  int m_currentStateId;
  hkBool m_wrapAroundStateId;
  char m_maxSimultaneousTransitions, m_startStateMode, m_selfTransitionMode;
  hkBool m_isActive;
  hkArray<StateInfo *> m_states;
  char m_stateHistory[92];
  int m_nextStartStateIndexOverride;
  int getStateIndex(int) const;

private:
  int getRandomState(const int *const, int, const hkbBehaviorGraph &);
  int getStartStateId(const hkbContext &);
};
// src: PC_PDB_2019 0x1418a0160
int hkbStateMachine::getStartStateId(const hkbContext &context) {
  int id;
  if (m_nextStartStateIndexOverride >= 0) {
    id = m_states[m_nextStartStateIndexOverride]->m_stateId;
    m_nextStartStateIndexOverride = -1;
  } else if (m_startStateMode == 3) {
    id = m_startStateIdSelector->select(context, this, -1);
    if (id == -1)
      id = m_startStateId;
  } else if (m_startStateMode == 2) {
    hkLocalBuffer<int> stateIndices(m_states.getSize());
    int count = 0;
    for (int i = 0; i < m_states.getSize(); ++i)
      if (m_states[i]->m_enable)
        stateIndices[count++] = i;
    id =
        count
            ? m_states[stateIndices[getRandomState(stateIndices.begin(), count,
                                                   *context.getRootBehavior())]]
                  ->m_stateId
            : m_states[0]->m_stateId;

  } else if (m_startStateMode && m_syncVariableIndex != -1) {
    int index = context.m_behavior->m_variableIdMap[m_syncVariableIndex];
    id = context.getRootBehavior()
             ->m_variableValueSet->m_wordVariableValues[index];
    if (getStateIndex(id) == -1)
      id = m_startStateId;
  } else
    id = m_startStateId;

  if (getStateIndex(id) == -1 || !m_states[getStateIndex(id)]->m_enable) {
    hkStringBuf errStr;
    errStr.printf(DAT_142dcdc00,
                  context.getRootBehavior()
                      ? context.getRootBehavior()->m_name.cString()
                      : DAT_142c4bb83,
                  m_name.cString());
    DAT_145b03130->message(hkError::MESSAGE_WARNING, 0xa781b89f,
                           errStr.cString(),
                           "StateMachine\\hkbStateMachine.cpp", 2748);
    id = m_states[0]->m_stateId;
    const int count = m_states.getSize();
    for (int index = 0; index < count; ++index)
      if (m_states.begin()[index]->m_enable) {
        id = m_states[index]->m_stateId;
        break;
      }
  }
  return id;
}
}   // namespace f4m_1418a0160
#pragma pop_macro("s_alloc")

// @f4 0x1418a0a30
namespace f4m_1418a0a30 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u)) {}
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_storage[0x38];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbStateMachine : public hkbGenerator
{
public:
    hkbStateMachine(hkFinishLoadedObjectFlag f);

    unsigned char m_padding88_D0[0xd0 - 0x88];
    unsigned char m_paddingD0_F0[0xf0 - 0xd0];
    hkArray<unsigned char> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<unsigned char> m_delayedTransitions;
    unsigned char m_padding130_13C[0x13c - 0x130];
    int m_nextStartStateIndexOverride;
    unsigned char m_padding140_148[0x148 - 0x140];

private:
    void finish();
};

// src: PC_PDB_2019 0x1418a0a30
hkbStateMachine::hkbStateMachine(hkFinishLoadedObjectFlag f)
    : hkbGenerator(f)
{
    if (f.m_finishing)
    {
        m_flagsByte = 8;
        m_nextStartStateIndexOverride = -1;
        finish();
    }
}
}   // namespace f4m_1418a0a30
