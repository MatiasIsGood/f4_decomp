// src/f4staging/f4blk_140c00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140c0f460
namespace f4m_140c0f460 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    float m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a688[];
extern unsigned char DAT_142d2a6c0[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_145a693a8[];
extern unsigned char DAT_145a69460[];
void* FUN_140c0f7c0(void*, void*, void*);
void* FUN_140c31a60(void*, void*, Object*);
void* FUN_140c47ac0(Object*, void*);
Object* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b42770(void*, void*, float, void*);
void* FUN_141b427e0(void*);

void* FUN_140c0f460(void* apThis, void* apString, float aValue, void* arItemCardSection)
{
    unsigned char tmp[16];
    void* result = FUN_141b42770(tmp, apString, aValue, arItemCardSection);
    void* result2 = FUN_140c0f7c0(apThis, result, arItemCardSection);
    FUN_141b427e0(tmp);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result5 = (Object*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value8;
    if (result5 != 0)
    {
        FUN_140c47ac0(result5, result2);
        result5->m0 = DAT_142d2a6c0;
        result5->m18 = aValue;
        value8 = result5;
    }
    else
    {
        value8 = 0;
    }
    FUN_140c31a60(result2, DAT_145a693a8, value8);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result9 = (Object*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value14;
    if (result9 != 0)
    {
        FUN_140c47ac0(result9, result2);
        (*(int*)&result9->m18) = 2;
        result9->m0 = DAT_142d2a688;
        value14 = result9;
    }
    else
    {
        value14 = 0;
    }
    FUN_140c31a60(result2, DAT_145a69460, value14);
    return result2;
}
}   // namespace f4m_140c0f460

// @f4 0x140c0f590
namespace f4m_140c0f590 {
// src: reasoned - builds an unsigned primitive value node for a pipboy page.

struct Primitive
{
    char* m_vtbl;
    char m_pad[0x18 - 8];
    int m_kind;
};

void* FUN_141b42770(void* dst, const void* src);
void FUN_141b427e0(void* slot);
void FUN_141b0f450(void* owner, void* mode);
void FUN_140c47ac0(void* self, void* parent);
void FUN_140c31a60(void* self, const char* name, const void* value);
void FUN_140c156a0(void* self, const char* name, const void* value);
void* FUN_140c0f7c0(void* self, const void* element, void* owner);

extern "C" char DAT_1438cc980[];
extern "C" int DAT_1438cce00;
extern "C" char DAT_145a693a8[];
extern "C" char DAT_145a69460[];
extern "C" char DAT_142d2a688[];

void* FUN_140c0f590(void* self, const void* a, const void* b, void* owner)
{
    __int64 slotA[1];
    void* element = FUN_141b42770(slotA, a);
    void* result = FUN_140c0f7c0(self, element, owner);
    FUN_141b427e0(slotA);

    __int64 slotB[1];
    void* value2 = FUN_141b42770(slotB, b);
    FUN_140c156a0(result, DAT_145a693a8, value2);
    FUN_141b427e0(slotB);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    Primitive* value = (Primitive*)((MemoryManager*)DAT_1438cc980)->Allocate(0x20, 0, false);
    if (value)
    {
        FUN_140c47ac0(value, result);
        value->m_kind = 1;
        value->m_vtbl = DAT_142d2a688;
    }
    else
    {
        value = 0;
    }

    FUN_140c31a60(result, DAT_145a69460, value);
    FUN_141b427e0((void*)b);
    return result;
}
}   // namespace f4m_140c0f590

// @f4 0x140c0f900
namespace f4m_140c0f900 {
uint64_t FUN_140c06960(uint64_t, uint64_t);
uint64_t FUN_140c0a7d0(uint64_t, uint32_t);
uint64_t FUN_140c15360(uint64_t, uint32_t);

extern unsigned char DAT_145a69440[];

void FUN_140c0f900(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == 0) {
        return;
    } else {
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
        if (value101 == 0) {
            return;
        } else {
            const uint8_t value211 = *reinterpret_cast<const uint8_t*>(value101 + 0x1a);
            if (value211 != 0x1d) {
                return;
            } else {
                const uint64_t callResult471 = FUN_140c06960(arg3, reinterpret_cast<uintptr_t>(DAT_145a69440));
                uint32_t loopValue1 = 0;
                for (;;) {
                    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t callResult691 = FUN_140c0a7d0(value641, loopValue1);
                    FUN_140c15360(callResult471, static_cast<uint32_t>(static_cast<uint8_t>(callResult691)));
                    loopValue1 = (loopValue1 + 1);
                    if (loopValue1 < 9) {
                        continue;
                    } else {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140c0f900
