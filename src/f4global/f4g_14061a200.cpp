#include "f4_common.h"

class MemoryManager;
struct Obj;
uint8_t * FUN_14061a200(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5);
class MemoryManager {
    friend uint8_t * ::FUN_14061a200(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
struct Obj {
public:
    ::Obj & assign(::Obj &);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
bool FUN_14061a310(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
class DialogueItem {
public:
    DialogueItem();
    ~DialogueItem();
    uint8_t v[64];
};

uint8_t * FUN_14061a200(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5)
{
    bool v2;
    uint8_t *this_00;
    uint8_t *v3;

    DialogueItem o_s48;
    v3 = (uint8_t *)0x0;
    v2 = FUN_14061a310(self,o_s48.v,a1,a2,a3,a4,a5);
    if (v2) {
        v2 = DAT_1438cce00 != 2;
        MemoryContextScope ctx0(0x6c);
        if (v2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x40, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v3 = (uint8_t *)((uint64_t)&(((::Obj *)(this_00))->assign(*(::Obj *)(o_s48.v))));
        }
    }
    return v3;
}
