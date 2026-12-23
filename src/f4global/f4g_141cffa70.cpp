#include "f4_common.h"

class BSCombinedTriShape;
class MemoryManager;
class NiCloningProcess;
class NiObject;
class BSCombinedTriShape {
public:
    virtual ::NiObject * CreateClone(::NiCloningProcess & kCloning);
    void CopyMembers(::BSCombinedTriShape *, ::NiCloningProcess &);
};
class MemoryManager {
    friend class ::BSCombinedTriShape;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_141cffe50(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141cffa70
::NiObject * BSCombinedTriShape::CreateClone(::NiCloningProcess & kCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kCloning;
    uint8_t *v2;
    bool v4;

    v4 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x3b);
    if (v4) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x220, 0x10, true)));
    if (v2 != (uint8_t *)0x0) {
        v2 = (uint8_t *)FUN_141cffe50(v2);
    }
    else {
        v2 = (uint8_t *)0x0;
    }
    ((::BSCombinedTriShape *)(self))->CopyMembers((::BSCombinedTriShape *)(v2), *(::NiCloningProcess *)(a1));
    return (::NiObject *)((uint8_t *)v2);
}
