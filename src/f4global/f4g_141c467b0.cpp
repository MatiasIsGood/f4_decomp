#include "f4_common.h"

class MemoryManager;
class NiCloningProcess;
class NiObject;
class NiTextKeyExtraData;
class MemoryManager {
    friend class ::NiTextKeyExtraData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiTextKeyExtraData {
public:
    virtual ::NiObject * CreateClone(::NiCloningProcess & kCloning);
    void CopyMembers(::NiTextKeyExtraData *, ::NiCloningProcess &);
};

extern uint8_t DAT_142e24018;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141b965e0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c467b0
::NiObject * NiTextKeyExtraData::CreateClone(::NiCloningProcess & kCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kCloning;
    uint8_t *this_00;
    bool v3;

    v3 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x74);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x28, 0, false)));
    if (this_00 != (uint8_t *)0x0) {
        FUN_141b965e0(this_00);
        *(uint32_t *)(this_00 + 0x18) = 0;
        *(uint8_t ***)this_00 = (uint8_t **)(&DAT_142e24018);
        *(uint64_t *)(this_00 + 0x20) = 0;
    }
    else {
        this_00 = (uint8_t *)0x0;
    }
    ((::NiTextKeyExtraData *)(self))->CopyMembers((::NiTextKeyExtraData *)((uint8_t *)this_00), *(::NiCloningProcess *)(a1));
    return (::NiObject *)((uint8_t *)this_00);
}
