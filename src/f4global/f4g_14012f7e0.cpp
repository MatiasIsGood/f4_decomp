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

struct Unknown14012f7e0ContextScope {
    Unknown14012f7e0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown14012f7e0ContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class Unknown14012f7e0Item {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    char unk70[8];
};

struct Unknown14012f7e0ItemNode {
    Unknown14012f7e0Item* item;
    Unknown14012f7e0ItemNode* next;
};

struct Unknown14012f7e0NameNode {
    const char* item;
    Unknown14012f7e0NameNode* next;
};

class Unknown14012f7e0 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    Unknown14012f7e0NameNode unk338;
    uint64_t unk348;
    uint64_t unk350;
    uint32_t unk358;
    uint32_t unk35C;
    Unknown14012f7e0Item** unk360;

    bool FUN_14012f7e0(Unknown14012f7e0ItemNode* items);
};

bool Unknown14012f7e0::FUN_14012f7e0(Unknown14012f7e0ItemNode* items)
{
    Unknown14012f7e0ContextScope context(0x61);
    Unknown14012f7e0NameNode* names = &unk338;
    uint32_t count = unk358;
    if (unk360) {
        operator delete[](unk360, DAT_1438cc980);
    }
    unk360 = nullptr;
    if (!count) {
        return true;
    }
    Unknown14012f7e0Item** found = new (DAT_1438cc980) Unknown14012f7e0Item*[count];
    uint32_t index = 0;
    bool result = true;
    unk360 = found;
    for (; names && names->item; names = names->next, ++index) {
        Unknown14012f7e0ItemNode* node = items;
        while (node && node->item) {
            Unknown14012f7e0Item* item = node->item;
            if (!_stricmp(names->item, item->unk70)) {
                found[index] = item;
                break;
            }
            node = node->next;
            if (!node || !node->item) {
                found[index] = nullptr;
                result = false;
            }
        }
    }
    return result;
}
