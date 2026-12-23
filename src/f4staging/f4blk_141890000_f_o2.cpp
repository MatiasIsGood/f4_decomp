// src/f4staging/f4blk_141890000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14189f050
namespace f4m_14189f050 {
class hkbTransitionEffect : public hkReferencedObject {};
class hkbCondition : public hkReferencedObject {};

class hkbStateMachine {
    struct TimeInterval {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    class TransitionInfo {
    public:
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    static void removeTransitionsToState(int stateId, TransitionInfoArray* transitions);
};

// src: PC_PDB_2019 0x14189f050
void hkbStateMachine::removeTransitionsToState(int stateId, TransitionInfoArray* transitions)
{
    if (transitions) {
        for (int i = 0; i < transitions->m_transitions.getSize();) {
            const TransitionInfo& transition = transitions->m_transitions[i];
            if (transition.m_toStateId == stateId) {
                if (transition.m_transition)
                    transition.m_transition->removeReference();
                if (transition.m_condition)
                    transition.m_condition->removeReference();
                transitions->m_transitions.removeAt(i);
            } else {
                ++i;
            }
        }
    }
}
}   // namespace f4m_14189f050

// @f4 0x14189f1b0
namespace f4m_14189f1b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc0];
    int mc0;
    uint8_t padc4[0x4];
    unsigned char mc8;
    uint8_t padc9[0x7];
    Object2** md0;
    uint8_t padd8[0x8];
    void* me0;
    uint8_t pade8[0x18];
    unsigned char m100;
    uint8_t pad101[0xf];
    unsigned char m110;
    uint8_t pad111[0x1f];
    int m130;
    uint8_t pad134[0x4];
    int m138;
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50;
};

int FUN_14189bb90(void*, int);
void FUN_14189f530(void*, void*, void*);
void FUN_1418a0960(void*, void*);
void FUN_1418a09b0(void*, void*);
void FUN_1418a0a00(void*, int);

void FUN_14189f1b0(Object* apArg1, int apArg2, unsigned char apArg3, void* apArg4)
{
    int idx = FUN_14189bb90(apArg1, apArg2);
    FUN_14189f530(apArg1, apArg1->md0[idx]->m50, &apArg1->m100);
    if (apArg1->me0 != 0)
    {
        FUN_14189f530(apArg1, apArg1->me0, &apArg1->m110);
    }
    if (apArg1->mc8 != 0)
    {
        FUN_1418a09b0(apArg1, apArg4);
    }
    if (apArg3 != 0)
    {
        apArg1->m138 = apArg2;
    }
    else
    {
        apArg1->m138 = apArg1->mc0;
    }
    FUN_1418a0a00(apArg1, apArg2);
    apArg1->m130 = 0;
    FUN_1418a0960(apArg1, apArg4);
}
}   // namespace f4m_14189f1b0

// @f4 0x14189f280
namespace f4m_14189f280 {
struct Rec72 {
  int m_a0, m_a1;
  int m_b0, m_b1;
  int m_c0, m_c1;
  int m_d0, m_d1;
  hkReferencedObject *m_p;
  hkReferencedObject *m_q;
  int m_i;
  int m_j;
  long long m_e;
  int m_f;
};
// src: PC_PDB_2019 0x14189f280
Rec72 *FUN_14189f280(void *unused, int i, int j, hkReferencedObject *p, hkReferencedObject *q,
                     hkArray<Rec72> &arr) {
  Rec72 t;
  t.m_p = p;
  t.m_q = q;
  t.m_i = i;
  t.m_e = 0;
  t.m_j = j;
  t.m_f = 0;
  t.m_d0 = t.m_d1 = 0;
  t.m_b0 = t.m_b1 = 0;
  t.m_c0 = t.m_c1 = -1;
  t.m_a0 = t.m_a1 = -1;
  arr.pushBack(t);
  Rec72 &r = arr[arr.getSize() - 1];
  if (p) p->addReference();
  if (q) q->addReference();
  return &r;
}
}   // namespace f4m_14189f280

// @f4 0x14189f3c0
namespace f4m_14189f3c0 {
// src: PDB 1.10.155

class hkbStateMachine
{
public:
    struct TransitionInfo
    {
        hkUint32 m_eventId;               // 0x00
        hkUint32 m_toStateId;             // 0x04
        hkUint32 m_fromStateId;           // 0x08
        hkUint32 m_flags;                 // 0x0C
        hkUint32 m_toNestedStateId;       // 0x10
        hkUint32 m_fromNestedStateId;     // 0x14
        hkUint32 m_priority;              // 0x18
        hkUint32 m_unused1C;              // 0x1C
        hkReferencedObject* m_transition; // 0x20
        hkReferencedObject* m_condition;  // 0x28
        hkUint32 m_fromId;                // 0x30
        hkUint32 m_toId;                  // 0x34
        hkUint32 m_unused38;              // 0x38
        hkUint32 m_unused3C;              // 0x3C
        hkUint32 m_unused40;              // 0x40
        hkUint32 m_unused44;              // 0x44
    };

    void removeTransitionInternal(int fromStateId, int toStateId, bool preserveOrder,
                                  hkArray<TransitionInfo>& transitions);
};

void hkbStateMachine::removeTransitionInternal(int fromStateId, int toStateId, bool preserveOrder,
                                               hkArray<TransitionInfo>& transitions)
{
    for (int i = 0; i < transitions.getSize(); ++i)
    {
        TransitionInfo& transitionInfo = transitions[i];
        if (transitionInfo.m_fromId == fromStateId && transitionInfo.m_toId == toStateId)
        {
            if (transitionInfo.m_transition)
            {
                transitionInfo.m_transition->removeReference();
            }
            if (transitionInfo.m_condition)
            {
                transitionInfo.m_condition->removeReference();
            }

            if (preserveOrder)
            {
                transitions.removeAtAndCopy(i);
            }
            else
            {
                transitions.removeAt(i);
            }
            break;
        }
    }
}
}   // namespace f4m_14189f3c0

// @f4 0x14189f530
namespace f4m_14189f530 {
struct TimeInterval {
    int enterEventId, exitEventId;
    float enterTime, exitTime;
};

struct TransitionInfo {
    TimeInterval triggerInterval, initiateInterval;
    void* transitionEffect;
    void* condition;
    int eventId, toStateId, fromNestedStateId, toNestedStateId;
    short priority;
    unsigned short flags;
};

template<class T> struct StateArray {
    T* data;
    int size, capacityAndFlags;
};

struct TransitionInfoArray {
    void* vtable;
    unsigned short memorySize, referenceCount;
    StateArray<TransitionInfo> transitions;
    bool hasEventlessTransitions, hasTimeBoundedTransitions;
};

class hkbStateMachine {
public:
    void initTransitionIntervals(const TransitionInfoArray*, StateArray<unsigned char>&);
};

// src: PC_PDB_2019 0x14189f530
void hkbStateMachine::initTransitionIntervals(const TransitionInfoArray* transitions, StateArray<unsigned char>& flags)
{
    if (!transitions)
        return;
    const int count = transitions->transitions.size;
    for (int i = 0; i < count; ++i) {
        const TransitionInfo& entry = transitions->transitions.data[i];
        unsigned char active = 0;
        if (entry.flags & 2) {
            active &= ~2;
            if (entry.initiateInterval.enterEventId == -1) {
                if (entry.initiateInterval.exitEventId != -1) active |= 2;
                else if (entry.initiateInterval.enterTime <= 0.0f) active |= 2;
            }
        }
        if (entry.flags & 1) {
            active &= ~1;
            if (entry.triggerInterval.enterEventId == -1) {
                if (entry.triggerInterval.exitEventId != -1) active |= 1;
                else if (entry.triggerInterval.enterTime <= 0.0f) active |= 1;
            }
        }
        flags.data[i] = active;
    }
}
}   // namespace f4m_14189f530

// @f4 0x14189f8a0
namespace f4m_14189f8a0 {
struct Object_14189f8a0
{
    char pad00[0x50];
    void* value50;
};

struct Table_14189f8a0
{
    char pad00[0xd0];
    Object_14189f8a0** entries;
    char padD8[0x8];
    void* secondE0;
    char padE8[0x18];
    char first100[0x10];
    char second110[0x10];
    char pad120[0x24];
    uint16_t index144;
};

void FUN_14189f7a0(Table_14189f8a0* table, float value, void* entry, void* target);

void FUN_14189f8a0(Table_14189f8a0* table, float value)
{
    uint16_t index = table->index144 >> 1;
    Object_14189f8a0* entry = table->entries[index];
    FUN_14189f7a0(table, value, entry->value50, table->first100);

    if (table->secondE0 != 0)
        FUN_14189f7a0(table, value, table->secondE0, table->second110);
}
}   // namespace f4m_14189f8a0

// @f4 0x14189f910
namespace f4m_14189f910 {
struct hkbStateMachineTransitionInfo_14189f910
{
    int enterEventId0;
    int exitEventId0;
    uint8_t pad08[8];
    int enterEventId1;
    int exitEventId1;
    uint8_t pad18[0x2a];
    uint8_t flags;
    uint8_t pad43[5];
};

struct hkbStateMachineTransitionInfoArray_14189f910
{
    uint8_t pad00[0x10];
    hkbStateMachineTransitionInfo_14189f910* data;
    int size;
};

struct hkByteArray_14189f910
{
    uint8_t* data;
    int size;
    int capacityAndFlags;
};

class hkbStateMachine_89f910
{
public:
    void updateTransitionIntervalsForEvent(int eventId, hkbStateMachineTransitionInfoArray_14189f910 const* transitions, hkByteArray_14189f910& flags);
};

// src: PC_PDB_2019 0x14189f910
void hkbStateMachine_89f910::updateTransitionIntervalsForEvent(int eventId, hkbStateMachineTransitionInfoArray_14189f910 const* transitions, hkByteArray_14189f910& flags)
{
    if (!transitions)
        return;

    int count = transitions->size;
    for (int index = 0; index < count; ++index)
    {
        const hkbStateMachineTransitionInfo_14189f910& transition = transitions->data[index];
        uint8_t& flag = flags.data[index];

        if (transition.flags & 2)
        {
            uint8_t mask = static_cast<uint8_t>(transition.enterEventId1 != eventId);
            flag |= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) & 2);

            mask = static_cast<uint8_t>(transition.exitEventId1 == eventId);
            flag &= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) | 0xfd);
        }

        if (transition.flags & 1)
        {
            uint8_t mask = static_cast<uint8_t>(transition.enterEventId0 != eventId);
            flag |= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) & 1);

            mask = static_cast<uint8_t>(transition.exitEventId0 == eventId);
            flag &= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) | 0xfe);
        }
    }
}
}   // namespace f4m_14189f910

// @f4 0x14189f9b0
namespace f4m_14189f9b0 {
struct Object_14189f9b0
{
    char pad00[0x50];
    void* value50;
};

struct Owner_14189f9b0
{
    char pad000[0xd0];
    Object_14189f9b0** table0d0;
    char pad0d8[0x8];
    void* field0e0;
    char pad0e8[0x18];
    char payload100[0x10];
    char payload110[0x10];
    char pad120[0x24];
    uint16_t index144;
};

void FUN_14189f910(void* owner, int value, void* entry, void* target);

void FUN_14189f9b0(Owner_14189f9b0* owner, int value)
{
    uint32_t index = owner->index144 >> 1;
    Object_14189f9b0* entry = owner->table0d0[index];
    FUN_14189f910(owner, value, entry->value50, &owner->payload100);

    if (owner->field0e0 != 0)
        FUN_14189f910(owner, value, owner->field0e0, &owner->payload110);
}
}   // namespace f4m_14189f9b0

// @f4 0x14189fcc0
namespace f4m_14189fcc0 {
class hkbBehaviorGraphData;
class hkbCharacterSetup;
class hkbEventPayload;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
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

class hkbVariableValue
{
public:
    int m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

// Member names and extents follow the executable's class reflection.
class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*> m_recentlyCreatedClones;
    void* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<int> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

static_assert(sizeof(hkbGenerator) == 0x88, "Generator layout");
static_assert(offsetof(hkbVariableValueSet, m_wordVariableValues) == 0x10, "Word variable array");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");
static_assert(offsetof(hkbBehaviorGraph, m_internalToRootVariableIdMap) == 0x178, "Root variable ID map");
static_assert(offsetof(hkbCharacter, m_behaviorGraph) == 0x80, "Character behavior graph");

class hkbStateMachineStateIdSelector;

class hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    const hkbNode* m_sender;
};

class hkbStateMachine : public hkbGenerator
{
    void setSyncVariable(const hkbContext& context, int stateId);

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbStateMachineStateIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
};

// src: PC_PDB_2019 0x14189fcc0
void hkbStateMachine::setSyncVariable(const hkbContext& context, int stateId)
{
    if (m_syncVariableIndex == -1)
        return;

    const int rootId = context.m_behavior->m_internalToRootVariableIdMap[m_syncVariableIndex];
    hkbBehaviorGraph* root = context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph.val();
    root->m_variableValueSet->m_wordVariableValues[rootId].m_value = stateId;
}
}   // namespace f4m_14189fcc0

// @f4 0x14189fd10
namespace f4m_14189fd10 {
// src: PC_PDB_2019 0x14189fd10
// hkbStateMachine::getNestedStateMachineTemplate

class hkbStateMachine;

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        hkbStateMachine* m_stateMachine;    // 0x00
    };
};

class hkbStateMachine
{
private:
    hkbStateMachine* getNestedStateMachineTemplate(const hkbBehaviorGraph& behaviorGraph, int stateIndex);
    const hkbBehaviorGraph::StateMachineInfo* getNestedStateMachineInfo(const hkbBehaviorGraph& behaviorGraph, int stateIndex);
};

hkbStateMachine* hkbStateMachine::getNestedStateMachineTemplate(const hkbBehaviorGraph& behaviorGraph, int stateIndex)
{
    const hkbBehaviorGraph::StateMachineInfo* info = getNestedStateMachineInfo(behaviorGraph, stateIndex);
    if (info)
        return info->m_stateMachine;
    return 0;
}
}   // namespace f4m_14189fd10

// @f4 0x14189fd40
namespace f4m_14189fd40 {
typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename KEY>
struct hkMapOperations
{
};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1416dc990
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hkbNode
{
public:
    void* vtable;
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkArray<int>* unk20;
        hkUint64 unk28;
    };

    class GlobalTransitionData
    {
    public:
        hkUint64 unk00;
        hkUint64 unk08;
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkUint64 unk20;
        hkUint64 unk28;
        hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> > m_nodeToIndexMap;
    };

    // src: PC_PDB_2019 0x14173df20
    const GlobalTransitionData* getGlobalTransitionData() const;
    // src: PC_PDB_2019 0x14173dbe0
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

class hkbStateMachine : public hkbGenerator
{
private:
    const hkbBehaviorGraph::StateMachineInfo* getNestedStateMachineInfo(const hkbBehaviorGraph& graph, int stateIndex);
};

// src: PC_PDB_2019 0x14189fd40
const hkbBehaviorGraph::StateMachineInfo* hkbStateMachine::getNestedStateMachineInfo(const hkbBehaviorGraph& graph, int stateIndex)
{
    if (graph.getGlobalTransitionData())
    {
        const hkbBehaviorGraph::GlobalTransitionData* data = graph.getGlobalTransitionData();
        int index = (int)data->m_nodeToIndexMap.getWithDefault((hkUlong)graph.getNodeTemplate(this), (hkUint64)-1);
        if (index >= 0)
        {
            const hkArray<int>* stateIndices = data->m_stateMachineInfos.m_data[index].unk20;
            if (stateIndices)
            {
                int nestedIndex = stateIndices->m_data[stateIndex];
                if (nestedIndex != -1)
                {
                    return &data->m_stateMachineInfos.m_data[nestedIndex];
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_14189fd40

// @f4 0x14189fdf0
namespace f4m_14189fdf0 {
// src: PC_PDB_2019 0x14189fdf0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_14189fdf0(uint8_t* self)
{
    if (((int32_t)*(uint32_t*)(self + 0xf8) > 0)) {
        return (uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xf0) + ((uint64_t)(int64_t)(int32_t)(*(uint32_t*)(self + 0xf8) - 1) + ((uint64_t)(int64_t)(int32_t)(*(uint32_t*)(self + 0xf8) - 1) * (uint64_t)4)) * 8));
    } else {
        return (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xd0) + ((uint64_t)(uint32_t)*(uint16_t*)(self + 0x144) >> (uint8_t)0x1) * 8)) + 0x58);
    }
}
}   // namespace f4m_14189fdf0
