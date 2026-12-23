#include "f4_common.h"

class BGSAction;
class IDLE_ANIM_ROOT;
class NiFormArray;
class TESDataHandler;
class TESForm;
class TESIdleForm;
class TESIdleManager;
class NiFormArray {
public:
    ::TESForm * GetFormAt(unsigned int) const;
};
class TESDataHandler {
public:
    ::TESForm * GetFormOfTypeAtIndex(unsigned char, unsigned int);
};
class TESIdleManager {
public:
    ::BGSAction const * FindActionForRootIdle(::TESIdleForm * apIdle, ::IDLE_ANIM_ROOT * apRoot) const;
};

extern uint8_t * DAT_1458cf080;

// src: PC_PDB_2019 0x1405aa5e0
::BGSAction const * TESIdleManager::FindActionForRootIdle(::TESIdleForm * apIdle, ::IDLE_ANIM_ROOT * apRoot) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apIdle;
    uint8_t * a2 = (uint8_t *)apRoot;
    uint32_t v1;
    uint8_t *v2;
    int v3;
    uint32_t v4;

    if (((a1 == (uint8_t *)0x0) || (a2 == (uint8_t *)0x0)) || (*(int64_t *)(a1 + 0x38) != 0)) {
        return (::BGSAction const *)((uint8_t *)0x0);
    }
    v1 = *(uint32_t *)(a2 + 0x14);
    v3 = 0xffffffff;
    v4 = 0;
    if (v1 != 0) {
        do {
            if (v3 != 0xffffffff) goto LAB_1405aa641;
            v2 = ((uint8_t *)(((::NiFormArray *)((uint8_t *)a2))->GetFormAt(v4)));
            if (v2 == (uint8_t *)a1) {
                v3 = v4;
            }
            v4 = v4 + 1;
        } while (v4 < v1);
        if (v3 != 0xffffffff) {
LAB_1405aa641:
            v2 = ((uint8_t *)(((::TESDataHandler *)(DAT_1458cf080))->GetFormOfTypeAtIndex('\x06', v3)));
            return (::BGSAction const *)((uint8_t *)v2);
        }
    }
    return (::BGSAction const *)((uint8_t *)0x0);
}
