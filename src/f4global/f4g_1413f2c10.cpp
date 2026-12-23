#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class TESForm;
class TESLeveledList;
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity {};
}
}
namespace GameScript { void LogFormError(::TESForm const *, char const *, ::BSScript::IVirtualMachine *, unsigned int, ::BSScript::ErrorLogger::Severity); }
void FUN_1413f2c10(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4, uint16_t a5,uint16_t a6);
class TESLeveledList {
public:
    void AddScriptAddedLeveledObject(::TESForm *, unsigned short, unsigned short, ::TESForm *);
};

extern uint8_t DAT_142d8dce0;

uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

void FUN_1413f2c10(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4, uint16_t a5,uint16_t a6)
{
    char v1;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (a4 != (uint8_t *)0x0) {
        v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(a3 + 0x68) + 0x58)))(a3 + 0x68,a4[0x1a]));
        if (v1 != '\0') {
            ((::TESLeveledList *)((uint8_t *)(a3 + 0x68)))->AddScriptAddedLeveledObject((::TESForm *)(a3), a5, a6, (::TESForm *)(a4));
        }
        else {
            ::GameScript::LogFormError((::TESForm const *)(a4), (char const *)("Cannot add invalid form to leveled item"), (::BSScript::IVirtualMachine *)(a1), a2, (::BSScript::ErrorLogger::Severity)(2));
        }
    }
    else {
        FUN_14270a120((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&DAT_142d8dce0);
        m_s28.f1 = "Cannot add form None to leveled list";
        FUN_141b41ca0(s18);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 0x1e0)))(a1,&m_s28.f0,a2,2);
        FUN_141b41e60(s18);
        FUN_14270a140((uint8_t *)&m_s28.f0);
    }
    return;
}
