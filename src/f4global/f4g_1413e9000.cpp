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
void FUN_1413e9000(uint8_t *a1,uint32_t a2,uint8_t *a3, uint8_t *a4,float a5);
class TES {
public:
    bool IsCellLoaded(::TESObjectCELL *, bool);
};

extern uint8_t DAT_142d8dce0;
extern uint8_t * DAT_145aa4288;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t * FUN_140422180(uint8_t *, uint8_t *, float, uint8_t *, bool, bool, uint8_t *, bool);

uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1413e9000(uint8_t *a1,uint32_t a2,uint8_t *a3, uint8_t *a4,float a5)
{
    uint64_t v3 = 0;
    bool v2;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (a4 != (uint8_t *)0x0) {
        v2 = ((::TES *)(DAT_145aa4288))->IsCellLoaded((::TESObjectCELL *)(*(uint8_t **)(a4 + 0xb8)), false);
        if (v2) {
            v3 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a4 + 0x460)))(a4);
            if (v3 != 0) {
                MemoryContextScope ctx0(0x5c);
                FUN_140422180 (a4,a3,a5,(uint8_t *)0x0,false,false,(uint8_t *)0x0,false) ;
            }
            else {
                ::GameScript::LogFormError((::TESForm const *)((uint8_t *)a4), (char const *)("does not have 3d and cannot have an effect shader played on it"), (::BSScript::IVirtualMachine *)(a1), a2, (::BSScript::ErrorLogger::Severity)(2));
            }
        }
        else {
            ::GameScript::LogFormError((::TESForm const *)((uint8_t *)a4), (char const *)("is not in a loaded cell and cannot have an effect shader played on it"), (::BSScript::IVirtualMachine *)(a1), a2, (::BSScript::ErrorLogger::Severity)(2));
        }
    }
    else {
        FUN_14270a120((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&DAT_142d8dce0);
        m_s28.f1 = "Cannot play an effect shader on a None object";
        FUN_141b41ca0(s18);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 0x1e0)))(a1,&m_s28.f0,a2,2);
        FUN_141b41e60(s18);
        FUN_14270a140((uint8_t *)&m_s28.f0);
    }
    return;
}
