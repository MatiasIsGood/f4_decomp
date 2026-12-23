#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class TES;
class TESForm;
class TESObjectCELL;
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity {};
}
}
namespace GameScript { void LogFormError(::TESForm const *, char const *, ::BSScript::IVirtualMachine *, unsigned int, ::BSScript::ErrorLogger::Severity); }
void FUN_1413b49a0(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4, float a5,uint8_t *a6);
class TES {
public:
    bool IsCellLoaded(::TESObjectCELL *, bool);
};

extern uint8_t DAT_142d8dce0;
extern uint8_t * DAT_145aa4288;

uint8_t * FUN_140422180(uint8_t *, uint8_t *, float, uint8_t *, bool, bool, uint8_t *, bool);
uint8_t * FUN_140514e50(uint8_t *, uint8_t *, float, uint8_t *, bool, bool, uint8_t *, bool);

uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

void FUN_1413b49a0(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4, float a5,uint8_t *a6)
{
    uint8_t *v1;
    bool v2;
    int64_t v3;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (a4 != (uint8_t *)0x0) {
        v2 = ((::TES *)(DAT_145aa4288))->IsCellLoaded((::TESObjectCELL *)(*(uint8_t **)(a4 + 0xb8)), false);
        if (v2) {
            v3 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a4 + 0x460)))(a4);
            if (v3 != 0) {
                if ((a6 != (uint8_t *)0x0) && (((uint8_t)a3[0x30] & 1) == 0)) {
                    ::GameScript::LogFormError((::TESForm const *)(a3), (char const *)("does not have the face target flag and so cannot face a target"), (::BSScript::IVirtualMachine *)(a1), a2, (::BSScript::ErrorLogger::Severity)(1));
                    a6 = (uint8_t *)0x0;
                }
                v1 = *(uint8_t **)(a3 + 0x28);
                if (*(uint8_t **)(a3 + 0x20) != (uint8_t *)0x0) {
                    FUN_140514e50 (a4,*(uint8_t **)(a3 + 0x20),a5,a6, (bool)((uint8_t)(*(uint32_t *)(a3 + 0x30) >> 1) & 1), (bool)((uint8_t)(*(uint32_t *)(a3 + 0x30) >> 2) & 1),(uint8_t *)0x0,false);
                }
                if (v1 != (uint8_t *)0x0) {
                    FUN_140422180 (a4,v1,a5,a6,false,false,(uint8_t *)0x0,false);
                }
            }
            else {
                ::GameScript::LogFormError((::TESForm const *)((uint8_t *)a4), (char const *)("has no 3d and so cannot have a visual effect applied to it"), (::BSScript::IVirtualMachine *)(a1), a2, (::BSScript::ErrorLogger::Severity)(2));
            }
        }
        else {
            ::GameScript::LogFormError((::TESForm const *)((uint8_t *)a4), (char const *)("is not in a loaded cell and so cannot have a visual effect applied to it"), (::BSScript::IVirtualMachine *)(a1), a2, (::BSScript::ErrorLogger::Severity)(2));
        }
    }
    else {
        FUN_14270a120((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&DAT_142d8dce0);
        m_s28.f1 = "Cannot play a visual effect on a None object";
        FUN_141b41ca0(s18);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 0x1e0)))(a1,&m_s28.f0,a2,2);
        FUN_141b41e60(s18);
        FUN_14270a140((uint8_t *)&m_s28.f0);
    }
    return;
}
