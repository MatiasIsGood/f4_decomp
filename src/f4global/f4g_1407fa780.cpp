#include "f4_common.h"

class BGSLocation;
class BGSStoryTeller;
class TES;
class BGSStoryTeller {
public:
    void RunStartUpQuests();
};
class TES {
public:
    void ShowLoadingMenu(::BGSLocation *, bool, bool);
};

extern uint64_t DAT_1458cf080;
extern uint8_t * DAT_145aa4288;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_1407fc4c0(uint64_t, uint64_t, uint8_t * *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1407fa780
void BGSStoryTeller::RunStartUpQuests()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *home_8;

    MemoryContextScope ctx0(0x6c);
    if (self[0xd0] == (uint8_t)0x0) {
        ((::TES *)(DAT_145aa4288))->ShowLoadingMenu((::BGSLocation *)((uint8_t *)0x0), false, false);
        home_8 = self;
        FUN_1407fc4c0(DAT_1458cf080,0x50,&home_8);
        self[0xd0] = (uint8_t)0x1;
    }
    return;
}
