// src/f4staging/f4blk_141c50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c511e0
namespace f4m_141c511e0 {
struct Entry_141c511e0 { unsigned unknown; unsigned value; };
extern const float DAT_142c48d60;

void FUN_141c511e0(float weight, const Entry_141c511e0* left, const Entry_141c511e0* right, unsigned* result)
{
    if (!(weight >= DAT_142c48d60))
        *result = left->value;
    else
        *result = right->value;
}
}   // namespace f4m_141c511e0

// @f4 0x141c51200
namespace f4m_141c51200 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2d170();

void FUN_141c51200(void)
{
    FUN_141c2d170();
    return;
}
}   // namespace f4m_141c51200

// @f4 0x141c51210
namespace f4m_141c51210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c51210()
{
}
}   // namespace f4m_141c51210

// @f4 0x141c51230
namespace f4m_141c51230 {
extern int DAT_145c0bca4;
int FUN_141c50c80(void*);

void* FUN_141c51230(void* apArg1)
{
    DAT_145c0bca4 = FUN_141c50c80(apArg1);
    return apArg1;
}
}   // namespace f4m_141c51230

// @f4 0x141c51260
namespace f4m_141c51260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c51260(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c51260

// @f4 0x141c512f0
namespace f4m_141c512f0 {
typedef void (*HandlerFunction)();

extern bool DAT_145c0bcb1;
extern uint8_t DAT_145c0b7eb;
extern HandlerFunction DAT_145c0aab8;
extern HandlerFunction DAT_145c0b5f8;
extern HandlerFunction DAT_145c0b178;
extern HandlerFunction DAT_145c0b298;
extern HandlerFunction DAT_145c0b3b8;
extern HandlerFunction DAT_145c0abd8;
extern HandlerFunction DAT_145c0acf8;
extern HandlerFunction DAT_145c0ae18;
extern HandlerFunction DAT_145c0af38;
extern HandlerFunction DAT_145c0b058;
extern HandlerFunction DAT_145c0b718;
extern HandlerFunction DAT_145c0b4d8;

void FUN_141c51450();
void FUN_141c51550();
void DAT_141c515b0();
void FUN_141c515d0();
void FUN_141c51670();
void DAT_141c518a0();
void DAT_141c518b0();
void DAT_141c518f0();
void DAT_141c51930();
void DAT_141c51a30();
void DAT_141c51a40();
void FUN_141c516d0();

// Installs this module's handlers into the dispatch table once; returns 0 when already installed.
int FUN_141c512f0()
{
    if (DAT_145c0bcb1)
        return 0;
    DAT_145c0bcb1 = true;
    DAT_145c0b7eb = 0x10;
    DAT_145c0aab8 = FUN_141c51450;
    DAT_145c0b5f8 = FUN_141c51550;
    DAT_145c0b178 = DAT_141c515b0;
    DAT_145c0b298 = FUN_141c515d0;
    DAT_145c0b3b8 = FUN_141c51670;
    DAT_145c0abd8 = DAT_141c518a0;
    DAT_145c0acf8 = DAT_141c518b0;
    DAT_145c0ae18 = DAT_141c518f0;
    DAT_145c0af38 = DAT_141c51930;
    DAT_145c0b058 = DAT_141c51a30;
    DAT_145c0b718 = DAT_141c51a40;
    DAT_145c0b4d8 = FUN_141c516d0;
    return 1;
}
}   // namespace f4m_141c512f0

// @f4 0x141c513c0
namespace f4m_141c513c0 {
extern void* DAT_145c0ab80[];
extern char DAT_141c518a0[];
extern void* DAT_145c0aca0[];
extern char DAT_141c518b0[];
extern void* DAT_145c0adc0[];
extern char DAT_141c518f0[];
extern void* DAT_145c0aee0[];
extern char DAT_141c51930[];
extern void* DAT_145c0b000[];
extern char DAT_141c51a30[];
extern void* DAT_145c0b6c0[];
extern char DAT_141c51a40[];
extern void* DAT_145c0b480[];
void FUN_141c516d0();

void FUN_141c513c0(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c518a0;
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c518b0;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c518f0;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c51930;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c51a30;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c51a40;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c516d0;
}
}   // namespace f4m_141c513c0

// @f4 0x141c51550
namespace f4m_141c51550 {
struct Element
{
    uint8_t unknown000[0x10];
};

extern "C" void FUN_141c2e640(void* object, void* element);

void FUN_141c51550(void* object, Element* elements, uint32_t count)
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
}   // namespace f4m_141c51550

// @f4 0x141c515b0
namespace f4m_141c515b0 {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void FUN_141c515b0(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141c515b0

// @f4 0x141c51670
namespace f4m_141c51670 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c51670(void* apArg1)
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
}   // namespace f4m_141c51670

// @f4 0x141c518a0
namespace f4m_141c518a0 {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float FUN_141c518a0()
{
    return 0.0f;
}
}   // namespace f4m_141c518a0

// @f4 0x141c51970
namespace f4m_141c51970 {
extern int DAT_145c0bcac;
int FUN_141c512f0(void*);

void* FUN_141c51970(void* apArg1)
{
    DAT_145c0bcac = FUN_141c512f0(apArg1);
    return apArg1;
}
}   // namespace f4m_141c51970

// @f4 0x141c519a0
namespace f4m_141c519a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c519a0(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c519a0

// @f4 0x141c51a30
namespace f4m_141c51a30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2e680();

void FUN_141c51a30(void)
{
    FUN_141c2e680();
    return;
}
}   // namespace f4m_141c51a30

// @f4 0x141c51a40
namespace f4m_141c51a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c51a40()
{
}
}   // namespace f4m_141c51a40

// @f4 0x141c51a50
namespace f4m_141c51a50 {
extern void (*DAT_145c0aae8)();
extern void* DAT_145c0ac08;
extern void (*DAT_145c0ad28)();
extern void* DAT_145c0ae48;
extern void* DAT_145c0af68;
extern void (*DAT_145c0b088)();
extern void (*DAT_145c0b1a8)();
extern void (*DAT_145c0b2c8)();
extern void (*DAT_145c0b3e8)();
extern void (*DAT_145c0b508)();
extern void (*DAT_145c0b628)();
extern void (*DAT_145c0b748)();
extern uint8_t DAT_145c0b7f1;
extern bool DAT_145c0bcc1;

void FUN_141c51b90();
void FUN_141c51ca0();
void FUN_141c51d00();
void FUN_141c51d30();
void FUN_141c51e00();
void FUN_141c51e60();
void FUN_141c520a0();
void FUN_141c520f0();
void FUN_141c521f0();

uint32_t FUN_141c51a50()
{
    if (DAT_145c0bcc1) {
        return 0;
    }
    DAT_145c0bcc1 = true;
    DAT_145c0aae8 = FUN_141c51b90;
    DAT_145c0b7f1 = 20;
    DAT_145c0b628 = FUN_141c51ca0;
    DAT_145c0ac08 = 0;
    DAT_145c0b1a8 = FUN_141c51d00;
    DAT_145c0ae48 = 0;
    DAT_145c0b2c8 = FUN_141c51d30;
    DAT_145c0af68 = 0;
    DAT_145c0b3e8 = FUN_141c51e00;
    DAT_145c0ad28 = FUN_141c520a0;
    DAT_145c0b088 = FUN_141c521f0;
    DAT_145c0b748 = FUN_141c520f0;
    DAT_145c0b508 = FUN_141c51e60;
    return 1;
}
}   // namespace f4m_141c51a50

// @f4 0x141c51b10
namespace f4m_141c51b10 {
// Fills one cell of the dispatch tables (indexed by two kinds, six columns per row): three handlers are set and
// three slots are cleared.
typedef void (*Handler)();

void FUN_141c520a0();
void FUN_141c521f0();
void FUN_141c520f0();
void FUN_141c51e60();

extern Handler DAT_145c0aca0[][6];
extern Handler DAT_145c0ab80[][6];
extern Handler DAT_145c0b000[][6];
extern Handler DAT_145c0adc0[][6];
extern Handler DAT_145c0b6c0[][6];
extern Handler DAT_145c0aee0[][6];
extern Handler DAT_145c0b480[][6];

void FUN_141c51b10(int a_row, int a_column)
{
	DAT_145c0aca0[a_row][a_column] = FUN_141c520a0;
	DAT_145c0ab80[a_row][a_column] = 0;
	DAT_145c0b000[a_row][a_column] = FUN_141c521f0;
	DAT_145c0adc0[a_row][a_column] = 0;
	DAT_145c0b6c0[a_row][a_column] = FUN_141c520f0;
	DAT_145c0aee0[a_row][a_column] = 0;
	DAT_145c0b480[a_row][a_column] = FUN_141c51e60;
}
}   // namespace f4m_141c51b10

// @f4 0x141c51ca0
namespace f4m_141c51ca0 {
struct Element20_141c51ca0 { uint32_t v[5]; };
void FUN_141c2dd80(void* self, Element20_141c51ca0* e);
void ProcessElements_141c51ca0(void* self, Element20_141c51ca0* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) FUN_141c2dd80(self, p + i); }
}   // namespace f4m_141c51ca0

// @f4 0x141c51d00
namespace f4m_141c51d00 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void FUN_141c51d00(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c51d00

// @f4 0x141c51e00
namespace f4m_141c51e00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c51e00(void* apArg1)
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
}   // namespace f4m_141c51e00
