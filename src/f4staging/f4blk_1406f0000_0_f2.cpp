// src/f4staging/f4blk_1406f0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406f0f30
namespace f4m_1406f0f30 {
struct HandleRefObject_1406f0f30
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

class BaseObject_1406f0f30
{
public:
    virtual void Slot0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual bool Check();
    char pad08[0x1a - 8];
    uint8_t type;                     // 0x1a
};

struct TESObjectREFR_1406f0f30
{
    char pad00[0x20];
    HandleRefObject_1406f0f30 handleRefObject;   // 0x20
    char pad30[0xe0 - 0x30];
    BaseObject_1406f0f30* baseObject;            // 0xe0
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_1406f0f30* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
const uint32_t* FUN_140f57870(void* patrolData, uint32_t* out) throw();

extern const float DAT_14302e5b4;

struct ExecState_1406f0f30
{
    char pad00[8];
    float radius;                     // 0x08
    char pad0c[4];
    void* patrolData;                 // 0x10
};

float FUN_1406f0f30(ExecState_1406f0f30* execState)
{
    float result = execState->radius;
    uint32_t handle;
    SmartPtr_14000ac90 sp;
    const uint32_t* resolved = FUN_140f57870(execState->patrolData, &handle);
    sp.ptr = 0;
    ResolveHandle_14000ac90(resolved, sp);
    TESObjectREFR_1406f0f30* refr = sp.ptr;
    if (refr)
    {
        BaseObject_1406f0f30* base = refr->baseObject;
        if (base->type == 0x31)
            result = DAT_14302e5b4;
        else if (result == 0.0f || base->Check())
        {
            if (!(result > DAT_14302e5b4))
                result = DAT_14302e5b4;
        }
        HandleRefObject_1406f0f30* o = &refr->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace f4m_1406f0f30
