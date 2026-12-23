#include "f4_common.h"

class MemoryManager;
class NiObject;
class NiStringExtraData;
class MemoryManager {
    friend class ::NiStringExtraData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiStringExtraData {
public:
    static ::NiObject * CreateObject();
};

extern uint8_t DAT_142e15aa8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141b41ca0(uint8_t *);
uint8_t FUN_141b965e0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141baa010
::NiObject * NiStringExtraData::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x3c);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
    if (self != (uint8_t *)0x0) {
        FUN_141b965e0(self);
        *(uint8_t ***)self = (uint8_t **)(&DAT_142e15aa8);
        FUN_141b41ca0((uint8_t *)(self + 0x18));
        return (::NiObject *)((uint8_t *)self);
    }
    return (::NiObject *)((uint8_t *)0x0);
}
