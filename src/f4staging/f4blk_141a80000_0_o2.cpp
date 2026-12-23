// src/f4staging/f4blk_141a80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a80050
namespace f4m_141a80050 {
// hkbBehaviorQueryUtils::isStateActive
// src: PC_PDB_2019 0x141a80050

class hkbNode {
public:
    char pad00[0x38];    // 00
    hkStringPtr m_name;  // 38
    hkUint16 m_id;       // 40
    hkInt8 m_cloneState; // 42
    hkUint8 m_type;      // 43
};

struct hkbNodeInfo {
    void* m_unk00;    // 00
    hkbNode* m_node;  // 08
};

class hkbStateInfo {
public:
    char pad00[0x60];    // 00
    hkStringPtr m_name;  // 60
};

class hkbStateMachine : public hkbNode {
public:
    struct ActiveTransitionInfo {
        char pad00[0x1C];   // 00
        int m_fromStateId;  // 1C
        int m_toStateId;    // 20
        int m_pad24;        // 24
    };

    int getStateIndex(int stateId) const;

    char pad48[0x78];                                  // 48
    int m_currentStateId;                              // C0
    char padC4[0x0C];                                  // C4
    hkArray<hkbStateInfo*> m_states;                   // D0
    char padE0[0x10];                                  // E0
    hkArray<ActiveTransitionInfo> m_activeTransitions; // F0
};

class hkbBehaviorGraph {
public:
    char pad000[0xE0];                    // 000
    hkArray<hkbNodeInfo*>* m_activeNodes; // 0E0
    char pad0E8[0xC2];                    // 0E8
    hkBool m_isActive;                    // 1AA
};

class hkbBehaviorQueryUtils {
public:
    static bool isStateActive(const hkbBehaviorGraph* behavior, const char* stateName, bool checkTransitions);
};

bool hkbBehaviorQueryUtils::isStateActive(const hkbBehaviorGraph* behavior, const char* stateName, bool checkTransitions)
{
    if (behavior != 0 && behavior->m_isActive) {
        const hkArray<hkbNodeInfo*>& activeNodes = *behavior->m_activeNodes;
        for (int i = 0; i < activeNodes.getSize(); ++i) {
            hkbNodeInfo* info = activeNodes[i];
            if (info->m_node->m_type == 8) {
                hkbStateMachine* sm = static_cast<hkbStateMachine*>(info->m_node);
                int currentStateId = sm->m_currentStateId;
                int index = sm->getStateIndex(currentStateId);
                if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                    return true;
                }
                if (checkTransitions) {
                    int numTransitions = sm->m_activeTransitions.getSize();
                    hkbStateMachine::ActiveTransitionInfo* t = 0;
                    if (numTransitions > 0) {
                        t = &sm->m_activeTransitions[numTransitions - 1];
                    }
                    if (t != 0) {
                        if (t->m_fromStateId != currentStateId) {
                            index = sm->getStateIndex(t->m_fromStateId);
                            if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                                return true;
                            }
                        }
                        if (t->m_toStateId != currentStateId) {
                            index = sm->getStateIndex(t->m_toStateId);
                            if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_141a80050

// @f4 0x141a80c80
namespace f4m_141a80c80 {
class hkbSymbolIdMap;
class hkbBehaviorGraph;

class hkbNode {
public:
    virtual ~hkbNode();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool isValid(const void* character, hkStringPtr& errorString) const;
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void getActiveEvents(hkPointerMap<int, bool>& activeEvents) const;

    void getActiveVariables(hkPointerMap<int, bool>& activeVariables) const;
};

struct ActiveNodeInfo {
    hkbNode* m_nodeTemplate;
    void* m_pad8;
    const hkbBehaviorGraph* m_behavior;
};

struct VariableValueSet {
    hkUint8 m_pad0[0x28];
    int m_numVars;
};

struct EventIdMapData {
    hkUint8 m_pad0[0x18];
    int m_numEvents;
};

class hkbBehaviorGraph {
public:
    hkUint8 m_pad0[0xc8];
    const VariableValueSet* m_variableValueSet;
    hkUint8 m_padD0[0x10];
    const hkArray<ActiveNodeInfo*>* m_activeNodes;
    hkUint8 m_padE8[8];
    const EventIdMapData* m_eventIdMap;
    hkUint8 m_padF8[8];
    const hkbSymbolIdMap* m_variableIdMap;
    hkUint8 m_pad108[0xa2];
    hkUint8 m_isActive;
    hkUint8 m_pad1AB[3];
    hkUint8 m_isLinked;

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

class hkbUtils {
public:
    static void applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& inMap, hkPointerMap<int, bool>& outMap, bool invert);
    static void copyMapToArray(const hkPointerMap<int, bool>& inMap, hkArray<hkInt16>& outArr);
};

struct LocalPointerMap : public hkPointerMap<int, bool> {
    void* m_buf;
    int m_bufSize;

    __forceinline LocalPointerMap(int numElems) : hkPointerMap<int, bool>(UNINITIALIZED) {
        int sz = hkMapBase<hkUlong, hkUlong>::getSizeInBytesFor(numElems);
        m_bufSize = sz;
        m_buf = hkMemoryRouter::getInstance().stack().fastBlockAlloc((sz + 0x7f) & ~0x7f);
        init(m_buf, m_bufSize);
    }
    __forceinline ~LocalPointerMap() {
        m_map.clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
        void* p = m_buf;
        int sz = (m_bufSize + 0x7f) & ~0x7f;
        hkMemoryRouter::getInstance().stack().fastBlockFree(p, sz);
    }
};

extern "C" void FUN_141a80c80(const hkbBehaviorGraph* behavior, hkArray<hkInt16>* outEvents, hkArray<hkInt16>* outVars, bool useInternalIds) {
    outEvents->clear();
    outVars->clear();
    if (!behavior || !behavior->m_isActive) {
        return;
    }
    const hkArray<ActiveNodeInfo*>* activeNodes = behavior->m_activeNodes;
    if (activeNodes->getSize() == 0) {
        return;
    }

    int numEvents = behavior->m_eventIdMap->m_numEvents;
    int numVars = 0;
    if (behavior->m_variableValueSet) {
        numVars = behavior->m_variableValueSet->m_numVars;
    }

    hkPointerMap<int, bool> eventMap;
    eventMap.reserve(numEvents);
    outEvents->reserve(numEvents);

    LocalPointerMap varMap(numVars);
    outVars->reserveExactly(numVars);

    hkPointerMap<int, bool> tempMap;
    tempMap.reserve(numEvents > numVars ? numEvents : numVars);

    int numActiveNodes = activeNodes->getSize();
    for (int i = 0; i < numActiveNodes; ++i) {
        ActiveNodeInfo* info = (*activeNodes)[i];
        const hkbBehaviorGraph* subBehavior = info->m_behavior;
        hkbNode* clone = behavior->getNodeClone(info->m_nodeTemplate);
        hkStringPtr err;
        if (!behavior->m_isLinked || clone->isValid(0, err)) {
            tempMap.clear();
            clone->getActiveEvents(tempMap);
            hkbUtils::applyIdMap((const hkbSymbolIdMap*)subBehavior->m_eventIdMap, tempMap, eventMap, false);
            tempMap.clear();
            clone->getActiveVariables(tempMap);
            hkbUtils::applyIdMap(subBehavior->m_variableIdMap, tempMap, varMap, false);
        }
    }

    hkbUtils::copyMapToArray(eventMap, *outEvents);
    if (!useInternalIds) {
        tempMap.clear();
        hkbUtils::applyIdMap(behavior->m_variableIdMap, varMap, tempMap, true);
        hkbUtils::copyMapToArray(tempMap, *outVars);
    } else {
        hkbUtils::copyMapToArray(varMap, *outVars);
    }
}
}   // namespace f4m_141a80c80
