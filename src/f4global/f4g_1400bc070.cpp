#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class ExtraLitWaterRefs;
class MemoryManager;
class ExtraLitWaterRefs {
public:
    void ClearReferenceData();
};
class MemoryManager {
    friend class ::ExtraLitWaterRefs;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_1400b4b70(uint8_t *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1400bc070
void ExtraLitWaterRefs::ClearReferenceData()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = *(int64_t *)(self + 0x20);
    while (v2 != 0) {
        v2 = *(int64_t *)(*(int64_t *)(self + 0x20) + 8);
        *(uint64_t *)(*(int64_t *)(self + 0x20) + 8) = 0;
        this_00 = *(uint8_t **)(self + 0x20);
        if (this_00 != (uint8_t *)0x0) {
            FUN_1400b4b70(this_00,(vfunc_t *)0x0, (uint8_t *)0x0);
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
        *(int64_t *)(self + 0x20) = v2;
    }
    *(uint64_t *)(self + 0x18) = 0;
    return;
}
