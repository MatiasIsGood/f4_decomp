// src/f4staging/f4blk_142100000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421001b0
namespace f4m_1421001b0 {
extern const char DAT_142eaf104[];
extern const unsigned char DAT_142eaf310[];

struct ScaleHeap
{
    virtual void h0() {}
    virtual void h1() {}
    virtual void h2() {}
    virtual void h3() {}
    virtual void h4() {}
    virtual void h5() {}
    virtual void h6() {}
    virtual void h7() {}
    virtual void h8() {}
    virtual void h9() {}
    virtual void h10() {}
    virtual void h11() {}
    virtual void free(void* data) {}
};

extern ScaleHeap* DAT_146577eb0;

extern "C" void FUN_14210ec90(void*);
extern "C" unsigned __int64 FUN_142122970();
extern "C" void FUN_142122ec0(void*);
extern "C" void FUN_1421b5a50(void*, unsigned __int64);
extern "C" void FUN_1421b6120(void*);
extern "C" void FUN_1421b6e50(void*);
extern "C" __int64 FUN_142936da4(__int64, int, int);

struct ScaleStringData
{
    char pad00[8];
    long refCount;
    char chars;
};

struct ScaleString
{
    ScaleStringData* data;
};

struct State;

struct StateVtbl
{
    char pad00[8];
    void (*setTimerText)(State*, const char*, ScaleString*);
    void (*setTimerValue)(State*, const char*, char*);
};

struct State
{
    StateVtbl* vptr;
    char pad08[0x10];
    int mode;
};

struct StateBagVtbl
{
    char pad00[0x18];
    State* (*getStateAddRef)(void*, unsigned int);
};

struct StateBag
{
    StateBagVtbl* vptr;

    State* getStateAddRef(unsigned int index)
    {
        return vptr->getStateAddRef(this, index);
    }
};

struct MovieImpl
{
    char pad00[0x10];
    StateBag stateBag;
    char pad18[0x2900];
    unsigned __int64 startTickMs;
};

struct FormatterVtbl
{
    char pad00[0x60];
    void (*freeHeap)(void*);
};

struct LongFormatter
{
    void* vptr;
    char pad08[0x10];
    void* initVtable;
    char pad20[8];
    char* valueStr;
    char pad30[0x28];
};

struct StatePtr
{
    State* p;
};

unsigned __int64 FUN_1421001b0(MovieImpl* movie) // src: PC_PDB_2019 0x1421001b0
{
    StatePtr state = { movie->stateBag.getStateAddRef(34) };
    if ( state.p != 0 )
    {
        FUN_14210ec90(state.p);
        if ( state.p->mode == 0 )
        {
            unsigned __int64 elapsed = FUN_142122970() / 1000 - movie->startTickMs;
            LongFormatter f;
            FUN_1421b5a50(&f, elapsed);
            FUN_1421b6e50(&f);
            state.p->vptr->setTimerValue(state.p, DAT_142eaf104, f.valueStr);
            f.initVtable = (void*)DAT_142eaf310;
            FUN_1421b6120(&f);
            return elapsed;
        }

        ScaleString tstr;
        FUN_142122ec0(&tstr);
        state.p->vptr->setTimerText(state.p, DAT_142eaf104, &tstr);
        unsigned __int64 result = (unsigned __int64)FUN_142936da4(
            (__int64)((char*)((uintptr_t)tstr.data & ~(uintptr_t)3) + 0xc), 0, 10);
        ScaleStringData* data = (ScaleStringData*)((uintptr_t)tstr.data & ~(uintptr_t)3);
        unsigned __int64 savedResult = result;
        if ( _InterlockedDecrement(&data->refCount) == 0 )
        {
            DAT_146577eb0->free(data);
            return savedResult;
        }
        return result;
    }
    return FUN_142122970() / 1000 - movie->startTickMs;
}
}   // namespace f4m_1421001b0
