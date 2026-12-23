#include "f4_common.h"
#include <string.h>

extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine heap.  src: modding community (MemoryManager)
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline void* operator new[](size_t size, MemoryManager& manager)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, 0, false);
}

inline void operator delete[](void* block, MemoryManager& manager)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&manager, &DAT_1438cce00);
    }
    manager.Deallocate(block, false);
}

struct Unknown1401406e0ContextScope {
    Unknown1401406e0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1401406e0ContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class Unknown1401406e0Item;

class Unknown1401406e0 {
public:
    void* unk00;
    uint8_t unk08;
    uint8_t unk09;
    Unknown1401406e0Item** unk10;

    void FUN_1401406e0(uint32_t index);
};

// Removes the entry at index from the pointer array, reallocating the array one smaller.
void Unknown1401406e0::FUN_1401406e0(uint32_t index)
{
    Unknown1401406e0ContextScope context(0x62);
    if (index < unk09) {
        if (unk09 == 1) {
            Unknown1401406e0Item** old = unk10;
            unk09 = 0;
            operator delete[](old, DAT_1438cc980);
            unk10 = nullptr;
        } else {
            --unk09;
            Unknown1401406e0Item** items = new (DAT_1438cc980) Unknown1401406e0Item*[unk09];
            int32_t before = index;
            if (before > 0) {
                memcpy(items, unk10, before * sizeof(Unknown1401406e0Item*));
            }
            int32_t after = unk09 - index;
            if (after > 0) {
                memcpy(&items[index], &unk10[index + 1], after * sizeof(Unknown1401406e0Item*));
            }
            operator delete[](unk10, DAT_1438cc980);
            unk10 = items;
        }
    }
}

