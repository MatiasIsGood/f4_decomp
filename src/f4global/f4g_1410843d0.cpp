#include "f4_common.h"

class CombatManager;
class MemoryManager;
class CombatManager {
public:
    void ClearData();
};
class MemoryManager {
    friend class ::CombatManager;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d3478;
extern uint64_t DAT_1459da200;
extern uint8_t * DAT_145a5c770;
extern uint64_t DAT_145a5c978;
extern uint8_t * DAT_145a5cd58;
extern uint8_t * DAT_145ad73f0;
extern int64_t DAT_145ad8330;
extern uint8_t * DAT_145ad8390;
void FUN_1408bf9f0(uint8_t *);
void FUN_141001480(uint8_t *);
void FUN_141004eb0(uint8_t *);
void FUN_141025910(uint8_t *);
void FUN_14106b680(uint8_t *);
void FUN_1410887d0(uint8_t *);
void FUN_141089dc0(uint8_t *, int64_t *);
void FUN_141095320(uint8_t *);
void FUN_1410a7ab0(uint8_t *);
void FUN_1411de8d0(uint8_t *);

// src: PC_PDB_2019 0x1410843d0
void CombatManager::ClearData()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    int64_t v1;
    uint8_t *v2;
    uint8_t *this_01;
    uint16_t v4;
    int v5;
    uint32_t v6;
    uint32_t *v7;
    uint32_t home_8 [2];

    for (v6 = 0; v6 < *(uint16_t *)(self + 0x1a); v6++) {
        this_00 = (*(uint8_t ***)(self + 0x10))[v6];
        if (this_00 != (uint8_t *)0x0) {
            FUN_141025910(this_00);
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
    }
    for (v4 = 0; v4 < *(uint16_t *)(self + 0x1a); v4++) {
        (*(uint64_t **)(self + 0x10))[v4] = 0;
    }
    *(uint32_t *)(self + 0x1a) = 0;
    if (DAT_145ad73f0 != (uint8_t *)0x0) {
        FUN_141004eb0(DAT_145ad73f0);
        DAT_145ad73f0 = (uint8_t *)0x0;
    }
    if (DAT_1458d3478 != (uint8_t *)0x0) {
        FUN_1410a7ab0(DAT_1458d3478);
        DAT_1458d3478 = (uint8_t *)0x0;
    }
    if (DAT_145ad8390 != (uint8_t *)0x0) {
        FUN_141095320(DAT_145ad8390);
        DAT_145ad8390 = (uint8_t *)0x0;
    }
    if (DAT_145a5cd58 != (uint8_t *)0x0) {
        FUN_1408bf9f0(DAT_145a5cd58);
        DAT_145a5cd58 = (uint8_t *)0x0;
    }
    DAT_145a5c978 = 0;
    if (DAT_145ad8330 != 0) {
        FUN_14106b680 ((uint8_t *)(DAT_145ad8330 + 0x10));
        DAT_145ad8330 = 0;
    }
    DAT_1459da200 = 0;
    if (DAT_145a5c770 != (uint8_t *)0x0) {
        FUN_1411de8d0(DAT_145a5c770);
        DAT_145a5c770 = (uint8_t *)0x0;
    }
    v1 = *(int64_t *)(self + 0x20);
    v7 = *(uint32_t **)(v1 + 0x28);
    if (v7 != (uint32_t *)0x0) {
        v5 = *(int *)(v1 + 0xc);
        while (v5 != 0) {
            v5 = v5 + -1;
            if (*(int64_t *)(v7 + 4) != 0) {
                home_8[0] = *v7;
                FUN_141089dc0((uint8_t *)home_8, (int64_t *)(v7 + 2));
                *(uint64_t *)(v7 + 4) = 0;
            }
            v7 = v7 + 6;
        }
    }
    else {
        *(uint32_t *)(v1 + 0xc) = 0;
    }
    *(uint32_t *)(v1 + 0x10) = *(uint32_t *)(v1 + 0xc);
    *(uint32_t *)(v1 + 0x14) = *(uint32_t *)(v1 + 0xc);
    v2 = *(uint8_t **)(self + 0x20);
    if (v2 != (uint8_t *)0x0) {
        FUN_1410887d0 ((uint8_t *)((int64_t)v2 + 8));
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
    }
    this_01 = *(uint8_t **)(self + 0x28);
    *(uint64_t *)(self + 0x20) = 0;
    if (this_01 != (uint8_t *)0x0) {
        FUN_141001480(this_01);
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_01), false);
    }
    *(uint64_t *)(self + 0x28) = 0;
    return;
}
