#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class MemoryManager;
void FUN_1400b4c40(uint8_t *self, vfunc_t *a1,uint8_t *a2);
class MemoryManager {
    friend void ::FUN_1400b4c40(uint8_t *self, vfunc_t *a1,uint8_t *a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1400b4c40(uint8_t *self, vfunc_t *a1,uint8_t *a2)
{
    int64_t v1;
    uint8_t *this_00;

    if (*(int64_t *)(self + 8) != 0) {
        do {
            v1 = *(int64_t *)(*(int64_t *)(self + 8) + 8);
            *(uint64_t *)(*(int64_t *)(self + 8) + 8) = 0;
            if (a1 != (vfunc_t *)0x0) {
                (*(vfunc_t *)(a1))(*(uint8_t **)(self + 8),a2);
            }
            else {
                this_00 = *(uint8_t **)(self + 8);
                if (this_00 != (uint8_t *)0x0) {
                    FUN_1400b4c40(this_00,(vfunc_t *)0x0,(uint8_t *)0x0);
                    if (DAT_1438cce00 != 2) {
                        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                    }
                    ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
                }
            }
            *(int64_t *)(self + 8) = v1;
        } while (v1 != 0);
        *(uint32_t *)self = 0;
        return;
    }
    *(uint32_t *)self = 0;
    return;
}
