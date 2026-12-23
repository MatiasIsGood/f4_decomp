// src/f4staging/f4blk_141740000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141742480
namespace f4m_141742480 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?startEchoOnSubgraphInternal@hkbBehaviorGraph@@AEAA_NMPEAVhkbNode@@AEAV?$hkArray@PEAUhkbNodeInfo@@UhkContainerHeapAllocator@@@@_N@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/BehaviorGraph/hkbBehaviorGraph.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1> class hkStringMap;
class hkBitField;
class hkClass;
struct hkJob;
class hkPseudoRandomGenerator;
struct hkStringMapOperations;
class hkaBone;
class hkaFootPlacementIkSolver;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbCustomIdSelector;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
struct hkbRoleAttribute;
class hkbSharedEventQueue;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbTransitionEffect;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
enum hkJobSpuType {};
enum hkJobType {};
enum hkbNodeType {};
class hkbGeneratorPartitionInfo
{
public:
	unsigned int m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
	virtual void hkbNodePad7();
	virtual void hkbNodePad8();
	virtual void hkbNodePad9();
	virtual void hkbNodePad10();
	virtual void hkbNodePad11();
	virtual void hkbNodePad12();
	virtual void hkbNodePad13();
	virtual void hkbNodePad14();
	virtual void hkbNodePad15();
	virtual void hkbNodePad16();
	virtual void hkbNodePad17();
	virtual void hkbNodePad18();
	virtual void hkbNodePad19();
	virtual void hkbNodePad20();
	virtual void hkbNodePad21();
	virtual void hkbNodePad22();
	virtual void hkbNodePad23();
	virtual void hkbNodePad24();
	virtual void hkbNodePad25();
	virtual void hkbNodePad26();
	virtual void hkbNodePad27();
	virtual void hkbNodePad28();
	virtual void hkbNodePad29();
	virtual void startEcho(float echoDuration);
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbBehaviorGraph : public hkbGenerator
{
public:
	class GenerateWorkingData;
	class GlobalTransitionData;
	struct StateMachineInfo;
	enum VariableMode {};
private:
	bool startEchoOnSubgraphInternal(float echoDuration, hkbNode * nodeClone, hkArray<hkbNodeInfo *,hkContainerHeapAllocator> & touched, bool abStateMachinesOnly);
public:
	hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;
	hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;
	hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
	hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;
	hkPseudoRandomGenerator* m_pseudoRandomGenerator;
	hkRefPtr<hkbGenerator> m_rootGenerator;
	hkRefPtr<hkbBehaviorGraphData> m_data;
	hkRefPtr<hkbBehaviorGraph> m_template;
	hkbGenerator* m_rootGeneratorClone;
	hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;
	hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;
	hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
	hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
	hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
	hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
	hkbVariableValueSet* m_variableValueSet;
	hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
	hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;
	hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;
	hkbNodePartitionInfo* m_nodePartitionInfo;
	int m_numIntermediateOutputs;
	hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;
	hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;
	hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
	unsigned short m_nextUniqueId;
	hkBool m_isActive;
	hkBool m_isLinked;
	hkBool m_updateActiveNodes;
	hkBool m_updateActiveNodesForEnable;
	hkBool m_checkNodeValidity;
	hkBool m_stateOrTransitionChanged;
};
struct hkbNodeInfo
{
	enum Flags {};
	hkbNode* m_nodeTemplate;
	hkbNode* m_nodeClone;
	hkbBehaviorGraph* m_behavior;
	hkbNode* m_rootwardmostParentClone;
	hkbNode* m_parentClone;
	hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;
	short m_index;
	unsigned char m_numParents;
	unsigned char m_countParents;
	hkFlags<hkbNodeInfo::Flags,signed char> m_flags;
};
struct hkbNodeChildInfo
{
	hkbNode* m_node;
	hkbNode* m_nodeClone;
	hkBool m_ignoreEvents;
	hkBool m_reset;
	hkBool m_syncToParent;
	hkBool m_stopped;
};
class hkbEventBase
{
public:
	int m_id;
	hkbEventPayload* m_payload;
};
class hkbEvent : public hkbEventBase
{
public:
	hkbNode* m_sender;
};
class hkbStateMachine : public hkbGenerator
{
public:
	struct ActiveTransitionInfo;
	struct DelayedTransitionInfo;
	class EventPropertyArray;
	struct ProspectiveTransitionInfo;
	class StateInfo;
	class TransitionInfo;
	class TransitionInfoArray;
	struct TransitionInfoReference;
	enum StartStateMode {};
	enum StateMachineSelfTransitionMode {};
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
	hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;
	hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;
	hkBool m_isActive;
	hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;
	hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;
	hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;
	hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;
	hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;
	hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;
	hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;
	float m_timeInState;
	float m_lastLocalTime;
	int m_previousStateId;
	int m_nextStartStateIndexOverride;
	hkBool m_stateOrTransitionChanged;
	hkBool m_echoNextUpdate;
	hkBool m_hasEventlessWildcardTransitions;
	unsigned short m_sCurrentStateIndexAndEntered;
};
bool hkbBehaviorGraph::startEchoOnSubgraphInternal(float echoDuration, hkbNode * nodeClone, hkArray<hkbNodeInfo *,hkContainerHeapAllocator> & touched, bool abStateMachinesOnly)
{
    bool anyStateMachine = false;
    hkbNodeInfo* nodeInfo = nodeClone->m_nodeInfo;
    if (hkBool(nodeInfo->m_flags.get() & 2) && !hkBool(nodeInfo->m_flags.get() & 0x20))
    {
        nodeInfo->m_flags.orWith(0x20);
        touched.pushBack(nodeInfo);
        bool shouldEcho = !abStateMachinesOnly;
        bool isStateMachine = nodeClone->m_type == (hkbNodeType)8;
        if (!shouldEcho && isStateMachine)
        {
            shouldEcho = ((hkbStateMachine*)nodeClone)->m_startStateMode != (hkbStateMachine::StartStateMode)2;
        }
        if (shouldEcho)
        {
            nodeClone->startEcho(echoDuration);
            anyStateMachine = isStateMachine;
        }
        const int n = nodeInfo->m_activeChildren.getSize();
        for (int i = 0; i < n; i++)
        {
            if (startEchoOnSubgraphInternal(echoDuration, nodeInfo->m_activeChildren[i].m_nodeClone, touched, abStateMachinesOnly) || anyStateMachine)
            {
                anyStateMachine = true;
            }
        }
    }
    return anyStateMachine;
}
}   // namespace f4m_141742480

// @f4 0x1417425d0
namespace f4m_1417425d0 {
class hkbNode;
struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    class hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents;
    hkUint8 m_countParents;
    enum Flags { FLAG_NONE = 0, FLAG_IS_GENERATOR = 1 << 1, FLAG_TOUCHED = 1 << 5 };
    hkFlags<Flags, hkInt8> m_flags;
    bool isGenerator() const { return m_flags.anyIsSet(FLAG_IS_GENERATOR); }
    bool touched() const { return m_flags.anyIsSet(FLAG_TOUCHED); }
    void setTouched() { m_flags.orWith(FLAG_TOUCHED); }
};

class hkbBindable : public hkReferencedObject {
    class hkbVariableBindingSet *m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo *m_nodeInfo;
};

class hkbBehaviorGraph {
public:
    void setNodeTouchedInternal(hkbNode *nodeClone, hkArray<hkbNodeInfo *> &touchedNodeInfos);
};

// src: PC_PDB_2019 0x1417425d0
void hkbBehaviorGraph::setNodeTouchedInternal(hkbNode *nodeClone, hkArray<hkbNodeInfo *> &touchedNodeInfos) {
    hkbNodeInfo *nodeInfo = nodeClone->m_nodeInfo;
    if (nodeInfo->isGenerator() && !nodeInfo->touched()) {
        nodeInfo->setTouched();
        touchedNodeInfos.pushBack(nodeInfo);
        const int numChildren = nodeInfo->m_activeChildren.getSize();
        for (int i = 0; i < numChildren; ++i) {
            setNodeTouchedInternal(nodeInfo->m_activeChildren[i].m_nodeClone, touchedNodeInfos);
        }
    }
}
}   // namespace f4m_1417425d0

// @f4 0x1417426a0
namespace f4m_1417426a0 {
extern void FUN_141742ad0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1418d1690(uint64_t, uint64_t);
extern void FUN_1418d16d0(uint64_t, uint64_t);
extern void FUN_1418d1730(uint64_t, uint64_t);

void FUN_1417426a0(int64_t argument1,int64_t *argument2,uint64_t argument3)
{
  int64_t value1;
  uint8_t buffer58 [80];

  argument2[2] = argument1;
  FUN_1418d1730((uint64_t)(buffer58), (uint64_t)(*(uint64_t *)(*argument2 + 0x78)));
  value1 = argument2[1];
  if (value1 == 0) {
    value1 = *(int64_t *)(*argument2 + 0x80);
  }
  FUN_1418d1690((uint64_t)(buffer58), (uint64_t)(value1));
  FUN_1418d16d0((uint64_t)(buffer58), (uint64_t)(argument2[2]));
  argument2[7] = (int64_t)buffer58;
  FUN_141742ad0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0));
  argument2[7] = 0;
  argument2[2] = 0;
  return;
}
}   // namespace f4m_1417426a0

// @f4 0x141742740
namespace f4m_141742740 {
extern void FUN_141742cf0(uint64_t, uint64_t, uint64_t);
extern void FUN_1418d1690(uint64_t, uint64_t);
extern void FUN_1418d16d0(uint64_t, uint64_t);
extern void FUN_1418d1730(uint64_t, uint64_t);

void FUN_141742740(int64_t argument1,int64_t *argument2,uint64_t argument3)
{
  int64_t value1;
  uint8_t buffer58 [80];

  argument2[2] = argument1;
  FUN_1418d1730((uint64_t)(buffer58), (uint64_t)(*(uint64_t *)(*argument2 + 0x78)));
  value1 = argument2[1];
  if (value1 == 0) {
    value1 = *(int64_t *)(*argument2 + 0x80);
  }
  FUN_1418d1690((uint64_t)(buffer58), (uint64_t)(value1));
  FUN_1418d16d0((uint64_t)(buffer58), (uint64_t)(argument2[2]));
  argument2[7] = (int64_t)buffer58;
  FUN_141742cf0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  argument2[7] = 0;
  argument2[2] = 0;
  return;
}
}   // namespace f4m_141742740

// @f4 0x141742cf0
namespace f4m_141742cf0 {
struct Allocator {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void BlockFree(void*, int);
    virtual void Reserved3();
    virtual void BufFree(void*, int);
};
extern Allocator DAT_14382a4d0;
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void FUN_1414d7200(Allocator&, void*, int);
struct Router { char arenas[0x58]; Allocator* heap; };
template<class T> struct Array {
    T* data;
    int size, capacityAndFlags;
    void Append(const T& value) {
        if (size == (capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(DAT_14382a4d0, this, sizeof(T));
        data[size++] = value;
    }
    int Find(const T& value) {
        for (int i = 0; i < size; ++i) if (data[i] == value) return i;
        return -1;
    }
    static void Copy(T* dst, const T* src, int count) { for (int i = 0; i < count; ++i) dst[i] = src[i]; }
    void RemoveAt(int index) {
        if (--size != index) Copy(data + index, data + size, 1);
    }
    void ClearAndDeallocate(Allocator& allocator) {
        size = 0;
        if (capacityAndFlags >= 0) allocator.BufFree(data, (capacityAndFlags & 0x3fffffff)*sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};
struct Node;
struct Graph;
struct ErrorString {
    const char* text;
    void FUN_1414b0100();
    void FUN_1414b01c0();
};
struct Child { Node* nodeTemplate; Node* clone; void* edge; };
struct NodeInfo {
    Node* nodeTemplate;
    char activationData[0x20];
    Array<Child> children;
    short activeIndex;
    unsigned char referenceCount;
};
struct Setup { void FUN_1418d16d0(Graph*); };
struct Character { char state[0x80]; Graph* behavior; };
struct Context {
    Character* character;
    Graph* rootBehavior;
    Graph* currentBehavior;
    void* nodeIndexMap;
    void* eventQueue;
    void* sharedEvents;
    void* outputListener;
    Setup* setup;
    void SetBehavior(Graph* graph) { currentBehavior = graph; setup->FUN_1418d16d0(graph); }
    Graph* GetRoot() const { return rootBehavior ? rootBehavior : character->behavior; }
};
struct Node {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void DeleteThis();
    virtual void Reserved4();
    virtual int Synchronize(Setup*,Graph*,bool) = 0;
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Deactivate(Context&) = 0;
    virtual void Reserved11();
    virtual void Reserved12();
    virtual bool IsValid(Character*, ErrorString&) = 0;
    union { volatile long countAndFlags; struct { unsigned short refCount, memFlags; }; };
    char bindableData[0x24];
    uint64_t userData;
    const char* name;
    uint16_t id;
    uint8_t cloneState, type;
    NodeInfo* info;
    bool IsState() const { return (uint8_t)(type - 0x30) <= 0xf; }
    void Release() {
        if (memFlags) {
            long previous, replacement;
            do {
                previous = countAndFlags;
                replacement = (previous & ~0xffff) | ((previous - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&countAndFlags, replacement, previous) != previous);
            if ((unsigned short)replacement == 0) DeleteThis();
        }
    }
};
struct Result { int value; Result(const Result& other) : value(other.value) {} };
struct Map { Result FUN_1416dcbc0(Node*); };
struct Graph : Node {
    char generatorData[0x40];
    Array<uint16_t> uniqueIds;
    Map* idToStateMachineTemplateMap;
    Array<int> mirroredExternalIdMap;
    void* pseudoRandomGenerator;
    Node* rootGenerator;
    void* behaviorData;
    Graph* behaviorTemplate;
    Node* rootGeneratorClone;
    Array<NodeInfo*>* activeNodes;
    void* globalTransitionData;
    void* eventIdMap;
    void* attributeIdMap;
    void* variableIdMap;
    void* characterPropertyIdMap;
    void* variableValueSet;
    Map* templateMap;
    Map* listenerMap;
    Array<Node*> recentlyCreated;
    void* nodePartitionInfo;
    int numIntermediateOutputs;
    Array<short> intermediateOutputSizes;
    Array<void*> jobs;
    Array<void*> partitionMemory;
    Array<int> rootVariableIds;
    Array<int> rootCharacterPropertyIds;
    Array<int> rootAttributeIds;
    uint16_t nextUniqueId;
    bool isActive, isLinked, updateActiveNodes, updateActiveNodesForEnable;
    bool checkValidity;
    void FUN_141742cf0(Context& context, Node* node);
};
void Graph::FUN_141742cf0(Context& context, Node* node) {
    NodeInfo* info = node->info;
    if (--info->referenceCount) return;
    ErrorString error;
    error.FUN_1414b0100();
    if (!checkValidity || node->IsValid(context.character, error)) {
        Graph* previousBehavior = context.currentBehavior;
        if (node->type == 1) context.SetBehavior(static_cast<Graph*>(node));
        for (int i = 0, count = info->children.size; i < count; ++i)
            FUN_141742cf0(context, info->children.data[i].clone);
        context.SetBehavior(previousBehavior);
        int synchronized = node->Synchronize(context.setup, context.GetRoot(), false);
        node->Deactivate(context);
        if (synchronized) node->Synchronize(context.setup, context.GetRoot(), true);
    }
    if (info->activeIndex >= 0) activeNodes->data[info->activeIndex] = 0;
    if (node->IsState()) {
        uint16_t id = node->id;
        uniqueIds.Append(id);
    }
    if (templateMap) {
        templateMap->FUN_1416dcbc0(info->nodeTemplate);
        int index = recentlyCreated.Find(node);
        if (index != -1) recentlyCreated.RemoveAt(index);
        NodeInfo* old = node->info;
        if (old) {
            old->children.ClearAndDeallocate(DAT_14382a4d0);
            Router* router = static_cast<Router*>(TlsGetValue(DAT_145b02960));
            router->heap->BlockFree(old, 0x40);
        }
        node->info = 0;
        node->Release();
    } else {
        NodeInfo* old = node->info;
        if (old) {
            old->children.ClearAndDeallocate(DAT_14382a4d0);
            Router* router = static_cast<Router*>(TlsGetValue(DAT_145b02960));
            router->heap->BlockFree(old, 0x40);
        }
        node->info = 0;
        if (node->IsState()) node->Release();
    }
    error.FUN_1414b01c0();
}
}   // namespace f4m_141742cf0
