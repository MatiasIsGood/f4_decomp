// src/f4staging/f4blk_142210000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14221f1a0
namespace f4m_14221f1a0 {
struct Holder_14221f1a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* inner;
};

void* FUN_1420a3b70(void* inner);
void* FUN_14221f0a0(void* target, void* arg2, void* arg3, uint8_t arg4, uint8_t arg5);

void* FUN_14221f1a0(Holder_14221f1a0* holder, void* arg2, void* arg3, uint8_t arg4, uint8_t arg5)
{
    void* inner = FUN_1420a3b70(holder->inner);
    FUN_14221f0a0(inner, arg2, arg3, arg4, arg5);
    return arg2;
}
}   // namespace f4m_14221f1a0

// @f4 0x14221f360
namespace f4m_14221f360 {
struct Owner_14221f360 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1420a3b70(void* obj);
void FUN_14221f1f0(void* target, void* arg2, void* arg3, void* arg4, uint32_t stack20, uint8_t stack28, uint32_t stack30);

void* FUN_14221f360(Owner_14221f360* owner, void* arg2, void* arg3, void* arg4,
                    uint32_t a5, uint8_t a6, uint32_t a7)
{
    void* result = FUN_1420a3b70(owner->unk28);
    FUN_14221f1f0(result, arg2, arg3, arg4, a5, a6, a7);
    return arg2;
}
}   // namespace f4m_14221f360

// @f4 0x14221f3d0
namespace f4m_14221f3d0 {
struct Variant_14221f3d0
{
    int32_t bits;        
    uint64_t value;      
    uint64_t extra;      

    inline void Release();
};
void FUN_1420c6b30(uint32_t*);
void FUN_1420c6890(uint32_t*);

inline void Variant_14221f3d0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30((uint32_t*)this);
        else
            FUN_1420c6890((uint32_t*)this);
    }
}

struct Args_14221f3d0
{
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint8_t unk10;       
    int8_t unk11;        
    uint16_t unk12;      
    float flt14;         
    float flt18;         
};

struct Object_14221f3d0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint64_t unk40;      
    uint64_t unk48;      
    uint64_t unk50;      
    uint32_t unk58;      
    uint8_t flag5c;      
    uint8_t unk5d;       
    uint16_t unk5e;      
    uint32_t unk60;      
    int32_t unk64;       
    double dbl68;        
    double dbl70;        
};

struct Provider_14221f3d0
{
    uint64_t unk000;     
    uint64_t unk008;     
    uint64_t unk010;     
    uint64_t unk018;     
    uint64_t unk020;     
    uint64_t unk028;     
    uint64_t unk030;     
    uint64_t unk038;     
    uint64_t unk040;     
    uint64_t unk048;     
    uint64_t unk050;     
    uint64_t unk058;     
    uint64_t unk060;     
    uint64_t unk068;     
    uint64_t unk070;     
    uint64_t unk078;     
    uint64_t unk080;     
    uint64_t unk088;     
    uint64_t unk090;     
    uint64_t unk098;     
    uint64_t unk0a0;     
    uint64_t unk0a8;     
    uint64_t unk0b0;     
    uint64_t unk0b8;     
    uint64_t unk0c0;     
    uint64_t unk0c8;     
    uint64_t unk0d0;     
    uint64_t unk0d8;     
    uint64_t unk0e0;     
    uint64_t unk0e8;     
    uint64_t unk0f0;     
    uint64_t unk0f8;     
    uint64_t unk100;     
    uint64_t unk108;     
    uint64_t unk110;     
    uint64_t unk118;     
    uint64_t unk120;     
    uint64_t unk128;     
    uint64_t unk130;     
    uint64_t unk138;     
    uint64_t unk140;     
    uint64_t unk148;     
    uint64_t unk150;     
    uint64_t unk158;     
    uint64_t unk160;     
    uint64_t unk168;     
    uint64_t unk170;     
    uint64_t unk178;     
    uint64_t unk180;     
    uint64_t unk188;     
    uint64_t unk190;     
    uint64_t unk198;     
    uint64_t unk1a0;     
    uint64_t unk1a8;     
    uint64_t unk1b0;     
    uint64_t unk1b8;     
    uint64_t unk1c0;     
    uint64_t unk1c8;     
    uint64_t unk1d0;     
    uint64_t unk1d8;     
    uint64_t unk1e0;     
    uint64_t unk1e8;     
    uint64_t unk1f0;     
    uint64_t unk1f8;     
    uint64_t unk200;     
    uint64_t unk208;     
    uint64_t unk210;     
    uint64_t unk218;     
    uint64_t unk220;     
    uint64_t unk228;     
    uint64_t unk230;     
    uint64_t unk238;     
    uint64_t unk240;     
    uint64_t unk248;     
    uint64_t unk250;     
    uint64_t unk258;     
    uint64_t unk260;     
    uint64_t unk268;     
    uint64_t unk270;     
    uint64_t unk278;     
    uint64_t unk280;     
    uint64_t unk288;     
    uint64_t unk290;     
    uint64_t unk298;     
    uint64_t unk2a0;     
    uint64_t unk2a8;     
    uint64_t unk2b0;     
    uint64_t unk2b8;     
    uint64_t unk2c0;     
    uint64_t unk2c8;     
    uint64_t unk2d0;     
    uint64_t unk2d8;     
    uint64_t unk2e0;     
    uint64_t unk2e8;     
    uint64_t unk2f0;     
    uint64_t unk2f8;     
    uint64_t unk300;     
    uint64_t unk308;     
    uint64_t unk310;     
    uint64_t unk318;     
    uint64_t unk320;     
    uint64_t unk328;     
    void* unk330;        
};

struct Source_14221f3d0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint64_t unk40;      
    uint64_t unk48;      
    uint64_t unk50;      
    uint64_t unk58;      
    uint64_t unk60;      
    uint64_t unk68;      
    uint64_t unk70;      
    uint64_t unk78;      
    Provider_14221f3d0* provider80; 
};

struct State_14221f3d0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    Source_14221f3d0* source28; 
};

void FUN_142065bd0(Variant_14221f3d0* variant, void* handle, Args_14221f3d0* args);
void FUN_1420dbef0(Provider_14221f3d0* provider, Object_14221f3d0** result, void* data, int flags, Variant_14221f3d0* variant);
void FUN_1420d1b30(uint64_t* slot, void* value);

Object_14221f3d0** FUN_14221f3d0(State_14221f3d0* state, Object_14221f3d0** result, Args_14221f3d0* args, void* handle, void* extra)
{
    *result = 0;

    Variant_14221f3d0 variant;
    FUN_142065bd0(&variant, handle, args);

    Provider_14221f3d0* provider = state->source28->provider80;
    FUN_1420dbef0(provider, result, provider->unk330, 1, &variant);

    FUN_1420d1b30(&(*result)->unk50, extra);

    (*result)->flag5c |= 1;
    (*result)->flag5c &= 0xfd;
    (*result)->unk60 = args->unk08;
    (*result)->unk64 = args->unk11;
    (*result)->dbl68 = (double)args->flt14;
    (*result)->dbl70 = (double)args->flt18;

    variant.Release();
    return result;
}
}   // namespace f4m_14221f3d0

// @f4 0x14221f7b0
namespace f4m_14221f7b0 {
extern uint64_t FUN_1420a3b70(uint64_t);
extern void FUN_14221f600(uint64_t, uint64_t, uint64_t);

uint64_t FUN_14221f7b0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1420a3b70((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  FUN_14221f600((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_14221f7b0

// @f4 0x14221f7f0
namespace f4m_14221f7f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object6* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x320];
    unsigned char m320;
    uint8_t pad321[0x7];
    unsigned char m328;
    uint8_t pad329[0x97];
    unsigned char m3c0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    unsigned char m60;
    uint8_t pad61[0xb];
    unsigned char m6c;
    uint8_t pad6d[0xb];
    int m78;
};

struct Object7
{
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    unsigned char m10;
    signed char m11;
    unsigned char m12;
    unsigned char m13;
};

struct Object8
{
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    unsigned char m10;
    signed char m11;
    unsigned char m12;
    unsigned char m13;
};

extern "C" void* FUN_142065bd0(void*, void*, void*, void*);
extern "C" void FUN_1420c6890(void*);
extern "C" void FUN_1420c6b30(void*);
extern "C" void* FUN_1420d1b30(void*, void*);
extern "C" void* FUN_1420dbef0(void*, void*, void*, int, void*);
extern "C" unsigned char FUN_14220b080(Object8*);

void* FUN_14221f7f0(Object2* apArg1, Object* apArg2, Object7* apArg3, void* apArg4, void* apArg5)
{
    struct { int m0; uint8_t pad[0x1c]; } tmp_o;
    int& tmp = tmp_o.m0;
    apArg2->m0 = 0;
    FUN_142065bd0(&tmp, apArg4, apArg3, apArg4);
    Object5* value2 = (Object5*)&apArg1->m28->m80->m328;
    if (apArg1->m28->m80->m3c0 == 0)
    {
        value2 = (Object5*)&apArg1->m28->m80->m320;
    }
    Object4* value3 = apArg1->m28->m80;
    FUN_1420dbef0(apArg1->m28->m80, apArg2, value2->m0, 1, &tmp);
    FUN_1420d1b30(&apArg2->m0->m50, apArg5);
    Object8* sub = (Object8*)&apArg2->m0->m60;
    Object6* value7 = apArg2->m0;
    sub->m0 = apArg3->m0;
    sub->m4 = apArg3->m4;
    sub->m8 = apArg3->m8;
    sub->mc = apArg3->mc;
    sub->m10 = apArg3->m10;
    sub->m11 = apArg3->m11;
    sub->m12 = apArg3->m12;
    sub->m13 = apArg3->m13;
    if (value7->m6c == 0)
    {
        unsigned char result4 = FUN_14220b080(sub);
        value7->m6c = result4;
    }
    apArg2->m0->m5c |= 1;
    apArg2->m0->m5c &= -3;
    if (value3->m3c0 != 0)
    {
        apArg2->m0->m78 = apArg3->m11;
    }
    uint32_t value = (uint32_t)tmp;
    if ((int)(value & 0x1f) > 9)
    {
        uint32_t shifted = value >> 9;
        if ((uint8_t)shifted & 1)
        {
            FUN_1420c6b30(&tmp);
        }
        else
        {
            FUN_1420c6890(&tmp);
        }
    }
    return apArg2;
}
}   // namespace f4m_14221f7f0

// @f4 0x14221fa80
namespace f4m_14221fa80 {
extern uint64_t FUN_1420a3b70(uint64_t);
extern void FUN_14221f920(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14221fa80(int64_t argument1,uint64_t argument2,uint64_t argument3,uint32_t argument4)
{
  uint64_t value1;

  value1 = FUN_1420a3b70((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  FUN_14221f920((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return argument2;
}
}   // namespace f4m_14221fa80

// @f4 0x14221fe30
namespace f4m_14221fe30 {
extern uint64_t FUN_1420a3b70(uint64_t);
extern void FUN_14221fca0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14221fe30(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint64_t value1;

  value1 = FUN_1420a3b70((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  FUN_14221fca0((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return argument2;
}
}   // namespace f4m_14221fe30

// @f4 0x14221ff60
namespace f4m_14221ff60 {
extern uint64_t FUN_1420a3b70(uint64_t);
extern void FUN_14221fe80(uint64_t, uint64_t, uint64_t);

uint64_t FUN_14221ff60(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1420a3b70((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  FUN_14221fe80((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_14221ff60

// @f4 0x14221ffa0
namespace f4m_14221ffa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object5* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x378];
    void* m378;
};

struct Object5
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    unsigned char m60;
    uint8_t pad61[0x7];
    unsigned char m68;
};

struct Object6
{
    uint8_t pad0[0x18];
    Object7* m18;
    Object8* m20;
};

struct Object7
{
    void* m0;
};

struct Object8
{
    void* m0;
};

extern "C" void FUN_1420c6890();
extern "C" void FUN_1420c6b30();
void* FUN_142065bd0(void*, void*, void*, void*);
void* FUN_1420d1b30(void*, void*);
bool FUN_1420dbef0(void*, void*, void*, uint32_t, void*);
void FUN_1421ab6f0(void*, unsigned __int64);

struct Value
{
    uint32_t m0;
    uint8_t pad[0x1c];
};

void FUN_1420c6b30(Value*);
void FUN_1420c6890(Value*);

void* FUN_14221ffa0(Object2* apArg1, Object* apArg2, Object6* apArg3, void* apArg4, void* apArg5)
{
    Value tmp;
    apArg2->m0 = 0;
    FUN_142065bd0(&tmp, apArg4, apArg3, apArg4);
    FUN_1420dbef0(apArg1->m28->m80, apArg2, apArg1->m28->m80->m378, 1, &tmp);
    FUN_1420d1b30(&apArg2->m0->m50, apArg5);
    (&apArg2->m0->m5c)[0] |= 1;
    (&apArg2->m0->m5c)[0] &= 0xfd;
    FUN_1421ab6f0(&apArg2->m0->m60, (((unsigned __int64)apArg3->m18->m0) & 0xfffffffffffffffc) + 0xc);
    FUN_1421ab6f0(&apArg2->m0->m68, (((unsigned __int64)apArg3->m20->m0) & 0xfffffffffffffffc) + 0xc);
    uint32_t flags = (&tmp.m0)[0];
    if ((int)(flags & 0x1f) > 9)
    {
        if ((((uint8_t)(flags >> 9)) & 1) != 0)
        {
            FUN_1420c6b30(&tmp);
            return apArg2;
        }
        FUN_1420c6890(&tmp);
    }
    return apArg2;
}
}   // namespace f4m_14221ffa0
