#include "f4_common.h"

struct hkbCharacter;
struct hkbBehaviorGraph;
struct hkbNode;
struct BindingSet {
    uint8_t unk00[0x40];
    hkbBehaviorGraph* graph;
};
struct hkbVariableBindingSet;
bool FUN_1424b8b90(hkbVariableBindingSet* set, uint16_t index);
bool FUN_1424b3360(hkbBehaviorGraph* graph, uint16_t index, struct hkbGeneratorRef* ref, void* value);
void FUN_14250ee00(BindingSet* bindings, hkbVariableBindingSet** out);

struct hkbGeneratorRef {
    bool FUN_142489ab0();
    bool FUN_14248a810(void* unused);

    uint64_t unk00;
    uint64_t value;
    BindingSet* bindings;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t index;

    hkbBehaviorGraph* GetGraph() const { return bindings->graph; }
};

// True when the reference's variable can be bound.
bool hkbGeneratorRef::FUN_14248a810(void* unused) {
    if (!FUN_142489ab0()) {
        return false;
    }
    if (!bindings || !bindings->graph) {
        return false;
    }
    if (index == 0xffff) {
        return false;
    }
    hkbVariableBindingSet* set;
    FUN_14250ee00(bindings, &set);
    if ((set && FUN_1424b8b90(set, index)) || FUN_1424b3360(GetGraph(), index, this, &value)) {
        return true;
    }
    return false;
}
