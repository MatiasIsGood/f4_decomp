// src/f4staging/f4blk_141730000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x14173e010
namespace f4m_14173e010 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t DAT_145b02960;
    extern char DAT_14382a4d0[];
    extern void* DAT_145b03130;
}

class hkBool {
public:
    char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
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

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000)) {}

    __forceinline int32_t getSize() const { return m_size; }
    __forceinline int32_t getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }

    __forceinline void _pushBack(hkMemoryAllocator& a, const T& e) {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(a, this, static_cast<int>(sizeof(T)));
        }
        ::new (&m_data[m_size]) T(e);
        m_size++;
    }
};

template <class T>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() {}
    __forceinline void pushBack(const T& e) {
        hkArrayBase<T>::_pushBack(hkContainerHeapAllocator::get(), e);
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& s);
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_refCountAndSize(static_cast<long>(0xFFFF0001u)) {}

    static __forceinline void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().m_heap->blockAlloc(static_cast<int>(nbytes));
    }

    __forceinline void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
        }
    }

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(T* e) {
        if (e) {
            e->addReference();
        }
        m_pntr = e;
    }
    __forceinline hkRefPtr(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }
    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
    }

    __forceinline T* val() const { return m_pntr; }
    __forceinline T* operator->() const { return m_pntr; }
    __forceinline T& operator*() const { return *m_pntr; }

    __forceinline void setAndDontIncrementRefCount(T* e) {
        if (m_pntr && m_pntr != e) {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }
};

class hkError : public hkReferencedObject {
public:
    virtual void vfn20();
    virtual void setEnabled(int id, hkBool enabled);
    virtual hkBool isEnabled(int id);

    static __forceinline hkError& getInstance() {
        return *reinterpret_cast<hkError*>(DAT_145b03130);
    }
};

struct hkScopedErrorDisable {
    int m_id;
    hkBool m_wasEnabled;

    __forceinline hkScopedErrorDisable(int id) : m_id(id) {
        hkError& err = hkError::getInstance();
        m_wasEnabled = err.isEnabled(id);
        err.setEnabled(id, false);
    }

    __forceinline ~hkScopedErrorDisable() {
        hkError::getInstance().setEnabled(m_id, m_wasEnabled);
    }
};

class hkbGeneratorSyncInfo {
public:
    uint8_t unk00[0xa8];
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
    hkbGeneratorSyncInfo m_syncInfo;
    hkbReferencedGeneratorSyncInfo(const hkbGeneratorSyncInfo& syncInfo);
};

class hkbNodeInternalStateInfo : public hkReferencedObject {
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
    hkStringPtr m_name;
    hkRefPtr<hkReferencedObject> m_internalState;
    uint16_t m_nodeId;
    hkBool m_hasActivateBeenCalled;
    hkBool m_isModifierEnabled;

    __forceinline hkbNodeInternalStateInfo() {}
};

struct hkbVariableValue {
    int32_t m_value;
};

struct hkVector4f {
    float v[4];
};

struct hkRefVariant {
    void* m_pntr;
};

class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;

    __forceinline hkbVariableValueSet() {}
    void operator=(const hkbVariableValueSet& other);
};

class hkbBehaviorGraphInternalState : public hkReferencedObject {
public:
    hkArray<hkRefPtr<hkbNodeInternalStateInfo> > m_nodeInternalStateInfos;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

class hkbBehaviorGraph;

class hkbBindable : public hkReferencedObject {
public:
    uint8_t unk10[0x20];
};

class hkbNode : public hkbBindable {
public:
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void vfn60();
    virtual void vfn68();
    virtual void vfn70();
    virtual void vfn78();
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject* internalState) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject* internalState);

    uint64_t m_userData;
    hkStringPtr m_name;
    uint16_t m_id;
    int8_t m_cloneState;
    uint8_t m_type;
    void* m_nodeInfo;
};

class hkbGenerator : public hkbNode {
public:
    uint8_t m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t unk80[8];

    __forceinline const hkbGeneratorSyncInfo& getSyncInfo() const {
        return *m_syncInfo;
    }
};

struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<void*> m_activeChildren;
    int16_t m_index;
    uint8_t m_numParents;
    uint8_t m_countParents;
    int8_t m_flags;
    uint8_t unk3d[3];

    __forceinline hkBool getFlag(int mask) const {
        return (m_flags & mask) != 0;
    }
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    uint8_t unk88[0x58];
    hkArray<hkbNodeInfo*>* m_activeNodes;
    uint8_t unke8[0x28];
    hkbVariableValueSet* m_variableValueSet;
    uint8_t unk118[0x98];

    void getInternalStateOfGraph(hkbBehaviorGraphInternalState& behaviorInternalState);
};

// src: PC_PDB_2019 0x14173e010
void hkbBehaviorGraph::getInternalStateOfGraph(hkbBehaviorGraphInternalState& behaviorInternalState) {
    int numActiveNodes = m_activeNodes->getSize();
    for (int i = 0; i < numActiveNodes; ++i) {
        hkbNodeInfo* nodeInfo = (*m_activeNodes)[i];
        hkbNode* nodeTemplate = nodeInfo->m_nodeTemplate;
        if (nodeTemplate->m_type < 0x30 || nodeTemplate->m_type > 0x3F) {
            hkbNode* nodeClone = nodeInfo->m_nodeClone;
            hkReferencedObject* internalState = nodeClone->createInternalState();
            if (internalState != 0) {
                nodeClone->getInternalState(internalState);
                nodeClone->getInternalStateUser(*this, internalState);
            }

            hkbNodeInternalStateInfo* stateInfo = new hkbNodeInternalStateInfo();
            behaviorInternalState.m_nodeInternalStateInfos.pushBack(stateInfo);
            stateInfo->removeReference();

            stateInfo->m_internalState.setAndDontIncrementRefCount(internalState);
            stateInfo->m_name = nodeTemplate->m_name;
            stateInfo->m_nodeId = nodeClone->m_id;
            stateInfo->m_hasActivateBeenCalled = nodeInfo->getFlag(0x10);
            stateInfo->m_isModifierEnabled = nodeInfo->getFlag(0x40);

            if (nodeInfo->getFlag(0x02)) {
                hkbReferencedGeneratorSyncInfo* syncInfo = new hkbReferencedGeneratorSyncInfo(
                    static_cast<hkbGenerator*>(nodeInfo->m_nodeClone)->getSyncInfo());
                stateInfo->m_syncInfo.setAndDontIncrementRefCount(syncInfo);
            }
        }
    }

    if (m_variableValueSet != 0) {
        hkbVariableValueSet* varSet = new hkbVariableValueSet();
        behaviorInternalState.m_variableValueSet.setAndDontIncrementRefCount(varSet);

        hkScopedErrorDisable disableWarn(0x6172bc84);
        *behaviorInternalState.m_variableValueSet = *m_variableValueSet;
    }
}
}   // namespace f4m_14173e010

// @f4 0x14173e480
namespace f4m_14173e480 {
// Graph-local scratch uses 128-byte allocation granularity.
template <class T>
class hkLocalBuffer
{
public:
    explicit hkLocalBuffer(int size) : m_size(size)
    {
        hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
        m_data = static_cast<T*>(stack.fastBlockAlloc(getAllocationSize(size)));
    }

    ~hkLocalBuffer()
    {
        const int allocationSize = getAllocationSize(m_size);
        T* data = m_data;
        hkMemoryRouter::getInstance().stack().fastBlockFree(data, allocationSize);
    }

    T* begin() const { return m_data; }
    int getSize() const { return m_size; }

private:
    static int getAllocationSize(int size) { return (size * static_cast<int>(sizeof(T)) + 127) & ~127; }

    T* m_data;
    int m_size;
};

template <class K, class V, class Allocator = hkContainerHeapAllocator>
class hkLocalPointerMap : public hkPointerMap<K, V, Allocator>
{
    typedef hkPointerMap<K, V, Allocator> Base;

public:
    explicit hkLocalPointerMap(int numKeys)
        : Base(Base::UNINITIALIZED), m_buffer(Base::getSizeInBytesFor(numKeys))
    {
        this->init(m_buffer.begin(), m_buffer.getSize());
    }

    ~hkLocalPointerMap() { this->m_map.clearAndDeallocate(Allocator().get(this)); }

private:
    hkLocalBuffer<char> m_buffer;
};

class hkbGeneratorSyncInfo;
class hkbVariableInfo;
struct hkbNodeInfo;

class hkbVariableValue
{
    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    virtual ~hkbVariableValueSet();
    void operator=(const hkbVariableValueSet& other);

private:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkReferencedObject> m_internalState;
    hkStringPtr m_nodeName;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt16 m_nodeId;
};

class hkbBehaviorGraphInternalState : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkbNodeInternalStateInfo> > m_nodeInternalStateInfo;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

typedef hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*> NodeInternalStateMap;

class hkbContext
{
    char m_opaqueContext[0x48];

public:
    mutable NodeInternalStateMap* m_nodeInternalStateMap;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
};

class hkbBindable : public hkReferencedObject
{
    char m_opaqueBindable[0x20];
};

class hkbNode : public hkbBindable
{
    char m_opaqueNode[0x20];
};

class hkbGenerator : public hkbNode
{
    char m_opaqueGenerator[0x38];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    void activateWithInternalState(const hkbContext& context, const hkbBehaviorGraphInternalState& state);

private:
    void addRootNodeReference(const hkbContext& context, hkbNode* root);
    void updateActiveNodes(const hkbContext& context, NodeInternalStateMap* nodeStates);
    void setSyncOnActiveNodes(NodeInternalStateMap& nodeStates);
    void updateSyncOnActiveNodes(const hkbContext& context);

    char m_opaqueGraphSettings[0x38];
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    char m_opaqueGraphStorage[0x10];
    hkArray<hkbNodeInfo*>* m_activeNodes;
    char m_opaqueGraphMappings[0x28];
    hkbVariableValueSet* m_variableValueSet;
    char m_opaqueGraphRuntime[0x92];
    hkBool m_isActive;
};

// src: PC_PDB_2019 0x14173e480
void hkbBehaviorGraph::activateWithInternalState(const hkbContext& context, const hkbBehaviorGraphInternalState& state)
{
    const int numNodes = state.m_nodeInternalStateInfo.getSize();
    hkLocalPointerMap<hkInt16, const hkbNodeInternalStateInfo*> nodeStates(numNodes);
    for (int i = 0; i < numNodes; ++i) {
        const hkbNodeInternalStateInfo* nodeState = state.m_nodeInternalStateInfo[i];
        nodeStates.insert(nodeState->m_nodeId, nodeState);
    }
    context.m_nodeInternalStateMap = &nodeStates;

    if (m_data && m_data->m_variableInfos.getSize() > 0) {
        if (!m_variableValueSet) {
            m_variableValueSet = new hkbVariableValueSet;
        }
        *m_variableValueSet = *state.m_variableValueSet;
    }

    m_activeNodes = new hkArray<hkbNodeInfo*>;
    m_isActive = true;
    addRootNodeReference(context, m_rootGenerator);
    updateActiveNodes(context, 0);
    setSyncOnActiveNodes(nodeStates);
    updateSyncOnActiveNodes(context);

    context.m_nodeInternalStateMap = 0;
}
}   // namespace f4m_14173e480

// @f4 0x14173e840
namespace f4m_14173e840 {
class hkbGenerator;

template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V>
{
public:
    __forceinline hkLocalPointerMap(int numKeys)
        : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED)
    {
        m_numData = this->m_map.getSizeInBytesFor(numKeys);
        m_data = hkAllocateStack<char>(m_numData);
        this->m_map.init(m_data, m_numData);
    }

    __forceinline ~hkLocalPointerMap()
    {
        this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
        hkDeallocateStack(m_data, m_numData);
    }

private:
    char* m_data;
    int m_numData;
};

class hkbBehaviorGraph
{
public:
    void initializeGlobalTransitionDataFromGenerator(hkbGenerator& generator, hkbBehaviorGraph& behavior, int parentStateMachineInfoIndex, int childIndex, bool abLinkGlobalTransitions);

    char m_pad[0xe8];
    void* m_globalTransitionData;

private:
    int collectStateMachinesRootFirstInternal(hkbGenerator* generator, hkbBehaviorGraph* behavior, int parentStateMachineInfoIndex, int childIndex, hkPointerMap<hkbGenerator*, int>& generatorToIndexMap, bool& foundNestedTransitions, hkPointerMap<hkbGenerator*, int>& generatorToNestedStateMachineInfoIndexMap, bool abLinkGlobalTransitions);
};

// src: PC_PDB_2019 0x14173e840
void hkbBehaviorGraph::initializeGlobalTransitionDataFromGenerator(hkbGenerator& generator, hkbBehaviorGraph& behavior, int parentStateMachineInfoIndex, int childIndex, bool abLinkGlobalTransitions)
{
    if (m_globalTransitionData)
    {
        hkLocalPointerMap<hkbGenerator*, int> generatorToIndexMap(0x400);
        hkLocalPointerMap<hkbGenerator*, int> generatorToNestedStateMachineInfoIndexMap(0x400);
        bool foundNestedTransitions = false;
        collectStateMachinesRootFirstInternal(&generator, (&behavior != this) ? &behavior : 0, parentStateMachineInfoIndex, childIndex, generatorToIndexMap, foundNestedTransitions, generatorToNestedStateMachineInfoIndexMap, abLinkGlobalTransitions);
    }
}
}   // namespace f4m_14173e840

// @f4 0x14173eab0
namespace f4m_14173eab0 {
class hkbBehaviorGraph;
class hkbNode;

struct hkbNodeChildInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    unsigned char m_childFlags[8];
};

struct hkbNodeInfo
{
    unsigned char m_nodeLinks[0x10];
    hkbBehaviorGraph* m_behavior;
    unsigned char m_runtimeData[0x10];
    hkArray<hkbNodeChildInfo> m_children;
};

class hkbBindable : public hkReferencedObject
{
    unsigned char m_bindingData[0x20];
};

enum hkbNodeType
{
    HKB_NODE_TYPE_STATE_MACHINE = 8
};

class hkbNode : public hkbBindable
{
public:
    hkbNodeType getType() const { return m_type; }
    const hkbNodeInfo& getNodeInfo() const { return *m_nodeInfo; }

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkUint8 m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behavior; }
private:
    unsigned char m_characterData[0x70];
    hkbBehaviorGraph* m_behavior;
};

class hkbContext
{
public:
    hkbContext(const hkbContext& other);
    ~hkbContext();

    void setCurrentBehavior(hkbBehaviorGraph* behavior) { m_currentBehavior = behavior; }

private:
    friend class hkbBehaviorGraph;

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_currentBehavior;
    unsigned char m_contextData[0x48];
};

class hkbStateMachine : public hkbGenerator
{
public:
    class StateInfo : public hkbBindable
    {
    private:
        unsigned char m_stateData[0x28];

    public:
        hkRefPtr<hkbGenerator> m_generator;
    };

    void sendCurrentStateOnEnter(const hkbContext& context);
    void sendCurrentStateOnExit(const hkbContext& context);
    int getStateIndex(int stateId) const;

    unsigned char m_machineData[0x70];
    int m_currentStateId;
    unsigned char m_transitionData[0xC];
    hkArray<hkRefPtr<StateInfo> > m_states;
};

class hkbBehaviorGraph
{
public:
    static void traverseActiveStates(const hkbContext& context, hkbNode* root, bool sendOnEnter);
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity) : m_localCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
        m_localStorage = this->m_data;
    }

    ~hkLocalArray()
    {
        if (m_localStorage == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localStorage, m_localCapacity);
    }

private:
    T* m_localStorage;
    int m_localCapacity;
};

// src: Shared symbol map, 0x14173eab0
void hkbBehaviorGraph::traverseActiveStates(const hkbContext& context, hkbNode* root, bool sendOnEnter)
{
    hkLocalArray<hkbNode*> pendingNodes(32);
    pendingNodes.pushBack(root);

    while (pendingNodes.getSize() > 0) {
        hkbNode* node = pendingNodes.back();
        pendingNodes.popBack();
        if (node == 0) {
            continue;
        }

        if (node->getType() == HKB_NODE_TYPE_STATE_MACHINE) {
            hkbStateMachine* stateMachine = static_cast<hkbStateMachine*>(node);
            hkbContext stateContext(context);
            stateContext.setCurrentBehavior(node->getNodeInfo().m_behavior);
            if (sendOnEnter) {
                stateMachine->sendCurrentStateOnEnter(stateContext);
            } else {
                stateMachine->sendCurrentStateOnExit(stateContext);
            }

            int stateIndex = stateMachine->getStateIndex(stateMachine->m_currentStateId);
            hkbGenerator* generator = stateMachine->m_states[stateIndex]->m_generator;
            hkbNode* clone;
            if (context.m_rootBehavior) {
                clone = context.m_rootBehavior->getNodeClone(generator);
            } else {
                clone = context.m_character->getBehavior()->getNodeClone(generator);
            }
            pendingNodes.pushBack(clone);
        } else {
            const hkbNodeInfo& nodeInfo = node->getNodeInfo();
            for (int i = 0; i < nodeInfo.m_children.getSize(); ++i) {
                pendingNodes.pushBack(nodeInfo.m_children[i].m_nodeClone);
            }
        }
    }
}
}   // namespace f4m_14173eab0

// @f4 0x14173edb0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14173edb0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
// A small pseudo-random number generator.  src: modding community (Havok headers)
class hkPseudoRandomGenerator {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE hkPseudoRandomGenerator(int s) : m_seed(s), m_current(s) {}
    unsigned int m_seed;
    unsigned int m_current;
};
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

private:
    // src: PC_PDB_2019 0x14173edb0
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool isaClone);
public:

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Makes an inactive graph around a root generator and its data; the flag is not used here.
// src: PC_PDB_2019 0x14173edb0
hkbBehaviorGraph::hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool isaClone) :
    hkbGenerator(HKB_NODE_TYPE_BEHAVIOR_GRAPH), m_variableMode(VARIABLE_MODE_DISCARD_WHEN_INACTIVE),
    m_idToStateMachineTemplateMap(0), m_pseudoRandomGenerator(0), m_rootGenerator(rootGenerator), m_data(data),
    m_rootGeneratorClone(0), m_activeNodes(0), m_variableValueSet(0), m_nodeTemplateToCloneMap(0),
    m_stateListenerTemplateToCloneMap(0), m_nodePartitionInfo(0), m_numIntermediateOutputs(0), m_nextUniqueId(0),
    m_isActive(false), m_isLinked(false), m_updateActiveNodes(false), m_updateActiveNodesForEnable(false),
    m_checkNodeValidity(false), m_stateOrTransitionChanged(false)
{
    m_pseudoRandomGenerator = new hkPseudoRandomGenerator(1321);
}
}   // namespace f4m_14173edb0
#pragma pop_macro("HK_FORCE_INLINE")
