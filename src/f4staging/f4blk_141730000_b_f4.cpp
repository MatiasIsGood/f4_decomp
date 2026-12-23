// src/f4staging/f4blk_141730000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14173b260
#pragma push_macro("TIMER_INTERN")
#pragma push_macro("TIMER_LIST")
namespace f4m_14173b260 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const char DAT_142dba830[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *m_commandAndMonitor;
    unsigned m_time0, m_time1;
    __forceinline void setTime() throw() { m_time0 = static_cast<unsigned>(__rdtsc()); }
  };
  struct TimerBeginListCommand : public TimerCommand {
    const char *m_nameOfFirstSplit;
  };
  static __forceinline hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  __forceinline char *getEnd() throw() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() throw() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() throw() { return getEnd() < getCapacityMinus16(); }
  __forceinline void setEnd(char *ptr) throw() { m_end = ptr; }

private:
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }
#define TIMER_LIST(NAME1, NAME2) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME1; h->m_nameOfFirstSplit = NAME2; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbEventPayload;
class hkbNode;
class hkbNodeInternalStateInfo;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};

template <typename T> class hkQueue {
public:
  hkQueue() throw();
  ~hkQueue() throw();
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbEventQueue {
public:
  hkQueue<hkbEvent> m_queue;
};

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
  mutable const void *m_nodeToIndexMap;
  mutable hkbEventQueue *m_eventQueue;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_IGNORE_EVENTS = 1, FLAG_IS_GENERATOR = 1 << 1 };
  hkFlags<Flags, hkInt8> m_flags;
  bool ignoreEvents() const { return m_flags.anyIsSet(FLAG_IGNORE_EVENTS); }
  bool isGenerator() const { return m_flags.anyIsSet(FLAG_IS_GENERATOR); }
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  void *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  virtual void getChildren(int, void *);
  virtual bool isValid(const hkbCharacter *character, hkStringPtr &errorString) const;
  virtual void precompute(const hkbContext &);
  virtual void cloneNode();
  virtual void createInternalState();
  virtual void getInternalState();
  virtual void getInternalStateUser();
  virtual void setInternalState();
  virtual void setInternalStateUser();
  virtual void getActiveEvents();
  virtual void getActiveVariablesSpecial();
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbGenerator : public hkbNode {
public:
  virtual void generate();
  virtual bool canRecycleOutput() const;
  virtual void updateSync(const hkbContext &);
  virtual void setLocalTime(const hkbContext &, hkReal);
  virtual void startEcho(hkReal);
  virtual void preUpdate(const hkbContext &context, hkReal timestep);
};

class hkbModifier : public hkbNode {};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep,
                     hkbSyncVariableSetup &syncVariableSetup) throw();
};

class hkbBehaviorGraph {
public:
  virtual void update(const hkbContext &context, hkReal timestep);

private:
  void copyVariablesToMembersRoot(const hkbContext &context, bool reverse, bool onlyEnable) throw();
  void updateActiveNodes(const hkbContext &context,
                         hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> *nodeIdToInternalState) throw();
  void updateSyncOnActiveNodes(const hkbContext &context) throw();
  void computeTimestepForActiveNodes(float rootTimestep, float *nodeTimesteps) throw();
  void processEventlessGlobalTransitions(const hkbContext &context) throw();

  char m_pad[0xe0 - 8];
  hkArray<hkbNodeInfo *> *m_activeNodes;
  char m_pad2[0x1ac - 0xe8];
  hkBool m_updateActiveNodes;
  hkBool m_updateActiveNodesForEnable;
  hkBool m_checkNodeValidity;
};

// src: PC_PDB_2019 0x14173b260
void hkbBehaviorGraph::update(const hkbContext &context, hkReal timestep) {
  if (context.m_behavior) {
    return;
  }
  TIMER_LIST("LthkbBehaviorGraph::update", "StcopyVariablesToMembersRoot")
  copyVariablesToMembersRoot(context, false, true);
  if (m_updateActiveNodes) {
    TIMER_INTERN("StupdateActiveNodes1")
    updateActiveNodes(context, 0);
    TIMER_INTERN("StupdateSyncOnActiveNodes")
    updateSyncOnActiveNodes(context);
  }
  const int numActiveNodes = m_activeNodes->getSize();
  TIMER_INTERN("StcomputeTimestepForActiveNodes")
  hkReal *nodeTimesteps = hkAllocateStack<hkReal>(numActiveNodes);
  computeTimestepForActiveNodes(timestep, nodeTimesteps);
  TIMER_INTERN("StpreUpdate")
  {
  hkStringPtr errorString;
  {
    hkbEventQueue preUpdateEvents;
    for (int i = numActiveNodes - 1; i >= 0; i--) {
      hkbNodeInfo *nodeInfo = (*m_activeNodes)[i];
      if (nodeInfo->isGenerator()) {
        if (!m_checkNodeValidity || nodeInfo->m_nodeClone->isValid(context.m_character, errorString)) {
          context.m_behavior = nodeInfo->m_behavior;
          hkbEventQueue *oldEventQueue = context.m_eventQueue;
          if (nodeInfo->ignoreEvents()) {
            context.m_eventQueue = &preUpdateEvents;
          }
          static_cast<hkbGenerator *>(nodeInfo->m_nodeClone)->preUpdate(context, nodeTimesteps[i]);
          context.m_eventQueue = oldEventQueue;
        }
      }
    }
    context.m_behavior = 0;
  }
  TIMER_INTERN("StUpdateNodes")
  hkbSyncVariableSetup syncVariableSetup;
  syncVariableSetup.setRootBehavior(*this);
  syncVariableSetup.setCharacterSetup(*context.m_character->m_setup);
  hkbBehaviorGraph *currentBehavior = 0;
  for (int i = 0; i < numActiveNodes; i++) {
    hkbNodeInfo *nodeInfo = (*m_activeNodes)[i];
    const hkReal nodeTimestep = nodeTimesteps[i];
    hkbNode *node = nodeInfo->m_nodeClone;
    context.m_behavior = nodeInfo->m_behavior;
    if (nodeInfo->m_behavior != currentBehavior) {
      currentBehavior = nodeInfo->m_behavior;
      syncVariableSetup.setCurrentBehavior(*currentBehavior);
    }
    hkbEventQueue *oldEventQueue = context.m_eventQueue;
    hkbEventQueue updateEvents;
    if (nodeInfo->ignoreEvents()) {
      context.m_eventQueue = &updateEvents;
    }
    if (!(node->m_userData & 1)) {
      if (nodeInfo->isGenerator()) {
        TIMER_LIST("Ltupdate single generator", "StcopyVariablesToMembers")
        const hkBool32 hasBindings = node->copyVariablesToMembers(syncVariableSetup, *this, false);
        if (!m_checkNodeValidity || node->isValid(context.m_character, errorString)) {
          TIMER_INTERN("Stupdate")
          node->update(context, nodeTimestep);
          if (hasBindings) {
            TIMER_INTERN("StcopyVariablesToMembers OUTPUT")
            node->copyVariablesToMembers(syncVariableSetup, *this, true);
          }
        }
        TIMER_INTERN(DAT_142dba830)
      } else {
        TIMER_INTERN("TthkbModifierUtils::update")
        hkbModifierUtils::update(context, *static_cast<hkbModifier *>(node), nodeTimestep, syncVariableSetup);
        TIMER_INTERN(DAT_142c630d0)
      }
    }
    context.m_eventQueue = oldEventQueue;
  }
  context.m_behavior = 0;
  TIMER_INTERN("StprocessEventlessGlobalTransitions")
  processEventlessGlobalTransitions(context);
  if (m_updateActiveNodes) {
    TIMER_INTERN("StupdateActiveNodes2")
    updateActiveNodes(context, 0);
  }
  TIMER_INTERN("StupdateSyncOnActiveNodes2")
  updateSyncOnActiveNodes(context);
  TIMER_INTERN(DAT_142dba830)
  }
  hkDeallocateStack(nodeTimesteps, numActiveNodes);
}
}   // namespace f4m_14173b260
#pragma pop_macro("TIMER_INTERN")
#pragma pop_macro("TIMER_LIST")

// @f4 0x14173bce0
namespace f4m_14173bce0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t DAT_145b02960;
    extern char DAT_14382a4d0[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint64_t m_refCountAndSize;
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkPodArray<T>)));
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    struct Dummy;
    typedef Dummy* Iterator;

    struct Pair {
        uint64_t key;
        uint64_t val;
    };

    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int32_t m_numElems;
    int32_t m_hashMod;

    __forceinline Iterator getIterator() const {
        int32_t i = 0;
        for (; i <= m_hashMod; ++i) {
            if (m_elem[i].key != static_cast<uint64_t>(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(static_cast<intptr_t>(i));
    }

    __forceinline bool isValid(Iterator it) const {
        return static_cast<int32_t>(reinterpret_cast<intptr_t>(it)) <= m_hashMod;
    }

    __forceinline Iterator getNext(Iterator it) const {
        int32_t i = static_cast<int32_t>(reinterpret_cast<intptr_t>(it)) + 1;
        for (; i <= m_hashMod; ++i) {
            if (m_elem[i].key != static_cast<uint64_t>(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(static_cast<intptr_t>(i));
    }

    __forceinline uint64_t getValue(Iterator it) const {
        return m_elem[static_cast<int32_t>(reinterpret_cast<intptr_t>(it))].val;
    }
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbBehaviorGraph {
public:
    struct StateMachineInfo {
        uint8_t m_prefix[0x18];
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_eventToTransitionIndexMap;
        hkPodArray<int32_t>* m_eventlessTransitionIndices;
        uint64_t m_tail;
    };

    // src: PC_PDB_2019 0x14173bce0
    class GlobalTransitionData : public hkReferencedObject {
    public:
        virtual ~GlobalTransitionData();

        hkPodArray<StateMachineInfo> m_stateMachineInfos;
        hkPodArray<int32_t> m_eventlessGlobalTransitionStateMachineIndices;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_idToStateMachineTemplateMap;
    };
};

// src: PC_PDB_2019 0x14173bce0
hkbBehaviorGraph::GlobalTransitionData::~GlobalTransitionData() {
    for (int i = 0; i < m_stateMachineInfos.m_size; ++i) {
        delete m_stateMachineInfos.m_data[i].m_eventlessTransitionIndices;
        delete m_stateMachineInfos.m_data[i].m_eventToTransitionIndexMap;
    }

    for (hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >::Iterator it = m_eventToStateMachineInfoIndices.getIterator();
         m_eventToStateMachineInfoIndices.isValid(it);
         it = m_eventToStateMachineInfoIndices.getNext(it)) {
        hkPodArray<int32_t>* arr = reinterpret_cast<hkPodArray<int32_t>*>(m_eventToStateMachineInfoIndices.getValue(it));
        delete arr;
    }
}
}   // namespace f4m_14173bce0
