// src/f4staging/f4blk_1416f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416f62d0
namespace f4m_1416f62d0 {
class hkbStateMachine;
class hkbBehaviorGraph {
public:
    struct StateMachineInfo {
        hkbStateMachine *m_stateMachineTemplate;
        hkbBehaviorGraph *m_behaviorTemplate;
        hkArray<short> *m_eventlessGlobalTransitions;
        hkPointerMap<int, short> *m_eventToGlobalTransitionMap;
        hkArray<int> *m_childStateMachineInfoIndices;
        int m_parentStateMachineInfoIndex, m_stateIndexInParent;
    };
    class GlobalTransitionData : public hkReferencedObject {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkArray<int> m_eventlessGlobalTransitionStateMachineIndices;
        hkPointerMap<hkbStateMachine *, int> m_stateMachineTemplateToIndexMap;
        hkPointerMap<int, hkArray<int> *> m_eventToStateMachineInfoIndices;
        hkPointerMap<unsigned short, hkbStateMachine *> m_idToStateMachineTemplateMap;
    };
};
class BShkbGlobalTransitionData : public hkbBehaviorGraph::GlobalTransitionData {};
struct BSTSmartPointerHavokRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T *pPointer;
    T *operator->() const { return pPointer; }
    operator bool() const { return pPointer != 0; }
};
namespace {
class SubGraphEventSymbolMap : public hkReferencedObject {
public:
    virtual int getExternal(int aiInternalID) const;
};
}

// src: PC_PDB_2019 0x1416f62d0
int CopyCachedGlobalTransitionDataIntoCurrent(
    const BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> &aspCachedGlobalTransitionData,
    hkbBehaviorGraph::GlobalTransitionData &arNewGlobalTransitionData,
    hkbBehaviorGraph *apBehaviorTemplateForRoot, const SubGraphEventSymbolMap *apEventMappingC,
    bool abLinkGlobalTransitionsC)
{
    int offset = -1;
    if (aspCachedGlobalTransitionData) {
        offset = arNewGlobalTransitionData.m_stateMachineInfos.getSize();
        for (const auto &cached : aspCachedGlobalTransitionData->m_stateMachineInfos) {
            const int index = arNewGlobalTransitionData.m_stateMachineInfos.getSize();
            hkbBehaviorGraph::StateMachineInfo info;
            memset(&info, 0, sizeof(info));
            info.m_stateMachineTemplate = cached.m_stateMachineTemplate;
            info.m_behaviorTemplate = !cached.m_behaviorTemplate ? apBehaviorTemplateForRoot : cached.m_behaviorTemplate;
            info.m_parentStateMachineInfoIndex = cached.m_parentStateMachineInfoIndex != -1
                ? cached.m_parentStateMachineInfoIndex + offset : -1;
            info.m_stateIndexInParent = cached.m_stateIndexInParent;
            if (abLinkGlobalTransitionsC) {
                if (cached.m_eventlessGlobalTransitions) {
                    info.m_eventlessGlobalTransitions = new hkArray<short>;
                    arNewGlobalTransitionData.m_eventlessGlobalTransitionStateMachineIndices.pushBack(index);
                    info.m_eventlessGlobalTransitions->append(cached.m_eventlessGlobalTransitions->begin(),
                                                              cached.m_eventlessGlobalTransitions->getSize());
                }
                if (cached.m_eventToGlobalTransitionMap) {
                    info.m_eventToGlobalTransitionMap = new hkPointerMap<int,short>;
                    const hkPointerMap<int,short> &map = *cached.m_eventToGlobalTransitionMap;
                    for (auto it = map.getIterator(); map.isValid(it); it = map.getNext(it)) {
                        int event = map.getKey(it);
                        if (apEventMappingC)
                            event = apEventMappingC->getExternal(event);
                        info.m_eventToGlobalTransitionMap->insert(event, map.getValue(it));
                        hkArray<int> *indices = arNewGlobalTransitionData.m_eventToStateMachineInfoIndices.getWithDefault(event, 0);
                        if (!indices) {
                            indices = new hkArray<int>;
                            arNewGlobalTransitionData.m_eventToStateMachineInfoIndices.insert(event, indices);
                        }
                        indices->pushBack(index);
                    }
                }
            }
            if (cached.m_childStateMachineInfoIndices) {
                info.m_childStateMachineInfoIndices = new hkArray<int>;
                info.m_childStateMachineInfoIndices->reserveExactly(cached.m_childStateMachineInfoIndices->getSize());
                for (int child : *cached.m_childStateMachineInfoIndices) {
                    int adjusted = child != -1 ? child + offset : -1;
                    info.m_childStateMachineInfoIndices->pushBack(adjusted);
                }
            }
            arNewGlobalTransitionData.m_stateMachineInfos.pushBack(info);
            arNewGlobalTransitionData.m_stateMachineTemplateToIndexMap.insert(cached.m_stateMachineTemplate,index);
        }
    }
    return offset;
}
}   // namespace f4m_1416f62d0
