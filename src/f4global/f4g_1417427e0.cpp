#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkbBehaviorGraph;
class hkbStateMachine;

// src: PDB 1.10.155 hkbNode constructor; node types from the derived constructors.
enum hkbNodeType
{
    HKB_NODE_TYPE_BEHAVIOR_REFERENCE = 2,
    HKB_NODE_TYPE_STATE_MACHINE = 8
};

class hkbNode : public hkReferencedObject
{
public:
    hkUint16 getId() const { return m_id; }
    void setId(hkUint16 id) { m_id = id; }
    hkbNodeType getType() const { return m_type; }

private:
    hkUint8 m_bindingAndName[0x30];
    hkUint16 m_id;
    hkUint8 m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    void* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
    hkUint8 m_generatorState[0x38];
};

class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behavior; }

private:
    hkStringPtr m_behaviorName;
    hkbBehaviorGraph* m_behavior;
};

class hkbUtils
{
public:
    struct NodeBehaviorPair
    {
        hkbNode* m_node;
        const hkbBehaviorGraph* m_behavior;
    };

    enum GetChildrenFlags
    {
        SKIP_REFERENCED_BEHAVIORS = 8
    };

    static void collectNodesLeafFirst(hkbNode* root, const hkbBehaviorGraph* behavior, int flags,
                                      hkArray<NodeBehaviorPair, hkContainerTempAllocator>& nodes);
};

extern hkContainerTempAllocator::Allocator DAT_14382a4c8; // hkContainerTempAllocator::s_alloc

template <>
__forceinline void hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>::clearAndDeallocate()
{
    _clearAndDeallocate(DAT_14382a4c8);
}

class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct StateMachineInfo;

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        GlobalTransitionData() {}
        virtual ~GlobalTransitionData();

        hkArray<StateMachineInfo> m_stateMachineInfo;
        hkArray<int> m_stateMachineIndices;
        hkPointerMap<hkbGenerator*, int> m_stateMachineIndexByGenerator;
        hkPointerMap<int, hkArray<int>*> m_stateMachineIndicesByStateId;
        hkPointerMap<hkUint16, hkbStateMachine*> m_stateMachineByNodeId;
    };

    struct StateMachineInfo
    {
        hkUint8 m_transitionState[0x18];
        hkPointerMap<int, hkInt16>* m_stateIndexById;
        hkArray<int>* m_transitionIndices;
        hkUint8 m_stateMachineState[8];
    };

private:
    void computeUniqueNodeIdsInternal(int& nextNodeId, hkArray<GlobalTransitionData*>& activeTransitionData);

    hkUint8 m_graphState[0x38];
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkUint8 m_graphLinkState[0x20];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkUint8 m_activeGraphState[0xb8];
    hkUint16 m_nextTransitionEffectId;
};

class hkbStateMachine : public hkbGenerator
{
};

// src: PC_PDB_2019 0x1417427e0
void hkbBehaviorGraph::computeUniqueNodeIdsInternal(int& nextNodeId, hkArray<GlobalTransitionData*>& activeTransitionData)
{
    if (getId() == 0) {
        nextNodeId = hkMath::max2(nextNodeId, 1);
        setId(static_cast<hkUint16>(nextNodeId));
        ++nextNodeId;
    }

    if (m_globalTransitionData.val() == 0) {
        m_globalTransitionData.setAndDontIncrementRefCount(new GlobalTransitionData);
    }

    GlobalTransitionData* transitionData = m_globalTransitionData.val();
    if (transitionData->m_stateMachineByNodeId.getSize() == 0) {
        activeTransitionData.pushBack(transitionData);
    }

    hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator> nodes;
    hkbUtils::collectNodesLeafFirst(m_rootGenerator.val(), this, hkbUtils::SKIP_REFERENCED_BEHAVIORS, nodes);
    const int numNodes = nodes.getSize();
    for (int i = 0; i < numNodes; ++i) {
        hkbNode* node = nodes[i].m_node;
        if (node->getId() == 0) {
            node->setId(static_cast<hkUint16>(nextNodeId));
            ++nextNodeId;
        }

        if (node->getType() == HKB_NODE_TYPE_STATE_MACHINE) {
            for (int j = 0; j < activeTransitionData.getSize(); ++j) {
                activeTransitionData[j]->m_stateMachineByNodeId.insert(node->getId(), static_cast<hkbStateMachine*>(node));
            }
        } else if (node->getType() == HKB_NODE_TYPE_BEHAVIOR_REFERENCE) {
            hkbBehaviorGraph* referencedBehavior = static_cast<hkbBehaviorReferenceGenerator*>(node)->getBehavior();
            if (referencedBehavior != 0) {
                referencedBehavior->computeUniqueNodeIdsInternal(nextNodeId, activeTransitionData);
            }
        }
    }

    m_nextTransitionEffectId = 0xfc00;
    const int dataIndex = activeTransitionData.indexOf(m_globalTransitionData.val());
    if (dataIndex != -1) {
        activeTransitionData.removeAt(dataIndex);
    }
}
