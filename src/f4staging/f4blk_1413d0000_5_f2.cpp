// src/f4staging/f4blk_1413d0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1413d5070
namespace f4m_1413d5070 {
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

// src: STRING "Floor" (native function of the script class Math)
int st_Math_Floor(BSScript::IVirtualMachine*, unsigned int, void*, float afValue)
{
    return static_cast<int>(floorf(afValue));
}

}
}   // namespace f4m_1413d5070

// @f4 0x1413d50b0
namespace f4m_1413d50b0 {
extern float DAT_142c4caf0;
extern unsigned char DAT_142c48f30[];

void FUN_1413944d0(void*, void*, int, int);

float FUN_1413d50b0(void* apArg1, int apArg2, void* apArg3, float apArg4, float apArg5)
{
    float result = 0.0f;
    float exponent = apArg5;
    float magnitude = apArg4 < 0.0f ? -apArg4 : apArg4;
    if (magnitude < DAT_142c4caf0 && exponent < 0.0f)
    {
        FUN_1413944d0(apArg1, "Cannot raise 0 to a negative power", apArg2, 2);
    }
    else
    {
        result = powf(apArg4, exponent);
    }
    return result;
}
}   // namespace f4m_1413d50b0

// @f4 0x1413d5140
namespace f4m_1413d5140 {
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

float FUN_1413d5140(void* vm, uint32_t stackId, void* base, float afValue)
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
    return sinf(afValue);
}
}   // namespace f4m_1413d5140

// @f4 0x1413d51f0
namespace f4m_1413d51f0 {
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

float FUN_1413d51f0(void* vm, uint32_t stackId, void* base, float afValue)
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
    return tanf(afValue);
}
}   // namespace f4m_1413d51f0

// @f4 0x1413d5dc0
namespace f4m_1413d5dc0 {
float FUN_1413d5dc0(void*, void*, void*, float value)
{
    return fabsf(value);
}
}   // namespace f4m_1413d5dc0

// @f4 0x1413d5de0
namespace f4m_1413d5de0 {
float FUN_1413d5de0(void*, void*, void*, float value)
{
    return sqrtf(value);
}
}   // namespace f4m_1413d5de0
