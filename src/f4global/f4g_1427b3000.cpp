#include "f4_common.h"

class MemoryManager;
void FUN_1427b3000(uint8_t *self,uint8_t *a1,uint8_t *a2);
class MemoryManager {
    friend void ::FUN_1427b3000(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

int FUN_1428a4520(uint8_t *);
uint64_t FUN_1428a7b40(uint8_t *, uint8_t *, int, uint64_t);
uint8_t FUN_1428a9020(uint8_t *, uint64_t);
uint8_t FUN_1428af450();

void FUN_1427b3000(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    int v1;
    uint8_t *v2;
    uint64_t v3;
    uint8_t s28 [32];

    FUN_1428af450();
    v1 = FUN_1428a4520(a1);
    if (v1 > *(int *)(self + 0x19030)) {
        if (*(int64_t *)(self + 0x19028) != 0) {
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(*(uint8_t **)(self + 0x19028)), true);
        }
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate((int64_t)v1 << 2, 0x10, true)));
        *(uint8_t **)(self + 0x19028) = v2;
        v3 = FUN_1428a7b40(s28,v2,v1,0);
        FUN_1428a9020(self + 0x19008,v3);
    }
    *(int *)(self + 0x19030) = v1;
    *(uint8_t **)(self + 0x19000) = a2;
    return;
}
