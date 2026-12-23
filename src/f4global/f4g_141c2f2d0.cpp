#include "f4_common.h"

class MemoryManager;
class NiObject;
class NiTransformData;
class MemoryManager {
    friend class ::NiTransformData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiTransformData {
public:
    static ::NiObject * CreateObject();
};

extern uint8_t DAT_142e1f7e8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141b94ee0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c2f2d0
::NiObject * NiTransformData::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x74);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x40, 0, false)));
    if (self != (uint8_t *)0x0) {
        FUN_141b94ee0(self);
        *(uint8_t ***)self = (uint8_t **)(&DAT_142e1f7e8);
        *(uint32_t *)(self + 0x10) = 0;
        *(uint64_t *)(self + 0x28) = 0;
        *(uint64_t *)(self + 0x18) = 0;
        *(uint16_t *)(self + 0x24) = 0;
        *(uint64_t *)(self + 0x30) = 0;
        *(uint16_t *)(self + 0x14) = 0;
        *(uint64_t *)(self + 0x38) = 0;
        *(uint32_t *)(self + 0x20) = 0;
        self[0x26] = (uint8_t)0x0;
        return (::NiObject *)(self);
    }
    return (::NiObject *)((uint8_t *)0x0);
}
