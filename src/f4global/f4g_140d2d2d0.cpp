#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class TESDataHandler;
class TESForm;
void FUN_140d2d2d0(uint64_t a1,uint64_t *a2);
class TESDataHandler {
public:
    void ReleaseForm(::TESForm *);
};

extern uint8_t * DAT_1458cf080;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_140d2d2d0(uint64_t a1,uint64_t *a2)
{
    uint8_t *v2;
    uint8_t *self;

    self = DAT_1458cf080;
    MemoryContextScope ctx0(0x56);
    v2 = (uint8_t *)*a2;
    ((::TESDataHandler *)(self))->ReleaseForm((::TESForm *)(v2));
    if (v2 != (uint8_t *)0x0) {
        (*(vfunc_t *)**(uint64_t **)v2)(v2,1);
    }
    return;
}
