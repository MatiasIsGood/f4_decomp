// src/f4staging/f4blk_141c40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141c4e100
namespace f4m_141c4e100 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_145c0b6c0[];

void FUN_141c4e100(int64_t argument1)



{

  int64_t *value1;

  int64_t value2;

  int64_t value3;

  uint32_t *value4;

  

  value3 = 0;

  value4 = (uint32_t *)(argument1 + 0x14);

  value1 = (int64_t *)(argument1 + 0x30);

  value2 = 3;

  do {

    if (*value1 != 0) {

      (*reinterpret_cast<const StoredCallback1*>(((int64_t)(int)value4[3] * 8 + reinterpret_cast<uintptr_t>(DAT_145c0b6c0))))((uint64_t)(*value1), (uint64_t)(*value4), (uint64_t)(*(uint8_t *)(value3 + 0x2c + argument1)));

    }

    value3 = value3 + 1;

    value1 = value1 + 1;

    value4 = value4 + 1;

    value2 = value2 + -1;

  } while (value2 != 0);

  return;

}
}   // namespace f4m_141c4e100

// @f4 0x141c4e180
namespace f4m_141c4e180 {
extern void (*DAT_145c0b360[])(void*);

struct SlotTable_141c4e180
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t kinds[3];
    uint32_t unk2c;
    void* handles[3];
};

void FUN_141c4e180(SlotTable_141c4e180* table)
{
    uint32_t* countSlot = table->kinds;
    void** handleSlot = table->handles;
    uint64_t remaining = 3;
    while (remaining != 0)
    {
        void* handle = *handleSlot;
        if (handle != 0)
        {
            DAT_145c0b360[(int)*countSlot](handle);
        }
        *handleSlot = 0;
        *(countSlot - 3) = 0;
        *countSlot = 0;
        ++countSlot;
        ++handleSlot;
        --remaining;
    }
}
}   // namespace f4m_141c4e180

// @f4 0x141c4e200
namespace f4m_141c4e200 {
struct NiFloatKey; // src: PDB 1.10.155
struct NiAnimationKey; // src: PDB 1.10.155

struct NiRotKey // src: PDB 1.10.155
{
    char pad0[0x14];
};

struct NiEulerRotKey : NiRotKey // src: PDB 1.10.155
{
    unsigned int m_uiNumKeys[3];     // +0x14
    int m_eType[3];                  // +0x20
    unsigned char m_ucSizes[3];      // +0x2C
    char pad2F;                      // +0x2F
    NiFloatKey* m_apkKeys[3];        // +0x30
    unsigned int m_uiLastIdx[3];     // +0x48
    void __fastcall ReplaceKeys(unsigned char ucIndex, unsigned int uiNumKeys, NiFloatKey* pkKeys);
};

extern void (*DAT_145c0b360[])(void*); // src: PDB 1.10.155

void __fastcall NiEulerRotKey::ReplaceKeys(
    unsigned char ucIndex,
    unsigned int uiNumKeys,
    NiFloatKey* pkKeys) // src: PDB 1.10.155
{
    if (this->m_apkKeys[ucIndex] != nullptr)
        DAT_145c0b360[this->m_eType[ucIndex]](this->m_apkKeys[ucIndex]);
    this->m_apkKeys[ucIndex] = pkKeys;
    this->m_uiNumKeys[ucIndex] = uiNumKeys;
    this->m_uiLastIdx[ucIndex] = 0;
}
}   // namespace f4m_141c4e200

// @f4 0x141c4e270
namespace f4m_141c4e270 {
struct BoundsSource_141c4e270 {
    uint8_t unk00[0x14];      
    uint32_t counts[3];       
    uint8_t unk20[0xc];       
    uint8_t strides[3];       
    uint8_t unk2f;            
    uint8_t* arrays[3];       
};

void FUN_141c4e270(BoundsSource_141c4e270* source, float* minOut, float* maxOut)
{
    *minOut = 3.4028234663852886e+38f;
    uint8_t* stridePtr = source->strides;
    *maxOut = -3.4028234663852886e+38f;
    uint8_t** arrayPtr = source->arrays;
    uint32_t* countPtr = source->counts;
    uint64_t remaining = 3;

    do
    {
        uint32_t count = *countPtr;
        if (count != 0)
        {
            uint8_t stride = *stridePtr;
            uint8_t* values = *arrayPtr;
            uint32_t offset = stride * (count - 1);
            uint8_t* last = values + offset;
            if (values != 0 && last != 0)
            {
                float firstValue = *(float*)values;
                float currentMin = *minOut;
                if (currentMin >= firstValue)
                    currentMin = firstValue;
                *minOut = currentMin;

                float lastValue = *(float*)last;
                *maxOut = (*maxOut > lastValue) ? *maxOut : lastValue;
            }
        }
        ++countPtr;
        ++arrayPtr;
        ++stridePtr;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141c4e270

// @f4 0x141c4e310
namespace f4m_141c4e310 {
extern int DAT_145c0bc5c;
int FUN_141c4d4d0(void*);

void* FUN_141c4e310(void* apArg1)
{
    DAT_145c0bc5c = FUN_141c4d4d0(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4e310

// @f4 0x141c4e350
namespace f4m_141c4e350 {
extern void (*DAT_145c0aaf8)();
extern void* DAT_145c0ac18;
extern void (*DAT_145c0ad38)();
extern void* DAT_145c0ae58;
extern void* DAT_145c0af78;
extern void (*DAT_145c0b098)();
extern void (*DAT_145c0b1b8)();
extern void (*DAT_145c0b2d8)();
extern void (*DAT_145c0b3f8)();
extern void* DAT_145c0b758;
extern void (*DAT_145c0b638)();
extern void (*DAT_145c0b518)();
extern uint8_t DAT_145c0b7f3;
extern bool DAT_145c0bc71;

void FUN_141c4e480();
void FUN_141c4e590();
void FUN_141c4e920();
void DAT_141c4ea10();
void FUN_141c4e740();
void FUN_141c4e5f0();
void FUN_141c4e620();
void FUN_141c4e6e0();

int FUN_141c4e350()
{
    if (DAT_145c0bc71) {
        return 0;
    }
    DAT_145c0bc71 = true;
    DAT_145c0aaf8 = FUN_141c4e480;
    DAT_145c0b7f3 = 20;
    DAT_145c0b638 = FUN_141c4e590;
    DAT_145c0ac18 = 0;
    DAT_145c0b1b8 = FUN_141c4e5f0;
    DAT_145c0ae58 = 0;
    DAT_145c0b2d8 = FUN_141c4e620;
    DAT_145c0af78 = 0;
    DAT_145c0b3f8 = FUN_141c4e6e0;
    DAT_145c0b758 = 0;
    DAT_145c0ad38 = FUN_141c4e920;
    DAT_145c0b098 = DAT_141c4ea10;
    DAT_145c0b518 = FUN_141c4e740;
    return 1;
}
}   // namespace f4m_141c4e350

// @f4 0x141c4e410
namespace f4m_141c4e410 {
extern void* DAT_145c0aca0[];
extern unsigned __int64 DAT_145c0ab80[];
extern void* DAT_145c0b000[];
extern char DAT_141c4ea10[];
extern unsigned __int64 DAT_145c0adc0[];
extern unsigned __int64 DAT_145c0aee0[];
extern unsigned __int64 DAT_145c0b6c0[];
extern void* DAT_145c0b480[];
void FUN_141c4e920();
void FUN_141c4e740();

void FUN_141c4e410(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4e920;
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c4ea10;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4e740;
}
}   // namespace f4m_141c4e410

// @f4 0x141c4e590
namespace f4m_141c4e590 {
struct Element20_141c4e590 { uint32_t v[5]; };
void FUN_141c2d7a0(void* self, Element20_141c4e590* e);
void ProcessElements_141c4e590(void* self, Element20_141c4e590* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) FUN_141c2d7a0(self, p + i); }
}   // namespace f4m_141c4e590

// @f4 0x141c4e5f0
namespace f4m_141c4e5f0 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void FUN_141c4e5f0(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c4e5f0

// @f4 0x141c4e6e0
namespace f4m_141c4e6e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c4e6e0(void* apArg1)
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
}   // namespace f4m_141c4e6e0

// @f4 0x141c4e920
namespace f4m_141c4e920 {
// src: PC_PDB_2019 0x141c4e920

class NiAnimationKey {
public:
    float m_fTime;                                          // 0x00
};

class NiColor {
public:
    float r;                                                // 0x00
    float g;                                                // 0x04
    float b;                                                // 0x08
    float a;                                                // 0x0c

    NiColor operator*(float f) const
    {
        NiColor out(*this);
        out.r *= f;
        out.g *= f;
        out.b *= f;
        out.a *= f;
        return out;
    }

    NiColor operator+(const NiColor& other) const
    {
        NiColor out(*this);
        out.r += other.r;
        out.g += other.g;
        out.b += other.b;
        out.a += other.a;
        return out;
    }
};

class NiColorKey : public NiAnimationKey {
public:
    NiColor m_Color;                                        // 0x04
};

class NiLinColorKey : public NiColorKey {
public:
    static void Interpolate(float fTime, NiAnimationKey const* pkKey0,
                            NiAnimationKey const* pkKey1, void* pvResult);
};

void NiLinColorKey::Interpolate(float fTime, NiAnimationKey const* pkKey0,
                                NiAnimationKey const* pkKey1, void* pvResult)
{
    const NiColorKey* key0 = (const NiColorKey*)pkKey0;
    const NiColorKey* key1 = (const NiColorKey*)pkKey1;
    NiColor* result = (NiColor*)pvResult;

    *result = key1->m_Color * fTime + key0->m_Color * (1.0f - fTime);
}
}   // namespace f4m_141c4e920

// @f4 0x141c4e9f0
namespace f4m_141c4e9f0 {
extern int DAT_145c0bc6c;
int FUN_141c4e350(void*);

void* FUN_141c4e9f0(void* apArg1)
{
    DAT_145c0bc6c = FUN_141c4e350(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4e9f0

// @f4 0x141c4ea10
namespace f4m_141c4ea10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2d7e0();

void FUN_141c4ea10(void)
{
    FUN_141c2d7e0();
    return;
}
}   // namespace f4m_141c4ea10

// @f4 0x141c4ea20
namespace f4m_141c4ea20 {
extern void (*DAT_145c0aa68)();
extern void* DAT_145c0ab88;
extern void (*DAT_145c0aca8)();
extern void* DAT_145c0adc8;
extern void* DAT_145c0aee8;
extern void (*DAT_145c0b008)();
extern void (*DAT_145c0b128)();
extern void (*DAT_145c0b248)();
extern void (*DAT_145c0b368)();
extern void (*DAT_145c0b488)();
extern void (*DAT_145c0b5a8)();
extern void (*DAT_145c0b6c8)();
extern uint8_t DAT_145c0b7e1;
extern bool DAT_145c0bc79;

void FUN_141c4eb60();
void FUN_141c4ec60();
void FUN_141c4ecc0();
void FUN_141c4ece0();
void FUN_141c4ed80();
void FUN_141c4ede0();
void FUN_141c4ef80();
void FUN_141c4efb0();
void FUN_141c4efc0();

uint32_t FUN_141c4ea20()
{
    if (DAT_145c0bc79) {
        return 0;
    }
    DAT_145c0bc79 = true;
    DAT_145c0aa68 = FUN_141c4eb60;
    DAT_145c0b7e1 = 8;
    DAT_145c0b5a8 = FUN_141c4ec60;
    DAT_145c0ab88 = 0;
    DAT_145c0b128 = FUN_141c4ecc0;
    DAT_145c0adc8 = 0;
    DAT_145c0b248 = FUN_141c4ece0;
    DAT_145c0aee8 = 0;
    DAT_145c0b368 = FUN_141c4ed80;
    DAT_145c0aca8 = FUN_141c4ef80;
    DAT_145c0b008 = FUN_141c4efb0;
    DAT_145c0b6c8 = FUN_141c4efc0;
    DAT_145c0b488 = FUN_141c4ede0;
    return 1;
}
}   // namespace f4m_141c4ea20

// @f4 0x141c4eae0
namespace f4m_141c4eae0 {
extern "C" {
void FUN_141c4ef80(void);
void FUN_141c4efb0(void);
void FUN_141c4efc0(void);
void FUN_141c4ede0(void);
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
void RegisterHandlerSlot_141c4eae0(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    DAT_145c0aca0[idx] = (void*)&FUN_141c4ef80;
    DAT_145c0ab80[idx] = 0;
    DAT_145c0b000[idx] = (void*)&FUN_141c4efb0;
    DAT_145c0adc0[idx] = 0;
    DAT_145c0b6c0[idx] = (void*)&FUN_141c4efc0;
    DAT_145c0aee0[idx] = 0;
    DAT_145c0b480[idx] = (void*)&FUN_141c4ede0;
}
}   // namespace f4m_141c4eae0

// @f4 0x141c4ec60
namespace f4m_141c4ec60 {
void FUN_141c2d110(void* self, void** e);
void ProcessElements_141c4ec60(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) FUN_141c2d110(self, p + i); }
}   // namespace f4m_141c4ec60

// @f4 0x141c4ecc0
namespace f4m_141c4ecc0 {
void FUN_141c4ecc0(unsigned* dest, const unsigned* source)
{
    dest[0] = source[0];
    dest[1] = source[1];
}
}   // namespace f4m_141c4ecc0

// @f4 0x141c4ed80
namespace f4m_141c4ed80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c4ed80(void* apArg1)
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
}   // namespace f4m_141c4ed80

// @f4 0x141c4ef80
namespace f4m_141c4ef80 {
float FUN_141c56c80(uint64_t, float, float);

float FUN_141c4ef80(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const float value1 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value2 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float callResult1 = FUN_141c56c80(arg1, value2, value1);
    *reinterpret_cast<float*>(arg4) = callResult1;
    return callResult1;
}
}   // namespace f4m_141c4ef80

// @f4 0x141c4efb0
namespace f4m_141c4efb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2d170();

void FUN_141c4efb0(void)
{
    FUN_141c2d170();
    return;
}
}   // namespace f4m_141c4efb0

// @f4 0x141c4efc0
namespace f4m_141c4efc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c4efc0()
{
}
}   // namespace f4m_141c4efc0

// @f4 0x141c4efd0
namespace f4m_141c4efd0 {
extern int DAT_145c0bc74;
int FUN_141c4ea20(void*);

void* FUN_141c4efd0(void* apArg1)
{
    DAT_145c0bc74 = FUN_141c4ea20(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4efd0

// @f4 0x141c4eff0
namespace f4m_141c4eff0 {
// Forward declarations for callee functions // src: PDB 1.10.155
__int64 FUN_141c4f150(void); // NiLinPosKey::CreateFromStream
__int64 FUN_141c4f250(void); // NiLinPosKey::SaveToStream
__int64 FUN_141c4f2b0(void); // NiLinPosKey::Copy
__int64 FUN_141c4f2d0(void); // NiLinPosKey::CreateArray
__int64 FUN_141c4f370(void); // NiLinPosKey::DeleteArray
__int64 FUN_141c4f5a0(void); // NiLinPosKey::ComputeMaxCurvature
__int64 FUN_141c4f5b0(void); // NiLinPosKey::Interpolate
__int64 FUN_141c4f610(void); // NiLinPosKey::InterpolateD1
__int64 FUN_141c4f650(void); // NiLinPosKey::InterpolateD2
__int64 FUN_141c4f750(void); // NiLinPosKey::Equal
__int64 FUN_141c4f760(void); // NiLinPosKey::FillDerivedVals
__int64 FUN_141c4f3d0(void); // NiLinPosKey::Insert

// Globals from DECLS.txt
extern unsigned __int64 DAT_145c0aa98;
extern unsigned __int64 DAT_145c0abb8;
extern unsigned __int64 DAT_145c0acd8;
extern unsigned __int64 DAT_145c0adf8;
extern unsigned __int64 DAT_145c0af18;
extern unsigned __int64 DAT_145c0b038;
extern unsigned __int64 DAT_145c0b158;
extern unsigned __int64 DAT_145c0b278;
extern unsigned __int64 DAT_145c0b398;
extern unsigned __int64 DAT_145c0b4b8;
extern unsigned __int64 DAT_145c0b5d8;
extern unsigned __int64 DAT_145c0b6f8;
extern unsigned char DAT_145c0b7e7;
extern unsigned char DAT_145c0bc81;

// NiLinPosKey::RegisterLoader // src: PDB 1.10.155
__int64 FUN_141c4eff0(void)
{
    if (DAT_145c0bc81)
        return 0;
    DAT_145c0bc81 = 1;
    DAT_145c0b7e7 = 16;
    DAT_145c0aa98 = (__int64)FUN_141c4f150;
    DAT_145c0b5d8 = (__int64)FUN_141c4f250;
    DAT_145c0b158 = (__int64)FUN_141c4f2b0;
    DAT_145c0b278 = (__int64)FUN_141c4f2d0;
    DAT_145c0b398 = (__int64)FUN_141c4f370;
    DAT_145c0abb8 = (__int64)FUN_141c4f5a0;
    DAT_145c0acd8 = (__int64)FUN_141c4f5b0;
    DAT_145c0adf8 = (__int64)FUN_141c4f610;
    DAT_145c0af18 = (__int64)FUN_141c4f650;
    DAT_145c0b038 = (__int64)FUN_141c4f750;
    DAT_145c0b6f8 = (__int64)FUN_141c4f760;
    DAT_145c0b4b8 = (__int64)FUN_141c4f3d0;
    return 1;
}
}   // namespace f4m_141c4eff0
