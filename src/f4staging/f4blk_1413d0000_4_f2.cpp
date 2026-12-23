// src/f4staging/f4blk_1413d0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>

// @f4 0x1413d4de0
namespace f4m_1413d4de0 {
extern unsigned char DAT_142c48f30[16];
extern float DAT_142c48d60;
extern unsigned char DAT_142d8dce0[16];
extern unsigned char DAT_142da0300[32];
extern float DAT_14381aa34;

void FUN_14270a120(void*) throw();
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
void FUN_14270a140(void*);

struct CachedError {
    void* mVtable;
    void* mMsg;
};

struct FixedString {
    void* m0;
    void* m8;
};

float FUN_1413d4de0(void* apVM, unsigned int auiStackID, void* __formal, float arg1)
{
    if (fabsf(arg1) > DAT_142c48d60) {
        CachedError err;
        FixedString str;
        FUN_14270a120(&err);
        err.mVtable = DAT_142d8dce0;
        err.mMsg = DAT_142da0300;
        FUN_141b41ca0(&str);
        void** vtbl = *(void***)apVM;
        ((void(__fastcall*)(void*, CachedError*, unsigned int, int))vtbl[60])(apVM, &err, auiStackID, 2);
        FUN_141b41e60(&str);
        FUN_14270a140(&err);
        return 0.0f;
    }
    return acosf(arg1) * DAT_14381aa34;
}
}   // namespace f4m_1413d4de0

// @f4 0x1413d4e90
namespace f4m_1413d4e90 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142d8dce0;
extern float DAT_14381aa34;
uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

float FUN_1413d4e90(int64_t *a1,uint32_t a2,uint64_t a3,float a4)
{
    float v1;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (fabs(a4) > 1.0f) {
        FUN_14270a120((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&DAT_142d8dce0);
        m_s28.f1 = "Argument for asin out of range. Must be between -1 and 1";
        FUN_141b41ca0(s18);
        (*(vfunc_t *)(*(vfunc_t **)(*a1 + 0x1e0)))(a1,&m_s28.f0,a2,2);
        FUN_141b41e60(s18);
        FUN_14270a140((uint8_t *)&m_s28.f0);
        return 0.0f;
    }
    v1 = (float)asinf(a4);
    return v1 * DAT_14381aa34;
}
}   // namespace f4m_1413d4e90

// @f4 0x1413d4f60
namespace f4m_1413d4f60 {
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

// src: STRING "Ceiling" (native function of the script class Math)
int st_Math_Ceiling(BSScript::IVirtualMachine*, unsigned int, void*, float afValue)
{
    return static_cast<int>(ceilf(afValue));
}

}
}   // namespace f4m_1413d4f60

// @f4 0x1413d4fa0
namespace f4m_1413d4fa0 {
extern char DAT_142d8dce0;
extern float DAT_14381aa38;
extern float DAT_142da069c;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

float FUN_1413d4fa0(void* vm, uint32_t stackId, void* base, float afValue)
{
    afValue *= DAT_14381aa38;
    if (fabsf(afValue) >= DAT_142da069c) {
        CachedErrorMessageImpl message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.lambda = "Argument for cos out of range";
        FUN_141b41ca0(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 2);

        FUN_141b41e60(&message.cachedMessage);
        FUN_14270a140(&message);
        return 0.0f;
    }
    return cosf(afValue);
}
}   // namespace f4m_1413d4fa0
