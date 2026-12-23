#include "f4_common.h"

class BSExtraData;
class ExtraDataList;
class MemoryManager;
void FUN_1400985d0(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
};
class MemoryManager {
    friend void ::FUN_1400985d0(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_1400bf040(uint8_t *);
void FUN_1400bf120(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1400985d0(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    uint8_t *this_00;
    uint8_t *this_01;

    MemoryContextScope ctx0(0x5e);
    this_00 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData(0x88)));
    if (this_00 == (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_01 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x38, 0, false)));
        if (this_01 != (uint8_t *)0x0) {
            this_00 = (uint8_t *)FUN_1400bf040(this_01);
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(this_00));
    }
    FUN_1400bf120((uint8_t *)this_00,a1,a2,a3);
    return;
}
