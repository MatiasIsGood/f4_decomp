#include "f4_common.h"

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager {
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct PackageGroup;

struct PackageNode {
    uint64_t unk00;
    uint64_t unk08;
    PackageGroup* group;
};

struct PackageGroup {
    void FUN_1410cb9e0(PackageNode* node);

    uint8_t unk00[0x18];
    PackageNode** nodes;
    uint32_t capacity;
};

// Starts the group with node as its only member.
void PackageGroup::FUN_1410cb9e0(PackageNode* node) {
    uint32_t count = 1;
    capacity = count;
    nodes = new PackageNode*[count];
    nodes[0] = node;
    node->group = this;
}
