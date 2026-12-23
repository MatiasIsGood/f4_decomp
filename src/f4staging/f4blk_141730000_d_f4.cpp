// src/f4staging/f4blk_141730000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14173d510
namespace f4m_14173d510 {
class hkbNode;
class hkbGenerator;

struct hkbNodeInfo
{
    char m_pad[0x3c];
    unsigned char m_flags;
    __forceinline void clearTouched() { m_flags &= 0xdf; }
};

template <class T>
struct hkLocalArray : hkArray<T>
{
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity)
        {
            this->m_data = hkAllocateStack<T>(capacity);
        }
        else
        {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph
{
public:
    bool startEchoOnSubgraph(float echoDuration, hkbGenerator* generatorTemplate);
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const throw();

private:
    bool startEchoOnSubgraphInternal(float echoDuration, hkbNode* nodeClone, hkArray<hkbNodeInfo*>& touched, bool abStateMachinesOnly) throw();
    char m_pad[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x14173d510
bool hkbBehaviorGraph::startEchoOnSubgraph(float echoDuration, hkbGenerator* generatorTemplate)
{
    hkLocalArray<hkbNodeInfo*> touched(m_activeNodes->getSize());
    bool result = startEchoOnSubgraphInternal(echoDuration, getNodeClone(reinterpret_cast<hkbNode*>(generatorTemplate)), touched, false);
    const int count = touched.getSize();
    for (long long i = 0; i < count; i++)
    {
        touched.begin()[i]->clearTouched();
    }
    return result;
}
}   // namespace f4m_14173d510

// @f4 0x14173d6b0
namespace f4m_14173d6b0 {
struct hkbNodeInfo
{
    enum { TOUCHED = 0x20 };
    char reserved[0x3c];
    unsigned char m_flags;
};

// A stack-backed array which can grow into heap storage.
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_initialData = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    ~hkLocalArray()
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

class hkbNode {};
class hkbGenerator : public hkbNode {};

class hkbBehaviorGraph
{
public:
    bool startEchoOnSubStateMachines(float echoDuration, hkbGenerator* rootGenerator, hkbGenerator* excludedGenerator);
    hkbNode* getNodeClone(hkbNode* node) const;

private:
    void setNodeTouchedInternal(hkbNode* node, hkArray<hkbNodeInfo*>& touchedNodes);
    bool startEchoOnSubgraphInternal(float echoDuration, hkbNode* root, hkArray<hkbNodeInfo*>& touchedNodes,
                                     bool stateMachinesOnly);

    char reserved[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x14173d6b0
bool hkbBehaviorGraph::startEchoOnSubStateMachines(float echoDuration, hkbGenerator* rootGenerator,
                                                   hkbGenerator* excludedGenerator)
{
    hkLocalArray<hkbNodeInfo*> touchedNodes(m_activeNodes->getSize());
    hkbNode* excludedClone = getNodeClone(excludedGenerator);
    if (excludedClone) {
        setNodeTouchedInternal(excludedClone, touchedNodes);
    }
    const bool started = startEchoOnSubgraphInternal(echoDuration, getNodeClone(rootGenerator), touchedNodes, true);
    const hkLong numTouchedNodes = touchedNodes.getSize();
    for (hkLong i = 0; i < numTouchedNodes; ++i) {
        touchedNodes.begin()[i]->m_flags &= ~hkbNodeInfo::TOUCHED;
    }
    return started;
}
}   // namespace f4m_14173d6b0

// @f4 0x14173da20
namespace f4m_14173da20 {
class hkbBehaviorGraphData;
class hkbContext;
class hkbGeneratorSyncInfo;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkPseudoRandomGenerator;
struct hkbNodeInfo;

class hkbStateListener : public hkReferencedObject
{
public:
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& stateMachine);
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& stateMachine);
    virtual void onExitImplementation(const hkbContext& context, hkbStateMachine& stateMachine);
    virtual hkbStateListener* clone();
};

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbStateListener* getOrCreateStateListenerClone(hkbStateListener* stateListenerTemplate);

private:
    class GlobalTransitionData;
    typedef hkPointerMap<hkbStateListener*, hkbStateListener*> StateListenerCloneMap;

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkInt16, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    hkPointerMap<hkbNode*, hkbNode*>* m_nodeTemplateToCloneMap;
    StateListenerCloneMap* m_stateListenerTemplateToCloneMap;
};

// src: Shared symbol registry
hkbStateListener* hkbBehaviorGraph::getOrCreateStateListenerClone(hkbStateListener* stateListenerTemplate)
{
    hkbStateListener* clone = m_stateListenerTemplateToCloneMap
                                  ? m_stateListenerTemplateToCloneMap->getWithDefault(stateListenerTemplate, nullptr)
                                  : nullptr;
    if (!clone) {
        clone = stateListenerTemplate->clone();
        if (!clone) {
            return nullptr;
        }
        if (!m_stateListenerTemplateToCloneMap) {
            m_stateListenerTemplateToCloneMap = new StateListenerCloneMap;
        }
        m_stateListenerTemplateToCloneMap->insert(stateListenerTemplate, clone);
    }
    clone->addReference();
    return clone;
}
}   // namespace f4m_14173da20

// @f4 0x14173dc10
namespace f4m_14173dc10 {
class hkbNode;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class K, class V, class Allocator>
class hkPointerMap;

// src: Havok (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0100
    hkStringPtr();
    // src: PC_PDB_2019 0x1414b01c0
    ~hkStringPtr();

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
class hkbContext {
public:
    hkbCharacter* m_character;  // src: Havok
    uint64_t unk08;
    mutable hkbBehaviorGraph* m_behavior;  // src: Havok
};

// src: Havok (class name)
class hkbNode {
public:
    virtual ~hkbNode();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    // src: PC_PDB_2019 0x1418bb680
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};

// src: Havok (class name)
class hkbStateMachine : public hkbNode {
public:
    // src: PC_PDB_2019 0x14170e8c0
    void setState(int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition);
};

// src: Havok (class name)
class hkbBehaviorGraph {
public:
    virtual ~hkbBehaviorGraph();

    // src: PC_PDB_2019 0x14173d880
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    void setStateOfStateMachine(hkbBehaviorGraph* rootBehavior, hkbStateMachine* stateMachine, int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition);

private:
    void updateActiveNodes(const hkbContext& context, hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>* internalStateInfoMap);
    void updateSyncOnActiveNodes(const hkbContext& context);

public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint32_t unk1a8;
    bool m_isActive;  // src: reasoned name
    uint8_t unk1ad;
    bool m_isLinked;  // src: reasoned name
};

// src: PC_PDB_2019 0x14173dc10
void hkbBehaviorGraph::setStateOfStateMachine(hkbBehaviorGraph* rootBehavior, hkbStateMachine* stateMachine, int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition)
{
    context.m_behavior = rootBehavior;

    hkbStateMachine* stateMachineClone = static_cast<hkbStateMachine*>(getNodeClone(stateMachine));

    hkStringPtr errorString;
    if (!m_isLinked || stateMachineClone->isValid(context.m_character, errorString)) {
        stateMachineClone->setState(stateId, context, resetLocalTime, ignoreTransitionDelays, forceTransition);
    }

    context.m_behavior = 0;

    if (m_isActive) {
        updateActiveNodes(context, 0);
        updateSyncOnActiveNodes(context);
    }

    context.m_behavior = 0;
}
}   // namespace f4m_14173dc10

// @f4 0x14173dce0
namespace f4m_14173dce0 {
class hkbVariableBindingSet;
class hkbGeneratorSyncInfo;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbStateMachine;
class hkbBehaviorGraphData;
struct hkbNodeInfo;

class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        ~GlobalTransitionData();

    private:
        struct StateMachineInfo
        {
            hkbStateMachine* m_stateMachine;
            hkbGenerator* m_behaviorReference;
            hkArray<hkInt16>* m_wildcardTransitionIndices;
            hkPointerMap<int, hkInt16>* m_eventToTransitionIndex;
            hkArray<int>* m_childStateMachineIndices;
            int m_parentStateMachineIndex;
            int m_parentStateIndex;
        };

        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkArray<int> m_stateMachinesWithWildcardTransitions;
        hkPointerMap<hkbGenerator*, int> m_stateMachineToIndex;
        hkPointerMap<int, hkArray<int>*> m_eventToStateMachineIndices;
        hkPointerMap<hkbGenerator*, int> m_generatorToStateMachineIndex;
    };

    void initializeGlobalTransitionData();

private:
    int collectStateMachinesRootFirstInternal(hkbGenerator* generator, hkbBehaviorGraph* behaviorReference,
        int parentStateMachineIndex, int parentStateIndex, hkPointerMap<hkbGenerator*, int>& visited,
        bool& hasNestedTransitions, hkPointerMap<hkbGenerator*, int>& generatorToStateMachineIndex,
        bool collectGlobalTransitions);

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkUint16, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    class hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
};

static_assert(sizeof(hkbBehaviorGraph::GlobalTransitionData) == 0x60, "Global transition data size");

// src: PDB 1.10.155
void hkbBehaviorGraph::initializeGlobalTransitionData()
{
    hkPointerMap<hkbGenerator*, int> visited;
    hkPointerMap<hkbGenerator*, int> generatorToStateMachineIndex;

    if (!m_globalTransitionData)
        m_globalTransitionData.setAndDontIncrementRefCount(new GlobalTransitionData);

    bool hasNestedTransitions = false;

    collectStateMachinesRootFirstInternal(m_rootGenerator, 0, -1, 0, visited, hasNestedTransitions,
        generatorToStateMachineIndex, true);
}
}   // namespace f4m_14173dce0
