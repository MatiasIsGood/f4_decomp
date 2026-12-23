// src/f4staging/f4blk_141740000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141740b60
namespace f4m_141740b60 {
class hkbBehaviorGraph;
class IBehaviorGraphSymbolSwapSingleton {
public:
    static int GetExternalEventID(hkbBehaviorGraph&, hkbBehaviorGraph&, int);
};
template<class T> class hkLocalArray : public hkArray<T> {
    T* local;
    int capacity;
public:
    inline hkLocalArray(int n) : capacity(n) {
        m_data = n ? hkAllocateStack<T>(n) : 0;
        local = m_data;
        m_capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    }
    inline ~hkLocalArray() {
        if (local == m_data) m_size = 0;
        hkDeallocateStack(local, capacity);
    }
};
class hkbGenerator {
public:
    struct ChildInfo { hkbGenerator* generator; void* parent; int index, flags; };
    struct ChildrenInfo { hkArray<ChildInfo>* children; };
    virtual void destroy();
    virtual void getClassType();
    virtual void getStatistics();
    virtual void activate();
    virtual void deactivate();
    virtual void update();
    virtual void handleEvent();
    virtual void cloneNode();
    virtual void getMaxChildren();
    virtual void isValid();
    virtual void getNodeType();
    virtual int getNumChildren(int) const;
    virtual void getChildren(int, ChildrenInfo&) const;
    char nodeData[0x3b];
    unsigned char type;
};
class hkbStateMachine : public hkbGenerator {
public:
    struct TransitionInfo {
        char intervalAndEffect[0x30];
        int eventId, toStateId, fromNestedStateId, toNestedStateId;
        short priority;
        unsigned short flags;
        unsigned int internalFlags;
        inline bool nested() const { return (flags & 0x1000) || (flags & 0x2000); }
    };
    struct TransitionArray : hkReferencedObject { hkArray<TransitionInfo> transitions; };
    struct StateInfo {
        char stateData[0x50];
        TransitionArray* transitions;
    };
    char stateMachineData[0x88];
    hkArray<StateInfo*> states;
    TransitionArray* wildcard;
    inline const hkArray<TransitionInfo>* wildcards() const {
        if (!wildcard) return 0;
        return &wildcard->transitions;
    }
};
class hkbBehaviorGraph : public hkbGenerator {
    typedef hkPointerMap<hkbGenerator*, int> IndexMap;
    typedef hkbStateMachine::TransitionInfo Transition;
    struct StateMachineInfo {
        hkbStateMachine* machine;
        hkbBehaviorGraph* behavior;
        hkArray<short>* anonymous;
        hkPointerMap<int, short>* events;
        hkArray<int>* nested;
        int parent, child;
    };
    struct GlobalTransitionData : hkReferencedObject {
        hkArray<StateMachineInfo> machines;
        hkArray<int> anonymousMachines;
        hkPointerMap<hkbStateMachine*, int> indices;
        hkPointerMap<int, hkArray<int>*> eventMachines;
    };
    char graphData[0xa0];
    GlobalTransitionData* global;
    int collectStateMachinesRootFirstInternal(hkbGenerator*, hkbBehaviorGraph*, int, int,
        IndexMap&, bool&, IndexMap&, bool);
};

// src: PC_PDB_2019 0x141740b60
int hkbBehaviorGraph::collectStateMachinesRootFirstInternal(hkbGenerator* generator,
    hkbBehaviorGraph* behavior, int parent, int childIndex, IndexMap& visited,
    bool& foundNested, IndexMap& nestedMap, bool linkGlobal) {
    int result = -1;
    if (visited.isValid(visited.findKey(generator))) {
        result = nestedMap.getWithDefault(generator, -1);
        if (result >= 0 && parent != -1) {
            StateMachineInfo& info = global->machines[parent];
            if (!info.nested) info.nested = new hkArray<int>(info.machine->states.getSize(), -1);
            (*info.nested)[childIndex] = result;
        }
    } else {
        visited.insert(generator, visited.getSize());
        hkLocalArray<ChildInfo> childInfos(generator->getNumChildren(4));
        ChildrenInfo childrenInfo = { &childInfos };
        generator->getChildren(4, childrenInfo);
        int count = childInfos.getSize();
        bool isMachine = false;
        int type = generator->type;
        if (type == 1) {
            behavior = static_cast<hkbBehaviorGraph*>(generator);
        } else if (type == 8) {
            isMachine = true;
            hkbStateMachine* machine = static_cast<hkbStateMachine*>(generator);
            hkArray<StateMachineInfo>& machines = global->machines;
            StateMachineInfo stateMachineInfo = { machine, behavior, 0, 0, 0, parent, childIndex };
            result = machines.getSize();
            machines.pushBack(stateMachineInfo);
            global->indices.insert(machine, result);
            if (parent != -1) {
                StateMachineInfo& info = machines[parent];
                if (!info.nested) info.nested = new hkArray<int>(info.machine->states.getSize(), -1);
                (*info.nested)[childIndex] = result;
            }
            parent = result;
            count = machine->states.getSize();
            for (int i = 0; i < count && !foundNested; ++i) {
                hkbStateMachine::StateInfo* state = machine->states[i];
                for (int j = 0; ; ++j) {
                    int num = 0;
                    if (state->transitions) num = state->transitions->transitions.getSize();
                    if (j >= num || foundNested) break;
                    foundNested = state->transitions->transitions[j].nested();
                }
            }
            const hkArray<Transition>* wildcards = machine->wildcards();
            if (wildcards && linkGlobal) {
                int n = wildcards->getSize();
                hkbBehaviorGraph& owner = behavior ? *behavior : *this;
                StateMachineInfo& info = machines[result];
                for (int i = 0; i < n; ++i) {
                    const Transition& transition = (*wildcards)[i];
                    foundNested = foundNested || transition.nested();
                    if (!(transition.flags & 0x400)) continue;
                    if (transition.eventId != -1) {
                        int event = IBehaviorGraphSymbolSwapSingleton::GetExternalEventID(*this, owner, transition.eventId);
                        if (!info.events) info.events = new hkPointerMap<int, short>();
                        short old = info.events->getWithDefault(event, -1);
                        const Transition* previous = old == -1 ? 0 : &(*info.machine->wildcards())[old];
                        if (!previous || transition.priority > previous->priority)
                            info.events->insert(event, short(i));
                        if (!previous) {
                            hkArray<int>* entries = global->eventMachines.getWithDefault(event, 0);
                            if (!entries) {
                                entries = new hkArray<int>();
                                global->eventMachines.insert(event, entries);
                            }
                            entries->pushBack(result);
                        }
                    } else if (!info.anonymous) {
                        info.anonymous = new hkArray<short>();
                        info.anonymous->pushBack(short(i));
                        global->anonymousMachines.pushBack(result);
                    } else {
                        hkArray<short>& indices = *info.anonymous;
                        int size = indices.getSize();
                        int j = 0;
                        for (; j < size; ++j) {
                            if (transition.priority > (*info.machine->wildcards())[indices[j]].priority) {
                                indices.insertAt(j, short(i));
                                break;
                            }
                        }
                        if (j == size) indices.pushBack(short(i));
                    }
                }
            }
        }
        for (int i = 0; i < count; ++i) {
            if (childInfos[i].generator) {
                int nested = collectStateMachinesRootFirstInternal(childInfos[i].generator, behavior,
                    parent, isMachine ? i : childIndex, visited, foundNested, nestedMap, linkGlobal);
                if (result == -1) result = nested;
            }
        }
    }
    nestedMap.insert(generator, result);
    return result;
}
}   // namespace f4m_141740b60
