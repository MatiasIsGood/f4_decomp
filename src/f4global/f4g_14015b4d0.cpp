#include "f4_common.h"

class MemoryManager;
void FUN_14015b4d0(uint8_t *self);
class MemoryManager {
    friend void ::FUN_14015b4d0(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_14007e940(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_14015b4d0(uint8_t *self)
{
    uint8_t *this_00;

    MemoryContextScope ctx0(0x62);
    this_00 = *(uint8_t **)(self + 8);
    if (this_00 != (uint8_t *)0x0) {
        FUN_14007e940(this_00);
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
    }
    return;
}
