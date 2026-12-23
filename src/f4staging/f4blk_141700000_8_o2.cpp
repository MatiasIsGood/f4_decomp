// src/f4staging/f4blk_141700000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1417088a0
namespace f4m_1417088a0 {
struct NodeEntry_1417088a0;

struct StateMachine_1417088a0
{
    uint8_t unk00[0x42];                 
    uint8_t kind;                        
    uint8_t unk43[0x8d];                 
    NodeEntry_1417088a0** nodes;         
};

struct NodeEntry_1417088a0
{
    uint8_t unk00[0x58];                 
    void* value;                         
};

struct Info_1417088a0
{
    uint8_t unk00[0x20];                 
    void* context;                       
    uint8_t unk28[0xc];                  
    int32_t stateId;                     
    uint8_t unk38[4];                    
    int32_t stateId2;                    
    uint8_t unk40[2];                    
    uint16_t unk42_0 : 13;               
    uint16_t useTransition : 1;          
    uint16_t unk42_2 : 2;                
};

struct Context_1417088a0
{
    uint8_t unk00[0x43];                 
    uint8_t kind;                        
    uint8_t unk44[0x64];                 
    void* value;                         
};

struct Output_1417088a0
{
    StateMachine_1417088a0* node;        
    void* extra;                         
    void* additional;                    
    int32_t stateId;                     
};

struct Transition_1417088a0
{
    void* node;                          
    void* extra;                         
    uint8_t unk10[0x10];                 
    int32_t** stateTable;                
    uint8_t unk28[8];                    
};

struct Map_1417088a0
{
    uint8_t unk00[1];                    
};

struct GlobalTransitionData_1417088a0
{
    uint8_t unk00[0x10];                 
    Transition_1417088a0* transitions;   
    int32_t count;                       
    uint8_t unk1c[0x14];                 
    Map_1417088a0 map;                   
};

struct BehaviorGraph_1417088a0;

int FUN_14189bb90(StateMachine_1417088a0* machine, int stateId);
const GlobalTransitionData_1417088a0* FUN_14173df20(const BehaviorGraph_1417088a0* graph);
const void* FUN_14173dbe0(const BehaviorGraph_1417088a0* graph, const StateMachine_1417088a0* node);
uint64_t FUN_1416dc990(const Map_1417088a0* map, const void* key, uint64_t fallback);

bool FUN_1417088a0(StateMachine_1417088a0* machine, BehaviorGraph_1417088a0* graph,
                   void* extra, const Info_1417088a0* info, Output_1417088a0* output)
{
    int stateId = info->stateId;
    int stateId2 = -1;
    StateMachine_1417088a0* node = machine;
    void* extraValue = extra;

    if (info->useTransition)
    {
        int stateIndex = FUN_14189bb90(machine, stateId);
        if (FUN_14173df20(graph))
        {
            const GlobalTransitionData_1417088a0* data = FUN_14173df20(graph);
            const void* key;
            if (machine->kind == 2)
                key = FUN_14173dbe0(graph, machine);
            else
                key = machine;

            int index = (int)FUN_1416dc990(&data->map, key, (uint64_t)-1);
            if (index >= 0 && index < data->count)
            {
                const Transition_1417088a0* transition = data->transitions + index;
                if (transition && transition->stateTable)
                {
                    int next = (*transition->stateTable)[stateIndex];
                    if (next != -1)
                    {
                        const Transition_1417088a0* nextTransition = data->transitions + next;
                        void* found = nextTransition->node;
                        extraValue = nextTransition->extra;
                        if (found)
                        {
                            node = (StateMachine_1417088a0*)found;
                            stateId2 = info->stateId2;
                        }
                    }
                }
            }
        }
    }

    if (node)
    {
        if (FUN_14189bb90(machine, stateId) < 0)
            return false;
        if (stateId2 != -1 && FUN_14189bb90(node, stateId2) < 0)
            return false;

        output->node = node;
        output->extra = extraValue;
        output->stateId = stateId;

        const Context_1417088a0* context = (const Context_1417088a0*)info->context;
        if (context && context->kind == 0x31)
        {
            output->additional = context->value;
            return true;
        }

        if (stateId2 >= 0)
            stateId = stateId2;
        int tableIndex = FUN_14189bb90(node, stateId);
        NodeEntry_1417088a0* entry = node->nodes[tableIndex];
        if (entry)
            output->additional = entry->value;
        return true;
    }
    return false;
}
}   // namespace f4m_1417088a0

// @f4 0x141708c60
namespace f4m_141708c60 {
// src: PC_PDB_2019 0x141708c60

// ---------------------------------------------------------------------------
// Havok behavior graph types. Only the parts these three utilities touch are
// declared: the node tree the transition lookup walks and the transition
// record itself.
// ---------------------------------------------------------------------------

template <typename T>
struct hkMapOperations;

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

    void* m_elements;      // 0x00
    int m_numElements;     // 0x08
    int m_hashMod;         // 0x0c
};

template <typename T>
class hkArray
{
public:
    T& operator[](int index) { return m_data[index]; }
    const T& operator[](int index) const { return m_data[index]; }
    int getSize() const { return m_size; }

    T* m_data;             // 0x00
    int m_size;            // 0x08
    int m_capacity;        // 0x0c
};

template <typename ENUM, typename STORAGE>
class hkFlags
{
public:
    ENUM get() const { return (ENUM)m_storage; }

    STORAGE m_storage;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_referenceCount;      // 0x08
    unsigned int m_memSizeAndFlags;     // 0x0c
};

class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;         // 0x10
    void* m_bindingData;                // 0x18
    int m_numBindings;                  // 0x20
    int m_bindingCapacityAndFlags;      // 0x24
    bool m_areBindingsFinalized;        // 0x28
};

class hkStringPtr
{
public:
    void* m_data;
};

// How a node relates to the template graph it was cloned from.
enum hkbCloneState
{
    CLONE_STATE_ACTIVE = 0,
    CLONE_STATE_TEMPLATE = 1,
    CLONE_STATE_CLONE = 2
};

class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;        // 0x30
    hkStringPtr m_name;                 // 0x38
    unsigned short m_id;                // 0x40
    signed char m_cloneState;           // 0x42
    unsigned char m_type;               // 0x43
    void* m_nodeInfo;                   // 0x48
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph;

class hkbStateMachine : public hkbGenerator
{
public:
    class TimeInterval
    {
    public:
        float m_enterTime;              // 0x00
        float m_exitTime;               // 0x04
        float m_minimumTransitionTime;  // 0x08
        float m_maximumTransitionTime;  // 0x0c
    };

    class TransitionInfo
    {
    public:
        enum TransitionFlags
        {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 4,
            FLAG_DISABLE_CONDITION = 8,
            FLAG_ENABLE_EVENT_TRIGGER = 0x10,
            FLAG_IS_GLOBAL = 0x2000
        };

        TimeInterval m_triggerInterval;             // 0x00
        TimeInterval m_initiateInterval;            // 0x10
        void* m_transition;                         // 0x20
        void* m_condition;                          // 0x28
        int m_eventId;                              // 0x30
        int m_toStateId;                            // 0x34
        int m_fromNestedStateId;                    // 0x38
        int m_toNestedStateId;                      // 0x3c
        short m_priority;                           // 0x40
        hkFlags<TransitionFlags, unsigned short> m_flags;    // 0x42
    };

    int getStateIndex(int stateId) const;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    // The root graph's table of the transitions that live above every state
    // machine in the behavior.
    class GlobalTransitionData
    {
    public:
        // One state machine of the behavior: the machine, the graph it belongs
        // to, and the table that turns one of its state indices into the entry
        // of the machine that actually owns that state.
        struct StateMachineData
        {
            hkbStateMachine* m_stateMachine;    // 0x00
            hkbBehaviorGraph* m_behaviorGraph;  // 0x08
            void* m_transitionInfoArray;        // 0x10
            void* m_stateIdToIndexMap;          // 0x18
            hkArray<int>* m_stateToMachineIndex;    // 0x20
            void* m_wildcardTransitionInfoArray;    // 0x28
        };

        virtual ~GlobalTransitionData();

        unsigned int m_referenceCount;      // 0x08
        unsigned int m_memSizeAndFlags;     // 0x0c
        hkArray<StateMachineData> m_stateMachineData;   // 0x10
        hkArray<int> m_unused;              // 0x20
        hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_nodeToMachineIndex;    // 0x30
    };

    const GlobalTransitionData* getGlobalTransitionData() const;
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

namespace
{
    // Resolves a transition record to the state machine that owns its target
    // state. For a global transition the record's target lives in the root
    // graph's global transition table, so the machine and graph are taken from
    // there; otherwise the passed-in machine and graph are returned untouched.
    bool GetMachineAndIDFromTransitionInfo(
        hkbStateMachine& arStateMachine,
        const hkbBehaviorGraph& arRootGraph,
        hkbBehaviorGraph* apLocalBehavior,
        const hkbStateMachine::TransitionInfo& arTransitionInfo,
        BSTTuple<hkbStateMachine*, hkbBehaviorGraph*>& arMachine,
        int& ariToStateID,
        int& ariToNestedID)
    {
        arMachine.first = &arStateMachine;
        arMachine.second = apLocalBehavior;

        const int toStateId = arTransitionInfo.m_toStateId;
        ariToStateID = toStateId;

        if (arTransitionInfo.m_flags.get() & hkbStateMachine::TransitionInfo::FLAG_IS_GLOBAL)
        {
            const int stateIndex = arStateMachine.getStateIndex(toStateId);

            if (arRootGraph.getGlobalTransitionData())
            {
                const hkbBehaviorGraph::GlobalTransitionData* pData = arRootGraph.getGlobalTransitionData();

                // A clone is looked up through the template it came from; a
                // template is its own key.
                const hkbNode* pNodeTemplate = arMachine.first;
                if (pNodeTemplate->m_cloneState == CLONE_STATE_CLONE)
                    pNodeTemplate = arRootGraph.getNodeTemplate(pNodeTemplate);

                const int machineIndex =
                    (int)pData->m_nodeToMachineIndex.getWithDefault((unsigned __int64)pNodeTemplate, (unsigned __int64)-1);

                if (machineIndex >= 0 && machineIndex < pData->m_stateMachineData.getSize())
                {
                    const hkbBehaviorGraph::GlobalTransitionData::StateMachineData* pEntry =
                        &pData->m_stateMachineData[machineIndex];

                    if (pEntry && pEntry->m_stateToMachineIndex)
                    {
                        const int nestedIndex = (*pEntry->m_stateToMachineIndex)[stateIndex];

                        if (nestedIndex != -1)
                        {
                            hkbStateMachine* pNestedMachine = pData->m_stateMachineData[nestedIndex].m_stateMachine;

                            arMachine.second = pData->m_stateMachineData[nestedIndex].m_behaviorGraph;

                            if (pNestedMachine)
                            {
                                arMachine.first = pNestedMachine;
                                ariToNestedID = arTransitionInfo.m_toNestedStateId;
                            }
                        }
                    }
                }
            }
        }

        return arMachine.first != 0;
    }
}
}   // namespace f4m_141708c60

// @f4 0x141708d80
namespace f4m_141708d80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141708d80(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141708d80

// @f4 0x141708e10
namespace f4m_141708e10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141708e10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141708e10

// @f4 0x141708e60
namespace f4m_141708e60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141708e60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141708e60

// @f4 0x141708f10
namespace f4m_141708f10 {
extern "C" void* FUN_14170eb30(void* self);
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_141708f10 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t FUN_141708f10(Cls_141708f10* self, void* src, float value)
{
    void* node = FUN_14170eb30(self);
    if (node != nullptr) {
        FUN_141b41d70(node, src);
        *reinterpret_cast<float*>(static_cast<uint8_t*>(node) + 8) = value;
    }
    return self->count - 1;
}
}   // namespace f4m_141708f10

// @f4 0x141708f70
namespace f4m_141708f70 {
// Eight-byte array element: a float, a 16-bit value and a byte.
struct WeightEntry {
    float weight;     // 0x00
    uint16_t index;   // 0x04
    uint8_t flag;     // 0x06

    WeightEntry(float w, uint16_t i, uint8_t f) : weight(w), index(i), flag(f) {}
};

struct WeightArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141708f70(float weight, uint16_t index, uint8_t flag);
};

// Appends one element built from the arguments; returns its index.
uint32_t WeightArray::FUN_141708f70(float weight, uint16_t index, uint8_t flag)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t slot = AddUninitialized(functor, capacity, sizeof(WeightEntry));
    if (slot != 0xFFFFFFFF)
        new (static_cast<WeightEntry*>(data) + slot) WeightEntry(weight, index, flag);
    return slot;
}
}   // namespace f4m_141708f70
