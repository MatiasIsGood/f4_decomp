#include "f4_common.h"

class BSExtraData;
class ExtraDataList;
class MemoryManager;
uint8_t * FUN_1400860e0(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
};
class MemoryManager {
    friend uint8_t * ::FUN_1400860e0(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t * FUN_1400acad0(uint8_t *, uint8_t *);
uint64_t FUN_1400b7b10(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * FUN_1400860e0(uint8_t *self,uint8_t *a1)
{
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('\x11')));
    if (v2 != (uint8_t *)0x0) {
        FUN_1400acad0((uint8_t *)(v2 + 0x18), (uint8_t *)a1);
    }
    else {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v2 = (uint8_t *)FUN_1400b7b10(this_00,a1);
        }
        else {
            v2 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(v2));
    }
    return (uint8_t *)v2;
}
