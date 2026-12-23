#include "f4_common.h"
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager {
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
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

struct Owner;

#pragma pack(push, 4)
struct WeightSlot {
    WeightSlot() : weight(-1.0f), first(0), second(0) {}
    ~WeightSlot();

    float weight;
    void* first;
    void* second;
};
#pragma pack(pop)

void FUN_141c2d750(WeightSlot* slot, Owner* owner);

// Allocates count slots and binds each to the owner.
WeightSlot* FUN_141c4e480(Owner* owner, uint32_t count) {
    WeightSlot* slots = new WeightSlot[count];
    for (uint32_t i = 0; i < count; ++i) {
        FUN_141c2d750(&slots[i], owner);
    }
    return slots;
}
