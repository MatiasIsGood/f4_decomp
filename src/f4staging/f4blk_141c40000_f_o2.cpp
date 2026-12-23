// src/f4staging/f4blk_141c40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141c4f0c0
namespace f4m_141c4f0c0 {
extern void* DAT_145c0ab80[];
extern char DAT_141c4f5a0[];
extern void* DAT_145c0aca0[];
extern char DAT_141c4f5b0[];
extern void* DAT_145c0adc0[];
extern char DAT_141c4f610[];
extern void* DAT_145c0aee0[];
extern char DAT_141c4f650[];
extern void* DAT_145c0b000[];
extern char DAT_141c4f750[];
extern void* DAT_145c0b6c0[];
extern char DAT_141c4f760[];
extern void* DAT_145c0b480[];
void FUN_141c4f3d0();

void FUN_141c4f0c0(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c4f5a0;
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c4f5b0;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c4f610;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c4f650;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c4f750;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c4f760;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4f3d0;
}
}   // namespace f4m_141c4f0c0

// @f4 0x141c4f250
namespace f4m_141c4f250 {
struct Element
{
    uint8_t unknown000[0x10];
};

extern "C" void FUN_141c2e640(void* object, void* element);

void FUN_141c4f250(void* object, Element* elements, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Element* current = elements;

    do
    {
        FUN_141c2e640(object, current);
        ++current;
    } while (--remaining);
}
}   // namespace f4m_141c4f250

// @f4 0x141c4f2b0
namespace f4m_141c4f2b0 {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void FUN_141c4f2b0(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141c4f2b0

// @f4 0x141c4f370
namespace f4m_141c4f370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c4f370(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c4f370

// @f4 0x141c4f5a0
namespace f4m_141c4f5a0 {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float FUN_141c4f5a0()
{
    return 0.0f;
}
}   // namespace f4m_141c4f5a0

// @f4 0x141c4f690
namespace f4m_141c4f690 {
extern int DAT_145c0bc7c;
int FUN_141c4eff0(void*);

void* FUN_141c4f690(void* apArg1)
{
    DAT_145c0bc7c = FUN_141c4eff0(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4f690

// @f4 0x141c4f6c0
namespace f4m_141c4f6c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c4f6c0(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c4f6c0

// @f4 0x141c4f750
namespace f4m_141c4f750 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2e680();

void FUN_141c4f750(void)
{
    FUN_141c2e680();
    return;
}
}   // namespace f4m_141c4f750

// @f4 0x141c4f760
namespace f4m_141c4f760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c4f760()
{
}
}   // namespace f4m_141c4f760

// @f4 0x141c4f770
namespace f4m_141c4f770 {
extern void (*DAT_145c0aac8)();
extern void* DAT_145c0abe8;
extern void (*DAT_145c0ad08)();
extern void* DAT_145c0ae28;
extern void* DAT_145c0af48;
extern void (*DAT_145c0b068)();
extern void (*DAT_145c0b188)();
extern void (*DAT_145c0b2a8)();
extern void (*DAT_145c0b3c8)();
extern void (*DAT_145c0b4e8)();
extern void (*DAT_145c0b608)();
extern void (*DAT_145c0b728)();
extern uint8_t DAT_145c0b7ed;
extern bool DAT_145c0bc91;

void FUN_141c4f8b0();
void FUN_141c4f9c0();
void FUN_141c4fa20();
void FUN_141c4fa50();
void FUN_141c4fb20();
void FUN_141c4fb80();
void FUN_141c4fdc0();
void FUN_141c4fde0();
void FUN_141c4fee0();

uint32_t FUN_141c4f770()
{
    if (DAT_145c0bc91) {
        return 0;
    }
    DAT_145c0bc91 = true;
    DAT_145c0aac8 = FUN_141c4f8b0;
    DAT_145c0b7ed = 20;
    DAT_145c0b608 = FUN_141c4f9c0;
    DAT_145c0abe8 = 0;
    DAT_145c0b188 = FUN_141c4fa20;
    DAT_145c0ae28 = 0;
    DAT_145c0b2a8 = FUN_141c4fa50;
    DAT_145c0af48 = 0;
    DAT_145c0b3c8 = FUN_141c4fb20;
    DAT_145c0ad08 = FUN_141c4fdc0;
    DAT_145c0b068 = FUN_141c4fee0;
    DAT_145c0b728 = FUN_141c4fde0;
    DAT_145c0b4e8 = FUN_141c4fb80;
    return 1;
}
}   // namespace f4m_141c4f770

// @f4 0x141c4f830
namespace f4m_141c4f830 {
extern "C" {
void FUN_141c4fdc0(void);
void FUN_141c4fee0(void);
void FUN_141c4fde0(void);
void FUN_141c4fb80(void);
extern void* DAT_145c0aca0[];
extern void* DAT_145c0ab80[];
extern void* DAT_145c0b000[];
extern void* DAT_145c0adc0[];
extern void* DAT_145c0b6c0[];
extern void* DAT_145c0aee0[];
extern void* DAT_145c0b480[];
}

// Registers handler slot callbacks in global dispatch tables.
// src: reasoned name
void RegisterHandlerSlot_141c4f830(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    DAT_145c0aca0[idx] = (void*)&FUN_141c4fdc0;
    DAT_145c0ab80[idx] = 0;
    DAT_145c0b000[idx] = (void*)&FUN_141c4fee0;
    DAT_145c0adc0[idx] = 0;
    DAT_145c0b6c0[idx] = (void*)&FUN_141c4fde0;
    DAT_145c0aee0[idx] = 0;
    DAT_145c0b480[idx] = (void*)&FUN_141c4fb80;
}
}   // namespace f4m_141c4f830

// @f4 0x141c4f9c0
namespace f4m_141c4f9c0 {
struct Element20_141c4f9c0 { uint32_t v[5]; };
void FUN_141c2dd80(void* self, Element20_141c4f9c0* e);
void ProcessElements_141c4f9c0(void* self, Element20_141c4f9c0* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) FUN_141c2dd80(self, p + i); }
}   // namespace f4m_141c4f9c0

// @f4 0x141c4fa20
namespace f4m_141c4fa20 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void FUN_141c4fa20(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c4fa20

// @f4 0x141c4fb20
namespace f4m_141c4fb20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c4fb20(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c4fb20

// @f4 0x141c4fdc0
namespace f4m_141c4fdc0 {
class NiQuaternion { public: float w,x,y,z; void Slerp(float, const NiQuaternion&, const NiQuaternion&); };
struct RotationKey { float time; NiQuaternion value; };

void FUN_141c4fdc0(float weight, const RotationKey* left, const RotationKey* right, NiQuaternion* result)
{
    result->Slerp(weight, left->value, right->value);
}
}   // namespace f4m_141c4fdc0

// @f4 0x141c4fde0
namespace f4m_141c4fde0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2de90();

void FUN_141c4fde0(void)
{
    FUN_141c2de90();
    return;
}
}   // namespace f4m_141c4fde0

// @f4 0x141c4fdf0
namespace f4m_141c4fdf0 {
void FUN_141ba8a70(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* FUN_141c4fdf0(Object* object)
{
    object->unknown000 = -1.0f;
    FUN_141ba8a70(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace f4m_141c4fdf0

// @f4 0x141c4fe20
namespace f4m_141c4fe20 {
extern int DAT_145c0bc84;
int FUN_141c4f770(void*);

void* FUN_141c4fe20(void* apArg1)
{
    DAT_145c0bc84 = FUN_141c4f770(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4fe20

// @f4 0x141c4fe50
namespace f4m_141c4fe50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c4fe50(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c4fe50

// @f4 0x141c4fee0
namespace f4m_141c4fee0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2de10();

void FUN_141c4fee0(void)
{
    FUN_141c2de10();
    return;
}
}   // namespace f4m_141c4fee0

// @f4 0x141c4fef0
namespace f4m_141c4fef0 {
extern void (*DAT_145c0ab78)();
extern void* DAT_145c0ac98;
extern void (*DAT_145c0adb8)();
extern void* DAT_145c0aed8;
extern void* DAT_145c0aff8;
extern void (*DAT_145c0b118)();
extern void (*DAT_145c0b238)();
extern void (*DAT_145c0b358)();
extern void (*DAT_145c0b478)();
extern void (*DAT_145c0b598)();
extern void (*DAT_145c0b6b8)();
extern void (*DAT_145c0b7d8)();
extern uint8_t DAT_145c0b803;
extern bool DAT_145c0bc99;

void FUN_141c50030();
void FUN_141c50130();
void FUN_141c50190();
void FUN_141c501b0();
void FUN_141c50250();
void FUN_141c502b0();
void DAT_141c50450();
void FUN_141c50550();
void FUN_141c50560();

uint32_t FUN_141c4fef0()
{
    if (DAT_145c0bc99) {
        return 0;
    }
    DAT_145c0bc99 = true;
    DAT_145c0ab78 = FUN_141c50030;
    DAT_145c0b803 = 8;
    DAT_145c0b6b8 = FUN_141c50130;
    DAT_145c0ac98 = 0;
    DAT_145c0b238 = FUN_141c50190;
    DAT_145c0aed8 = 0;
    DAT_145c0b358 = FUN_141c501b0;
    DAT_145c0aff8 = 0;
    DAT_145c0b478 = FUN_141c50250;
    DAT_145c0adb8 = DAT_141c50450;
    DAT_145c0b118 = FUN_141c50550;
    DAT_145c0b7d8 = FUN_141c50560;
    DAT_145c0b598 = FUN_141c502b0;
    return 1;
}
}   // namespace f4m_141c4fef0

// @f4 0x141c4ffb0
namespace f4m_141c4ffb0 {
extern "C" {
void FUN_141c50450(void);
void FUN_141c50550(void);
void FUN_141c50560(void);
void FUN_141c502b0(void);
extern void* DAT_145c0aca0[];
extern void* DAT_145c0ab80[];
extern void* DAT_145c0b000[];
extern void* DAT_145c0adc0[];
extern void* DAT_145c0b6c0[];
extern void* DAT_145c0aee0[];
extern void* DAT_145c0b480[];
}

// Registers handler slot callbacks in global dispatch tables.
// src: reasoned name
void RegisterHandlerSlot_141c4ffb0(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    DAT_145c0aca0[idx] = (void*)&FUN_141c50450;
    DAT_145c0ab80[idx] = 0;
    DAT_145c0b000[idx] = (void*)&FUN_141c50550;
    DAT_145c0adc0[idx] = 0;
    DAT_145c0b6c0[idx] = (void*)&FUN_141c50560;
    DAT_145c0aee0[idx] = 0;
    DAT_145c0b480[idx] = (void*)&FUN_141c502b0;
}
}   // namespace f4m_141c4ffb0
