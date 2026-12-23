#include "f4_common.h"
#include <intrin.h>

class MemoryManager;
void FUN_141b8e460(uint8_t *self, uint8_t *a1);
class MemoryManager {
    friend void ::FUN_141b8e460(uint8_t *self, uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142e134d8;
extern uint8_t DAT_142e14168;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t * FUN_1401b66d0(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_141b8e460(uint8_t *self, uint8_t *a1)
{
    int *v2;
    uint8_t *v3;
    bool v5;

    v5 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(9);
    if (v5) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v3 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
    if (v3 != (uint8_t *)0x0) {
        *(uint8_t ***)v3 = (uint8_t **)(&DAT_142e134d8);
        *(uint32_t *)(v3 + 8) = *(uint32_t *)(self + 8);
        *(uint32_t *)(v3 + 0xc) = *(uint32_t *)(self + 0xc) & 1;
        *(uint8_t ***)v3 = (uint8_t **)(&DAT_142e14168);
        *(uint64_t *)(v3 + 0x10) = *(uint64_t *)(self + 0x10);
        v2 = *(int **)(self + 0x10);
        if (v2 != (int *)0x0) {
            _InterlockedIncrement((long *)&*v2);
        }
        *(uint64_t *)(v3 + 0x18) = 0;
    }
    FUN_1401b66d0(a1,v3);
    return;
}
