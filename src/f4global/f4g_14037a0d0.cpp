#include "f4_common.h"

class BGSLoadedReferenceCollection;
class MemoryManager;
class BGSLoadedReferenceCollection {
public:
    static void Create();
};
class MemoryManager {
    friend class ::BGSLoadedReferenceCollection;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_1459d64c8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint64_t FUN_140379e30(uint8_t *);

// src: PC_PDB_2019 0x14037a0d0
void BGSLoadedReferenceCollection::Create()
{
    struct { uint32_t v; } w_v1;
    uint8_t *self;
    bool v3;

    v3 = DAT_1438cce00 != 2;
    w_v1.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x2d8, 0, false)));
    if (self != (uint8_t *)0x0) {
        DAT_1459d64c8 = FUN_140379e30(self);
        DAT_146a8c9c0 = w_v1.v;
        return;
    }
    DAT_146a8c9c0 = w_v1.v;
    DAT_1459d64c8 = 0;
    return;
}
