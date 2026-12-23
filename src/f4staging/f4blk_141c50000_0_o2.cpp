// src/f4staging/f4blk_141c50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141c50130
namespace f4m_141c50130 {
void FUN_141c4d130(void* self, void** e);
void ProcessElements_141c50130(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) FUN_141c4d130(self, p + i); }
}   // namespace f4m_141c50130

// @f4 0x141c50190
namespace f4m_141c50190 {
struct Record_141c50190 { unsigned id; unsigned char flag; };

void FUN_141c50190(Record_141c50190* dest, const Record_141c50190* source)
{
    dest->id = source->id;
    dest->flag = source->flag;
}
}   // namespace f4m_141c50190

// @f4 0x141c50250
namespace f4m_141c50250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c50250(void* apArg1)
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
}   // namespace f4m_141c50250

// @f4 0x141c50450
namespace f4m_141c50450 {
struct Entry_141c50450 { unsigned unknown; unsigned char value; };
extern const float DAT_142c48d60;

void FUN_141c50450(float weight, const Entry_141c50450* left, const Entry_141c50450* right, unsigned char* result)
{
    if (!(weight >= DAT_142c48d60))
        *result = left->value;
    else
        *result = right->value;
}
}   // namespace f4m_141c50450

// @f4 0x141c50490
namespace f4m_141c50490 {
extern int DAT_145c0bc94;
int FUN_141c4fef0(void*);

void* FUN_141c50490(void* apArg1)
{
    DAT_145c0bc94 = FUN_141c4fef0(apArg1);
    return apArg1;
}
}   // namespace f4m_141c50490

// @f4 0x141c504c0
namespace f4m_141c504c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c504c0(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c504c0

// @f4 0x141c50550
namespace f4m_141c50550 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c4d180();

void FUN_141c50550(void)
{
    FUN_141c4d180();
    return;
}
}   // namespace f4m_141c50550

// @f4 0x141c50560
namespace f4m_141c50560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c50560()
{
}
}   // namespace f4m_141c50560

// @f4 0x141c50570
namespace f4m_141c50570 {
extern void (*DAT_145c0ab18)();
extern void* DAT_145c0ac38;
extern void (*DAT_145c0ad58)();
extern void* DAT_145c0ae78;
extern void* DAT_145c0af98;
extern void (*DAT_145c0b0b8)();
extern void (*DAT_145c0b1d8)();
extern void (*DAT_145c0b2f8)();
extern void (*DAT_145c0b418)();
extern void* DAT_145c0b778;
extern void (*DAT_145c0b658)();
extern void (*DAT_145c0b538)();
extern uint8_t DAT_145c0b7f7;
extern bool DAT_145c0bca1;

void FUN_141c506a0();
void FUN_141c507b0();
void DAT_141c50b40();
void DAT_141c50c70();
void FUN_141c50960();
void FUN_141c50810();
void FUN_141c50840();
void FUN_141c50900();

int FUN_141c50570()
{
    if (DAT_145c0bca1) {
        return 0;
    }
    DAT_145c0bca1 = true;
    DAT_145c0ab18 = FUN_141c506a0;
    DAT_145c0b7f7 = 20;
    DAT_145c0b658 = FUN_141c507b0;
    DAT_145c0ac38 = 0;
    DAT_145c0b1d8 = FUN_141c50810;
    DAT_145c0ae78 = 0;
    DAT_145c0b2f8 = FUN_141c50840;
    DAT_145c0af98 = 0;
    DAT_145c0b418 = FUN_141c50900;
    DAT_145c0b778 = 0;
    DAT_145c0ad58 = DAT_141c50b40;
    DAT_145c0b0b8 = DAT_141c50c70;
    DAT_145c0b538 = FUN_141c50960;
    return 1;
}
}   // namespace f4m_141c50570

// @f4 0x141c50630
namespace f4m_141c50630 {
extern void* DAT_145c0aca0[];
extern char DAT_141c50b40[];
extern unsigned __int64 DAT_145c0ab80[];
extern void* DAT_145c0b000[];
extern char DAT_141c50c70[];
extern unsigned __int64 DAT_145c0adc0[];
extern unsigned __int64 DAT_145c0aee0[];
extern unsigned __int64 DAT_145c0b6c0[];
extern void* DAT_145c0b480[];
void FUN_141c50960();

void FUN_141c50630(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c50b40;
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c50c70;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c50960;
}
}   // namespace f4m_141c50630

// @f4 0x141c507b0
namespace f4m_141c507b0 {
// NiStream, declared as an opaque stream object.
struct NiStream;

// src: PDB 1.10.155
struct NiAnimationKey
{
    float m_fTime;
};

// src: PDB 1.10.155
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155
struct NiColorKey : NiAnimationKey
{
    NiColorA m_Color;
};

// src: PDB 1.10.155
struct NiStepColorKey : NiColorKey
{
    // Saves a run of step colour keys; every key of the run is written one after the other.
    static void SaveToStream(NiStream* stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys);
};

// Saves one colour key (a time plus a colour) to the stream.
void FUN_141c2d7a0(NiStream* stream, NiColorKey* pkKey);

void NiStepColorKey::SaveToStream(NiStream* stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys)
{
    if (uiNumKeys != 0)
    {
        __int64 uiRemaining = uiNumKeys;
        do
        {
            FUN_141c2d7a0(stream, (NiColorKey*)pkKeys);
            pkKeys += 5;
        } while (--uiRemaining != 0);
    }
}
}   // namespace f4m_141c507b0

// @f4 0x141c50810
namespace f4m_141c50810 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void FUN_141c50810(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c50810

// @f4 0x141c50900
namespace f4m_141c50900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c50900(void* apArg1)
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
}   // namespace f4m_141c50900

// @f4 0x141c50bb0
namespace f4m_141c50bb0 {
extern int DAT_145c0bc9c;
int FUN_141c50570(void*);

void* FUN_141c50bb0(void* apArg1)
{
    DAT_145c0bc9c = FUN_141c50570(apArg1);
    return apArg1;
}
}   // namespace f4m_141c50bb0

// @f4 0x141c50be0
namespace f4m_141c50be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c50be0(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c50be0

// @f4 0x141c50c70
namespace f4m_141c50c70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2d7e0();

void FUN_141c50c70(void)
{
    FUN_141c2d7e0();
    return;
}
}   // namespace f4m_141c50c70

// @f4 0x141c50c80
namespace f4m_141c50c80 {
typedef void (*Handler)();

extern bool DAT_145c0bca9;
extern uint8_t DAT_145c0b7e5;
extern Handler DAT_145c0aa88;
extern Handler DAT_145c0aba8;
extern Handler DAT_145c0acc8;
extern Handler DAT_145c0ade8;
extern Handler DAT_145c0af08;
extern Handler DAT_145c0b028;
extern Handler DAT_145c0b148;
extern Handler DAT_145c0b268;
extern Handler DAT_145c0b388;
extern Handler DAT_145c0b4a8;
extern Handler DAT_145c0b5c8;
extern Handler DAT_145c0b6e8;

void FUN_141c50dc0();
void FUN_141c50ec0();
void FUN_141c50f20();
void FUN_141c50f40();
void FUN_141c50fe0();
void FUN_141c511e0();
void FUN_141c51200();
void FUN_141c51210();
void FUN_141c51040();

// Fills the handler table once; returns 1 on the first call and 0 afterwards.
int FUN_141c50c80()
{
    if (DAT_145c0bca9)
        return 0;
    DAT_145c0bca9 = true;
    DAT_145c0aa88 = FUN_141c50dc0;
    DAT_145c0b7e5 = 8;
    DAT_145c0b5c8 = FUN_141c50ec0;
    DAT_145c0aba8 = 0;
    DAT_145c0b148 = FUN_141c50f20;
    DAT_145c0ade8 = 0;
    DAT_145c0b268 = FUN_141c50f40;
    DAT_145c0af08 = 0;
    DAT_145c0b388 = FUN_141c50fe0;
    DAT_145c0acc8 = FUN_141c511e0;
    DAT_145c0b028 = FUN_141c51200;
    DAT_145c0b6e8 = FUN_141c51210;
    DAT_145c0b4a8 = FUN_141c51040;
    return 1;
}
}   // namespace f4m_141c50c80

// @f4 0x141c50d40
namespace f4m_141c50d40 {
extern "C" {
void FUN_141c511e0(void);
void FUN_141c51200(void);
void FUN_141c51210(void);
void FUN_141c51040(void);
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
void RegisterHandlerSlot_141c50d40(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    DAT_145c0aca0[idx] = (void*)&FUN_141c511e0;
    DAT_145c0ab80[idx] = 0;
    DAT_145c0b000[idx] = (void*)&FUN_141c51200;
    DAT_145c0adc0[idx] = 0;
    DAT_145c0b6c0[idx] = (void*)&FUN_141c51210;
    DAT_145c0aee0[idx] = 0;
    DAT_145c0b480[idx] = (void*)&FUN_141c51040;
}
}   // namespace f4m_141c50d40

// @f4 0x141c50ec0
namespace f4m_141c50ec0 {
void FUN_141c2d110(void* self, void** e);
void ProcessElements_141c50ec0(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) FUN_141c2d110(self, p + i); }
}   // namespace f4m_141c50ec0

// @f4 0x141c50f20
namespace f4m_141c50f20 {
void FUN_141c50f20(unsigned* dest, const unsigned* source)
{
    dest[0] = source[0];
    dest[1] = source[1];
}
}   // namespace f4m_141c50f20

// @f4 0x141c50fe0
namespace f4m_141c50fe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c50fe0(void* apArg1)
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
}   // namespace f4m_141c50fe0
