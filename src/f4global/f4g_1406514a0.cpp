#include "f4_common.h"

class Sky;
class TESForm;
void FUN_1406514a0(uint8_t *self,uint8_t *a1,bool a2);
class Sky {
public:
    void ResetWeather();
};
class TESForm {
public:
    static ::TESForm * GetFormByNumericID(unsigned int);
};

extern uint8_t DAT_1436cb140;
extern uint8_t DAT_1436e9470;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_142936c62(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1406514a0(uint8_t *self,uint8_t *a1,bool a2)
{
    uint8_t *v2;

    MemoryContextScope ctx0(0x5a);
    if (a1 == (uint8_t *)0x0) {
        if ((*(int64_t *)(self + 0x40) != 0) && (!a2)) goto LAB_140651549;
        v2 = ((uint8_t *)(::TESForm::GetFormByNumericID(0x15f)));
        a1 = (uint8_t *) FUN_142936c62(v2,0,(uint8_t **)(&DAT_1436cb140), (uint8_t **)(&DAT_1436e9470),0);
        if (a1 == (uint8_t *)0x0) goto LAB_140651549;
    }
    if ((*(uint8_t **)(self + 0x40) != a1) || (a2)) {
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) | 0x7e00;
        *(uint8_t **)(self + 0x40) = a1;
        ((::Sky *)(self))->ResetWeather();
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) | 0x40;
    }
LAB_140651549:
    ;
    return;
}
