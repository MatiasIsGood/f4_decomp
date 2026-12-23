#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BSExtraData;
class BSReadWriteLock;
class BaseExtraList;
class ExtraDataList;
class ExtraPromotedRef;
class TESForm;
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class BaseExtraList {
public:
    ::BSExtraData * UnlinkExtra(unsigned char);
};
class ExtraDataList {
public:
    ::BSExtraData * GetExtraData(unsigned char) const;
    bool RemovePromotedRefOwner(::TESForm * apOwner);
};
class ExtraPromotedRef {
public:
    void RemoveOwner(::TESForm *);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140098db0
bool ExtraDataList::RemovePromotedRefOwner(::TESForm * apOwner)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apOwner;
    uint8_t *this_00;
    bool v2;
    uint8_t *v3;

    MemoryContextScope ctx0(0x5e);
    v3 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData(0x8c)));
    if (v3 != (uint8_t *)0x0) {
        ((::ExtraPromotedRef *)((uint8_t *)v3))->RemoveOwner((::TESForm *)(a1));
        if (*(int *)(v3 + 0x28) != 0) {
            v2 = false;
            goto LAB_140098e56;
        }
        this_00 = (uint8_t *)(self + 0x20);
        ((::BSReadWriteLock *)(this_00))->LockForWrite();
        v3 = ((uint8_t *)(((::BaseExtraList *)((uint8_t *)(self + 8)))->UnlinkExtra((uint8_t)v3[0x12])));
        if (v3 != (uint8_t *)0x0) {
            (*(vfunc_t *)**(uint64_t **)v3)(v3,1);
        }
        if (this_00 != (uint8_t *)0x0) {
            ((::BSReadWriteLock *)(this_00))->UnlockWrite();
        }
    }
    v2 = true;
LAB_140098e56:
    ;
    return v2;
}
