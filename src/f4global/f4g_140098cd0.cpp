#include "f4_common.h"

class BSExtraData;
class ExtraDataList;
class ExtraPromotedRef;
class MemoryManager;
class TESForm;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    void AddPromotedRefOwner(::TESForm * apOwner);
};
class ExtraPromotedRef {
public:
    void AddOwner(::TESForm *);
};
class MemoryManager {
    friend class ::ExtraDataList;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_1400c0470(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140098cd0
void ExtraDataList::AddPromotedRefOwner(::TESForm * apOwner)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apOwner;
    uint8_t *this_00;
    uint8_t *this_01;

    MemoryContextScope ctx0(0x5e);
    this_00 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData(0x8c)));
    if (this_00 == (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_01 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x30, 0, false)));
        if (this_01 != (uint8_t *)0x0) {
            this_00 = (uint8_t *)FUN_1400c0470(this_01);
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(this_00));
    }
    ((::ExtraPromotedRef *)((uint8_t *)this_00))->AddOwner((::TESForm *)(a1));
    return;
}
