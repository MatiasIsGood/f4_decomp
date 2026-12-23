#include "f4_common.h"

class BSExtraData;
class ExtraDataList;
class ExtraLock;
class MemoryManager;
struct REFR_LOCK;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    ::ExtraLock * SetLockPtr(::REFR_LOCK * apLock);
};
class MemoryManager {
    friend class ::ExtraDataList;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_1400b7fe0(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1400862a0
::ExtraLock * ExtraDataList::SetLockPtr(::REFR_LOCK * apLock)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLock;
    uint8_t *v2;
    uint8_t *v3;

    MemoryContextScope ctx0(0x5e);
    v3 = (uint8_t *)((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('*')));
    if (v3 != (uint8_t *)0x0) {
        v2 = *(uint8_t **)(v3 + 0x18);
        if (v2 != a1) {
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
            *(uint8_t **)(v3 + 0x18) = a1;
        }
    }
    else {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        v3 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
        if (v3 != (uint8_t *)0x0) {
            v3 = (uint8_t *)FUN_1400b7fe0(v3,a1);
        }
        else {
            v3 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)((uint8_t *)v3));
    }
    return (::ExtraLock *)(v3);
}
