#include "f4_common.h"

class BSExtraData;
class ExtraDataList;
class ExtraRunOncePacks;
class MemoryManager;
class TESPackage;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    void SetRunOnceExtraPackage(::TESPackage * apPack, char acDay);
};
class ExtraRunOncePacks {
public:
    void AddRunOncePack(::TESPackage *, char);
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

uint64_t FUN_1400b9740(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140088970
void ExtraDataList::SetRunOnceExtraPackage(::TESPackage * apPack, char acDay)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apPack;
    uint8_t *this_00;
    uint8_t *this_01;

    MemoryContextScope ctx0(0x5e);
    this_00 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('\x1b')));
    if (this_00 == (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_01 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
        if (this_01 != (uint8_t *)0x0) {
            this_00 = (uint8_t *)FUN_1400b9740(this_01);
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(this_00));
    }
    ((::ExtraRunOncePacks *)((uint8_t *)this_00))->AddRunOncePack((::TESPackage *)(a1), acDay);
    return;
}
