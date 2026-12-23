#include "f4_common.h"
#include <string.h>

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

extern int32_t DAT_1436d9b50;
extern int32_t DAT_1436d4888;

struct SlotCache {
    void FUN_1400fce20();

    uint8_t unk00[0x68];
    void** slots;
};

// Reallocates the slot table for the current grid size.
void SlotCache::FUN_1400fce20() {
    void** old = slots;
    if (old) {
        GetMemoryManager().Deallocate(old, false);
    }
    uint32_t needed = (DAT_1436d9b50 + 4) * DAT_1436d9b50 + 2;
    if (static_cast<uint32_t>(DAT_1436d4888) < needed) {
        DAT_1436d4888 = needed;
    }
    if (DAT_1436d4888) {
        slots = new void*[DAT_1436d4888];
        memset(slots, 0, DAT_1436d4888 * sizeof(void*));
    }
}
