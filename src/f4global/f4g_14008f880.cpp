#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

class BSExtraData;
class ExtraDataList;
class MemoryManager;
class TESActorBase;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    bool RemoveExtra(unsigned char);
    void SetLeveledCreature(::TESActorBase * apOriginalBase, ::TESActorBase ** appTemplateA);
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

uint64_t FUN_1400b80f0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14008f880
void ExtraDataList::SetLeveledCreature(::TESActorBase * apOriginalBase, ::TESActorBase ** appTemplateA)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apOriginalBase;
    uint8_t ** a2 = (uint8_t **)appTemplateA;
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    if (!((a1 == (uint8_t *)0x0) || (a2 == (uint8_t **)0x0))) {
        v2 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('-')));
        if (v2 == (uint8_t *)0x0) {
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x88, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v2 = (uint8_t *)FUN_1400b80f0(this_00);
            }
            else {
                v2 = (uint8_t *)0x0;
            }
            ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(v2));
        }
        *(uint8_t **)(v2 + 0x18) = a1;
        memcpy_s(v2 + 0x20,0x68,a2,0x68);
    }
    else {
        ((::ExtraDataList *)(self))->RemoveExtra('-');
    }
    return;
}
