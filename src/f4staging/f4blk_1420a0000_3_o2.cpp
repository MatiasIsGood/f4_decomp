// src/f4staging/f4blk_1420a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1420a3190
namespace f4m_1420a3190 {
struct Inner_1420a3190
{
    void** vtable;              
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
    uint64_t unk80;
    void* unk88;                
};

struct Middle_1420a3190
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a3190* inner;     
};

struct Outer_1420a3190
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    Middle_1420a3190* middle;   
};

void* FUN_1420a3190(Outer_1420a3190* outer)
{
    Inner_1420a3190* inner = outer->middle->inner;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Inner_1420a3190*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace f4m_1420a3190

// @f4 0x1420a31d0
namespace f4m_1420a31d0 {
struct Inner_1420a31d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    void* unk88;
};

struct Middle_1420a31d0
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a31d0* innerC8;
};

struct Outer_1420a31d0
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    Middle_1420a31d0* middle1F0;
};

void* FUN_1420a31d0(Outer_1420a31d0* outer)
{
    Inner_1420a31d0* inner = outer->middle1F0->innerC8;
    if (inner->unk88 == 0)
        inner->unk50();
    return inner->unk88;
}
}   // namespace f4m_1420a31d0

// @f4 0x1420a3210
namespace f4m_1420a3210 {
struct Inner_1420a3210
{
    void** vtable;              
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
    uint64_t unk80;
    void* unk88;                
};

struct Middle_1420a3210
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a3210* innerC8;   
};

struct Outer_1420a3210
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    Middle_1420a3210* middle1D0; 
};

void* FUN_1420a3210(Outer_1420a3210* outer)
{
    Inner_1420a3210* inner = outer->middle1D0->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Inner_1420a3210*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace f4m_1420a3210

// @f4 0x1420a3260
namespace f4m_1420a3260 {
struct LazyObject_1420a3260
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct Holder_1420a3260
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    void* unk1E8;
};

struct Inner_1420a3260
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    LazyObject_1420a3260* unkC8;
};

void* FUN_1420a3260(Holder_1420a3260* holder)
{
    Inner_1420a3260* inner = static_cast<Inner_1420a3260*>(holder->unk1E8);
    LazyObject_1420a3260* obj = inner->unkC8;
    if (obj->unk88 == 0)
        obj->unk50();
    return obj->unk88;
}
}   // namespace f4m_1420a3260

// @f4 0x1420a32e0
namespace f4m_1420a32e0 {
struct Inner_1420a32e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();

    uint8_t unk88[0x80];         
    void* unk108;                
};

struct Middle_1420a32e0
{
    uint8_t unk00[0xc8];         
    Inner_1420a32e0* inner;      
};

struct Outer_1420a32e0
{
    uint8_t unk00[0x1f8];        
    Middle_1420a32e0* middle;    
};

void* FUN_1420a32e0(Outer_1420a32e0* outer)
{
    Inner_1420a32e0* inner = outer->middle->inner;
    if (inner->unk108 == 0)
        inner->unk50();
    return inner->unk108;
}
}   // namespace f4m_1420a32e0

// @f4 0x1420a3320
namespace f4m_1420a3320 {
struct Inner_1420a3320
{
    void** vtable;              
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
    uint64_t unk80;
    void* unk88;                
};

struct Middle_1420a3320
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a3320* innerC8;   
};

struct Outer_1420a3320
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    Middle_1420a3320* middle1D8; 
};

void* FUN_1420a3320(Outer_1420a3320* outer)
{
    Inner_1420a3320* inner = outer->middle1D8->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Inner_1420a3320*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace f4m_1420a3320

// @f4 0x1420a3360
namespace f4m_1420a3360 {
struct Inner_1420a3360
{
    void** vtable;              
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
    uint64_t unk80;
    void* unk88;                
};

struct Middle_1420a3360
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a3360* innerC8;   
};

struct Outer_1420a3360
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    Middle_1420a3360* middle220; 
};

void* FUN_1420a3360(Outer_1420a3360* outer)
{
    Inner_1420a3360* inner = outer->middle220->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Inner_1420a3360*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace f4m_1420a3360

// @f4 0x1420a33a0
namespace f4m_1420a33a0 {
struct Inner_1420a33a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct Middle_1420a33a0
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a33a0* innerC8;
};

struct Outer_1420a33a0
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    Middle_1420a33a0* middle200;
};

void* FUN_1420a33a0(Outer_1420a33a0* outer)
{
    Inner_1420a33a0* inner = outer->middle200->innerC8;
    if (inner->unk88 == 0)
        inner->unk50();
    return inner->unk88;
}
}   // namespace f4m_1420a33a0

// @f4 0x1420a33e0
namespace f4m_1420a33e0 {
struct Inner_1420a33e0
{
    void** vtable;                 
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
    uint64_t unk80;                
    void* unk88;                   
};

struct Middle_1420a33e0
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
    uint64_t unk80;                
    uint64_t unk88;                
    uint64_t unk90;                
    uint64_t unk98;                
    uint64_t unkA0;                
    uint64_t unkA8;                
    uint64_t unkB0;                
    uint64_t unkB8;                
    uint64_t unkC0;                
    Inner_1420a33e0* innerC8;      
};

struct Outer_1420a33e0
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
    uint64_t unk80;                
    uint64_t unk88;                
    uint64_t unk90;                
    uint64_t unk98;                
    uint64_t unkA0;                
    uint64_t unkA8;                
    uint64_t unkB0;                
    uint64_t unkB8;                
    uint64_t unkC0;                
    uint64_t unkC8;                
    uint64_t unkD0;                
    uint64_t unkD8;                
    uint64_t unkE0;                
    uint64_t unkE8;                
    uint64_t unkF0;                
    uint64_t unkF8;                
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
    uint64_t unk1A0;               
    uint64_t unk1A8;               
    uint64_t unk1B0;               
    uint64_t unk1B8;               
    uint64_t unk1C0;               
    uint64_t unk1C8;               
    uint64_t unk1D0;               
    uint64_t unk1D8;               
    uint64_t unk1E0;               
    uint64_t unk1E8;               
    uint64_t unk1F0;               
    uint64_t unk1F8;               
    uint64_t unk200;               
    uint64_t unk208;               
    Middle_1420a33e0* middle210;   
};

void* FUN_1420a33e0(Outer_1420a33e0* outer)
{
    Inner_1420a33e0* inner = outer->middle210->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Inner_1420a33e0*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace f4m_1420a33e0

// @f4 0x1420a3420
namespace f4m_1420a3420 {
namespace Scaleform { namespace GFx {
struct ASString
{
    unsigned char data[8];
};
namespace AS3 {
namespace ClassTraits { struct Traits; }
namespace Instances { namespace fl { struct Namespace; } }
} } }

namespace Scaleform { namespace GFx { namespace AS3 {

struct VMAppDomain;

struct MultinameHashGetFn
{
};

ClassTraits::Traits** FUN_1420a02b0(MultinameHashGetFn* self, const GFx::ASString& name, const Instances::fl::Namespace& ns);

struct VMAppDomain
{
    void* pad00[5];
    VMAppDomain* ParentDomain;
    MultinameHashGetFn ClassTraitsSet;
    void* pad38[4];
};

// src: REASONED 0x1420a3420 - the shared name for this body is bound to the sibling at 0x1420a3470.
ClassTraits::Traits** FUN_1420a3420(VMAppDomain* self, const GFx::ASString& name, const Instances::fl::Namespace& ns)
{
    VMAppDomain* parent = self->ParentDomain;
    if (parent != 0)
    {
        ClassTraits::Traits** result = FUN_1420a3420(parent, name, ns);
        if (result != 0)
            return result;
    }
    return FUN_1420a02b0(&self->ClassTraitsSet, name, ns);
}

} } }
}   // namespace f4m_1420a3420

// @f4 0x1420a3470
namespace f4m_1420a3470 {
uint8_t * * FUN_1420a03e0(uint8_t *, uint8_t *);

uint8_t * * FUN_1420a3470(uint8_t *self,uint8_t *a1)
{
    uint8_t **v1;

    if ((*(uint8_t **)(self + 0x28) != (uint8_t *)0x0) && (v1 = FUN_1420a3470(*(uint8_t **)(self + 0x28),a1), v1 != (uint8_t **)0x0)) {
        return v1;
    }
    v1 = FUN_1420a03e0((uint8_t *)(self + 0x30),a1);
    return v1;
}
}   // namespace f4m_1420a3470

// @f4 0x1420a3550
namespace f4m_1420a3550 {
// src: PC_PDB_2019 0x1420a3550

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {
class Traits;
}

class Value {
public:
    enum Kind {
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kObject = 5,
        kFunction = 7,
        kString = 10,
        kThunk = 11,
        kNamespace = 13
    };

    uint32_t Flags;
    uint32_t pad04;
    uint64_t pad08;
    union {
        void* VStr;
        struct Object* VObj;
        struct Namespace* VNs;
        ClassTraits::Traits* VCTraits;
    } value;

    Kind GetKind() const {
        return static_cast<Kind>(Flags & 0x1f);
    }
};

namespace ClassTraits {

class Traits {
public:
    uint64_t unk00[5];
    Traits* pTraits;
};

} // namespace ClassTraits

struct TraitsBase {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void InitClassTraits() = 0;

    uint64_t unk08[16];
    ClassTraits::Traits* pClassTraits;
};

struct Object {
    uint64_t unk00[5];
    TraitsBase* pTraits;
};

struct Namespace {
    uint64_t unk00[5];
    ClassTraits::Traits* pTraits;
};

class VM {
public:
    uint64_t unk00[59];
    ClassTraits::Traits* TraitsNull;      // +0x1d8
    ClassTraits::Traits* TraitsFunction;  // +0x1e0
    ClassTraits::Traits* TraitsObject;    // +0x1e8
    ClassTraits::Traits* TraitsBoolean;   // +0x1f0
    ClassTraits::Traits* TraitsNumber;    // +0x1f8
    ClassTraits::Traits* TraitsInt;       // +0x200
    ClassTraits::Traits* TraitsUInt;      // +0x208
    ClassTraits::Traits* TraitsString;    // +0x210

    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
};

const ClassTraits::Traits& VM::GetClassTraits(const Value& v) const {
    switch (v.GetKind()) {
    case 1:
        return *TraitsBoolean;
    case 2:
        return *TraitsInt;
    case 3:
        return *TraitsUInt;
    case 4:
        return *TraitsNumber;
    case 10:
        return v.value.VStr ? *TraitsString : *TraitsNull;
    case 13:
        return *v.value.VNs->pTraits;
    case 11:
        return *TraitsFunction;
    case 5:
    case 7:
    case 14:
    case 15:
    case 16:
    case 17:
        return *TraitsObject;
    case 9:
        return *reinterpret_cast<const ClassTraits::Traits*>(v.value.VCTraits);
    default: {
        Object* obj = v.value.VObj;
        if (obj) {
            TraitsBase* tr = obj->pTraits;
            if (!tr->pClassTraits) {
                tr->InitClassTraits();
            }
            return *tr->pClassTraits->pTraits;
        }
        return *TraitsNull;
    }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a3550

// @f4 0x1420a37a0
namespace f4m_1420a37a0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a37a0();
};

int BGSActionData::FUN_1420a37a0() {
    return 0;
}
}   // namespace f4m_1420a37a0

// @f4 0x1420a37b0
namespace f4m_1420a37b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {

class Traits {
public:
    unsigned char _reserved[208];
};

namespace fl {
struct XML : Traits {};
struct XMLList : Traits {};
} // namespace fl

} // namespace ClassTraits

template <class T>
struct SPtr {
    T* Ptr;
    operator T*() const { return Ptr; }
};

struct VM {};

struct XMLSupport {
    virtual ~XMLSupport() {}
    unsigned char _reserved[40];
};

struct XMLSupportImpl : XMLSupport {
    VM& VMRef;
    SPtr<ClassTraits::fl::XML> TraitsXML;
    SPtr<ClassTraits::fl::XMLList> TraitsXMLList;

    virtual ClassTraits::Traits const* GetClassTraitsXML() const;
};

// src: PC_PDB_2019 0x1420a37b0
ClassTraits::Traits const* XMLSupportImpl::GetClassTraitsXML() const {
    return TraitsXML;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a37b0

// @f4 0x1420a37c0
namespace f4m_1420a37c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a37c0();
};

int BGSActionData::FUN_1420a37c0() {
    return 0;
}
}   // namespace f4m_1420a37c0

// @f4 0x1420a37d0
namespace f4m_1420a37d0 {
// src: PC_PDB_2019 0x1420a37d0
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {

struct Traits {
};

} // namespace ClassTraits

namespace ClassTraits {
namespace fl {

struct XMLList : public ClassTraits::Traits {
};

} // namespace fl
} // namespace ClassTraits

template <class T>
struct SPtr {
    T* p;
    operator T*() const { return p; }
};

struct XMLSupport {
    virtual ~XMLSupport() {}
    char reserved[0x38];
};

struct XMLSupportImpl : public XMLSupport {
    SPtr<ClassTraits::fl::XMLList> TraitsXMLList;

    virtual const ClassTraits::Traits* GetClassTraitsXMLList() const;
};

const ClassTraits::Traits* XMLSupportImpl::GetClassTraitsXMLList() const {
    return TraitsXMLList;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a37d0

// @f4 0x1420a37e0
namespace f4m_1420a37e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x1d0];
    Object5* m1d0; // +0x1d0
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a37e0(Object* apArg1)
{
    return apArg1->m20->m28->m28->m1d0->mc8;
}
}   // namespace f4m_1420a37e0

// @f4 0x1420a3800
namespace f4m_1420a3800 {
struct Inner_1420a3800
{
    void** vtable;              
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
    uint64_t unk80;
    void* unk88;                
};

struct Middle_1420a3800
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a3800* innerC8;   
};

struct Outer_1420a3800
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    Middle_1420a3800* middle208; 
};

void* FUN_1420a3800(Outer_1420a3800* outer)
{
    Inner_1420a3800* inner = outer->middle208->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Inner_1420a3800*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace f4m_1420a3800

// @f4 0x1420a38e0
namespace f4m_1420a38e0 {
struct Inner_1420a38e0
{
    void** vtable;              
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
    uint64_t unk80;
    void* unk88;                
};

struct Middle_1420a38e0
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a38e0* innerC8;   
};

struct Outer_1420a38e0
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    Middle_1420a38e0* middle230; 
};

void* FUN_1420a38e0(Outer_1420a38e0* outer)
{
    Inner_1420a38e0* inner = outer->middle230->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Inner_1420a38e0*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace f4m_1420a38e0

// @f4 0x1420a3920
namespace f4m_1420a3920 {
struct Inner_1420a3920
{
    void** vtable;          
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
    uint64_t unk80;
    void* unk88;            
};

struct Middle_1420a3920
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a3920* innerC8;   
};

struct Outer_1420a3920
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    Middle_1420a3920* middle248;   
};

void* FUN_1420a3920(Outer_1420a3920* outer)
{
    Inner_1420a3920* inner = outer->middle248->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Inner_1420a3920*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace f4m_1420a3920

// @f4 0x1420a3960
namespace f4m_1420a3960 {
struct Inner_1420a3960
{
    void** vtable;              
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
    uint64_t unk80;
    void* result88;             
};

struct Middle_1420a3960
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a3960* innerC8;   
};

struct Outer_1420a3960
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    Middle_1420a3960* middle238; 
};

void* FUN_1420a3960(Outer_1420a3960* outer)
{
    Inner_1420a3960* inner = outer->middle238->innerC8;
    if (inner->result88 == 0)
        reinterpret_cast<void (*)(Inner_1420a3960*)>(inner->vtable[10])(inner);
    return inner->result88;
}
}   // namespace f4m_1420a3960

// @f4 0x1420a39a0
namespace f4m_1420a39a0 {
struct Inner_1420a39a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    void* unk88;
};

struct Middle_1420a39a0
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a39a0* innerC8;
};

struct Outer_1420a39a0
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    Middle_1420a39a0* middle250;
};

void* FUN_1420a39a0(Outer_1420a39a0* outer)
{
    Inner_1420a39a0* inner = outer->middle250->innerC8;
    if (inner->unk88 == 0)
        inner->unk50();
    return inner->unk88;
}
}   // namespace f4m_1420a39a0

// @f4 0x1420a39e0
namespace f4m_1420a39e0 {
struct Inner_1420a39e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    void* unk88;
};

struct Middle_1420a39e0
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Inner_1420a39e0* innerC8;
};

struct Outer_1420a39e0
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    Middle_1420a39e0* middle240;
};

void* FUN_1420a39e0(Outer_1420a39e0* outer)
{
    Inner_1420a39e0* inner = outer->middle240->innerC8;
    if (inner->unk88 == 0)
        inner->unk50();
    return inner->unk88;
}
}   // namespace f4m_1420a39e0

// @f4 0x1420a3a90
namespace f4m_1420a3a90 {
// src: PC_PDB_2019 0x1420a3a90 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, DataDesc with its Size and Data members (the count between them is a byte gap), GetLengthFlagBit, GetSize, the union\n    // DataDescUnion with its members pData and HeapTypeBits, GetData, ToCStr, GetSize): a counted string
    // whose data pointer carries the heap type in its low bits and whose size word carries a flag in its top bit
    class String
    {
    public:
        struct DataDesc
        {
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            unsigned char unknown008[4];
            char Data[1];
        };

        // the low two bits carry the heap type and are cleared to reach the data
        DataDesc* GetData() const
        {
            DataDescUnion parts;
            parts.pData = pData;
            parts.HeapTypeBits = (parts.HeapTypeBits & ~static_cast<unsigned __int64>(3));
            return parts.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

    private:
        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class template, member pObject)
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    // src: PDB 1.10.155 (class template, members Size and Pages, At, Back): the paged array the call stack keeps its frames in
    template <class T, int Shift, int SlotCount>
    class ArrayPagedCC
    {
    public:
        const T& At(unsigned __int64 index) const { return Pages[index >> Shift][index & (SlotCount - 1)]; }
        const T& Back() const { return At(Size - 1); }

        unsigned char unknown000[8];
        unsigned __int64 Size;
        unsigned char unknown010[0x10];
        T** Pages;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members pManager and RefCount, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            unsigned char unknown000[8];
            ASStringManager* pManager;
            unsigned char unknown010[8];
            unsigned long RefCount;
            unsigned char unknown01c[0xc];
        };

        // src: PDB 1.10.155 (class, CreateStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* data, unsigned __int64 size);
        };

        // src: PDB 1.10.155 (class, member pNode, GetNode, GetManager)
        class ASConstString
        {
        public:
            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, AssignNode): takes a new node and lets go of the old one
        class ASString : public ASConstString
        {
        public:
            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (class, member Source, GetName): a loaded code file; the bytes before the name are not read here
                class File
                {
                public:
                    const String& GetName() const { return Source; }

                    unsigned char unknown000[0x18];
                    String Source;
                    unsigned char unknown020[0x150];
                };
            }

            // src: PDB 1.10.155 (class, member File, GetAbcFile): a code file loaded into the machine
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.pObject; }

                unsigned char unknown000[0x98];
                Ptr<Abc::File> File;
                unsigned char unknown0a0[0x48];
            };

            // src: PDB 1.10.155 (class, member pFile): one entry of the call stack, 0x88 bytes
            class CallFrame
            {
            public:
                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x58];
            };

            // src: PDB 1.10.155 (class, member CallStack, GetCodeFileName)
            class VM
            {
            public:
                void GetCodeFileName(ASString& result) const;

                unsigned char unknown000[0xe8];
                ArrayPagedCC<CallFrame, 6, 64> CallStack;
                unsigned char unknown110[0x1c0];
            };

            void VM::GetCodeFileName(ASString& result) const
            {
                const String& name = CallStack.Back().pFile->GetAbcFile().GetName();
                result.AssignNode(result.GetManager()->CreateStringNode(name.ToCStr(), name.GetSize()));
            }
        }
    }
}
}   // namespace f4m_1420a3a90

// @f4 0x1420a3b70
namespace f4m_1420a3b70 {
struct CacheOwner_1420a3b70 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void buildCache();
    char unk08pad[0x88 - 0x08];
    void* cachedValue;
};

void* FUN_1420a3b70(CacheOwner_1420a3b70* owner)
{
    if (owner->cachedValue == 0)
        owner->buildCache();
    return owner->cachedValue;
}
}   // namespace f4m_1420a3b70

// @f4 0x1420a3bb0
namespace f4m_1420a3bb0 {
struct CacheOwner_1420a3bb0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void buildCache();
    char unk08pad[0x88 - 0x08];
    void* cachedValue;
};

void* FUN_1420a3bb0(CacheOwner_1420a3bb0* owner)
{
    if (owner->cachedValue == 0)
        owner->buildCache();
    return owner->cachedValue;
}
}   // namespace f4m_1420a3bb0

// @f4 0x1420a3c90
namespace f4m_1420a3c90 {
struct UnkObject_1420a3c90 {
    uint8_t unk00[0x88];
    uint16_t flags;                 
};

uint32_t FUN_1420a3c90(const UnkObject_1420a3c90* obj)
{
    return (obj->flags >> 4) & 1;
}
}   // namespace f4m_1420a3c90

// @f4 0x1420a3ca0
namespace f4m_1420a3ca0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a3ca0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a3ca0()
{
    return form;
}
}   // namespace f4m_1420a3ca0

// @f4 0x1420a3cb0
namespace f4m_1420a3cb0 {
// src: PC_PDB_2019 0x1420a3cb0
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    unsigned int GetCreateFrame() const;
};
}
}

unsigned int Scaleform::GFx::DisplayObjectBase::GetCreateFrame() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x30);
}
}   // namespace f4m_1420a3cb0

// @f4 0x1420a3cc0
namespace f4m_1420a3cc0 {
struct Record_1420a3cc0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned short value;
};
unsigned short FUN_1420a3cc0(const Record_1420a3cc0* record)
{
    return record->value;
}
}   // namespace f4m_1420a3cc0

// @f4 0x1420a3cd0
namespace f4m_1420a3cd0 {
int64_t FUN_1420a3cd0(int64_t argument1)
{
  uint64_t value1;

  value1 = *(int64_t *)(argument1 + 0xf0) - 1;
  return (uint64_t)((uint32_t)value1 & 0x3f) * 0x88 +
         *(int64_t *)(*(int64_t *)(argument1 + 0x108) + (value1 >> 6) * 8);
}
}   // namespace f4m_1420a3cd0

// @f4 0x1420a3d00
namespace f4m_1420a3d00 {
// src: PC_PDB_2019 0x1420a3d00

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
namespace Code
{
enum OpCode
{
};
}
}

class Tracer
{
private:
    // The opcode the file originally carried at this offset, before any tracing
    // substitution.
    Abc::Code::OpCode GetCurrOrigOpCode(unsigned __int64 opcode_offset) const;
};
}
}
}

// The table of original opcodes is reached through a pointer the class keeps;
// its layout is not part of the shared headers.
Scaleform::GFx::AS3::Abc::Code::OpCode Scaleform::GFx::AS3::Tracer::GetCurrOrigOpCode(
    unsigned __int64 opcode_offset) const
{
    const unsigned char* const* table = (const unsigned char* const*)((const char*)this + 0x48);
    return (Abc::Code::OpCode)(*table)[opcode_offset];
}
}   // namespace f4m_1420a3d00

// @f4 0x1420a3d10
namespace f4m_1420a3d10 {
struct Obj_1420a3d10
{
    void* f;
    void* FUN_1420a3d10();
};

void* Obj_1420a3d10::FUN_1420a3d10()
{
    return f;
}
}   // namespace f4m_1420a3d10

// @f4 0x1420a3d20
namespace f4m_1420a3d20 {
struct Object;

struct Object
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};


void* FUN_1420a3d20(Object* apArg1)
{
    return apArg1->m1a0;
}
}   // namespace f4m_1420a3d20

// @f4 0x1420a3d30
namespace f4m_1420a3d30 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a3d30();
};

int BGSActionData::FUN_1420a3d30() {
    return 0;
}
}   // namespace f4m_1420a3d30

// @f4 0x1420a3d40
namespace f4m_1420a3d40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Movie
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual uint32_t unknown358();
};

struct Stage
{
    uint8_t unknown000[0x110];
    Movie* unknown110;
};

uint32_t FUN_1420a3d40(const Stage* stage)
{
    Movie* movie = stage->unknown110;
    if (movie != nullptr)
        return movie->unknown358();
    return 0;
}
}   // namespace f4m_1420a3d40

// @f4 0x1420a3d60
namespace f4m_1420a3d60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
};


void FUN_1420a3d60(Object* apArg1)
{
    apArg1->m18->vf107();
}
}   // namespace f4m_1420a3d60

// @f4 0x1420a3d70
namespace f4m_1420a3d70 {
struct Object;

struct Object
{
    uint8_t pad0[0x168];
    int m168; // +0x168
};

void FUN_142273f00(int);

void FUN_1420a3d70(Object* apArg1)
{
    FUN_142273f00(apArg1->m168);
}
}   // namespace f4m_1420a3d70

// @f4 0x1420a3d80
namespace f4m_1420a3d80 {
// src: PC_PDB_2019 0x1420a3d80

namespace Scaleform
{
   namespace GFx
   {
      namespace AS3
      {
         // The interactive-object base of every AVM display object that takes input.
         class AvmInteractiveObj
         {
         public:
            void* vfTable;         // 0x00
            void* mpContext;       // 0x08
            void* mpOwner;         // 0x10
            void* mpNext;          // 0x18
            void* mpPrev;          // 0x20
            void* mpChildren;      // 0x28
            void* mpFocus;         // 0x30
            void* mpHitTest;       // 0x38
            void* mpCursor;        // 0x40
         };

         // The non-AS3 half of a button, carried after the interactive object.
         class AvmButtonBase
         {
         public:
            void* mpButton;        // 0x00
         };

         class AvmButton : public AvmInteractiveObj, public AvmButtonBase
         {
         public:
            virtual unsigned int GetCursorType() const;
         };

         // The AVM object that owns the button. Only its flag word is read here;
         // the cursor type is one bit of it.
         class AvmObject
         {
         public:
            void*        unk00;
            void*        unk08;
            void*        unk10;
            void*        unk18;
            void*        unk20;
            void*        unk28;
            void*        unk30;
            void*        unk38;
            void*        unk40;
            void*        unk48;
            void*        unk50;
            void*        unk58;
            void*        unk60;
            void*        unk68;
            void*        unk70;
            void*        unk78;
            void*        unk80;
            void*        unk88;
            void*        unk90;
            void*        unk98;
            void*        unkA0;
            void*        unkA8;
            void*        unkB0;
            unsigned int m_uiFlags;   // 0xb8
         };

         // A button is carried 0x20 into the record that points back at its owner.
         struct AvmButtonOwner
         {
            AvmObject* mpObject;      // 0x00
            void*      unk08;
            void*      unk10;
            void*      unk18;
            AvmButton  button;        // 0x20
         };
      }
   }
}

unsigned int Scaleform::GFx::AS3::AvmButton::GetCursorType() const
{
   const Scaleform::GFx::AS3::AvmObject* pObject =
      ((const Scaleform::GFx::AS3::AvmButtonOwner* const)((const char*)this - 0x20))->mpObject;

   unsigned char cFlags = (unsigned char)(pObject->m_uiFlags >> 4);
   const unsigned char* pcFlags = &cFlags;
   return *pcFlags & 1;
}
}   // namespace f4m_1420a3d80

// @f4 0x1420a3d94
namespace f4m_1420a3d94 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase_1420a3d94 {
    virtual ~AvmButtonPrimaryBase_1420a3d94();
    virtual unsigned int GetCursorType() const;
    char pad[0x8];
};

struct AvmButtonSecondaryBase_1420a3d94 {
    virtual unsigned int GetCursorType() const;
};

class AvmButton : public AvmButtonPrimaryBase_1420a3d94, public AvmButtonSecondaryBase_1420a3d94 {
public:
    // src: RTTI 0x1420a3d94
    virtual unsigned int GetCursorType() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420a3d94() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a3d94<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420a3d94

// @f4 0x1420a3da0
namespace f4m_1420a3da0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a3da0();
};

int BGSActionData::FUN_1420a3da0() {
    return 0;
}
}   // namespace f4m_1420a3da0

// @f4 0x1420a3da4
namespace f4m_1420a3da4 {
// src: reasoned from the secondary base adjustment between the cursor queries
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct CursorProvider
{
    virtual unsigned int FUN_1420a3da0() const = 0;
    void* owner;
};

struct CursorInterface
{
    virtual unsigned int FUN_1420a3da0() const = 0;
};

template <class Provider>
class CursorAdapter : public Provider, public CursorInterface
{
public:
    CursorAdapter() {}
    virtual unsigned int FUN_1420a3da0() const;
};

template CursorAdapter<CursorProvider>::CursorAdapter();

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a3da4

// @f4 0x1420a3db0
namespace f4m_1420a3db0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a3db0();
};

int BGSActionData::FUN_1420a3db0() {
    return 0;
}
}   // namespace f4m_1420a3db0

// @f4 0x1420a3dc0
namespace f4m_1420a3dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};


int FUN_1420a3dc0(Object* apArg1)
{
    return apArg1->m30 & 1;
}
}   // namespace f4m_1420a3dc0

// @f4 0x1420a3dc8
namespace f4m_1420a3dc8 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_1420a3dc8 {
    virtual ~AvmSpritePrimaryBase_1420a3dc8();
    virtual unsigned int GetCursorType() const;
    char pad[0x8];
};

struct AvmSpriteSecondaryBase_1420a3dc8 {
    virtual unsigned int GetCursorType() const;
};

class AvmSprite : public AvmSpritePrimaryBase_1420a3dc8, public AvmSpriteSecondaryBase_1420a3dc8 {
public:
    // src: RTTI 0x1420a3dc8
    virtual unsigned int GetCursorType() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420a3dc8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a3dc8<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_1420a3dc8

// @f4 0x1420a3dd4
namespace f4m_1420a3dd4 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_1420a3dd4 {
    virtual ~AvmSpritePrimaryBase_1420a3dd4();
    virtual unsigned int GetCursorType() const;
    char pad[0x10];
};

struct AvmSpriteSecondaryBase_1420a3dd4 {
    virtual unsigned int GetCursorType() const;
};

class AvmSprite : public AvmSpritePrimaryBase_1420a3dd4, public AvmSpriteSecondaryBase_1420a3dd4 {
public:
    // src: RTTI 0x1420a3dd4
    virtual unsigned int GetCursorType() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420a3dd4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a3dd4<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_1420a3dd4

// @f4 0x1420a3de0
namespace f4m_1420a3de0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a3de0();
};

int BGSActionData::FUN_1420a3de0() {
    return 0;
}
}   // namespace f4m_1420a3de0

// @f4 0x1420a3de4
namespace f4m_1420a3de4 {
namespace Scaleform
{
    namespace GFx
    {
        // src: reasoned from the shared virtual and the secondary base adjustment.
        class Resource
        {
        public:
            virtual void FUN_1420a3de0() = 0;
            unsigned RefCount;
        };

        class StateBag
        {
        public:
            virtual void FUN_1420a3de0() = 0;
        };

        class MovieDef : public Resource, public StateBag
        {
        };

        // src: PC_PDB_2019 0x1420a3de4
        // The StateBag entry forwards to the primary virtual override.
        class MovieDefImpl : public MovieDef
        {
        public:
            template <class T> explicit MovieDefImpl(T* stateBag) : pStateBag(stateBag) {}
            class StateBagImpl* pStateBag;
            virtual void FUN_1420a3de0() override;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        template MovieDefImpl::MovieDefImpl(StateBagImpl*);
    }
}
}   // namespace f4m_1420a3de4

// @f4 0x1420a3df0
namespace f4m_1420a3df0 {
namespace Scaleform {

template <int Stat> class NewOverrideBase {};

namespace Render {
class __declspec(align(16)) Cxform {
public:
    float M[2][4]; // +0x00
};
} // namespace Render

namespace GFx {

class DisplayObjectBase {
public:
    const Render::Cxform& GetCxform() const;
};

class MovieImpl;

namespace AS3 {

class Traits {
public:
    // Traits flags byte at +0x70 and the traits type at +0x78.
    uint8_t GetFlags() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x70); }
    bool IsInstanceTraits() const { return ((~(GetFlags() >> 5)) & 1) != 0; }
    uint32_t GetTraitsType() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x78); }
};

class Object {
public:
    const Traits& GetTraits() const { return *pTraits; }
    uint32_t GetTraitsType() const { return GetTraits().GetTraitsType(); }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20
    Traits* pTraits;           // +0x28
};

namespace Instances {
namespace fl_display {
class DisplayObject : public Object {
public:
    void* unk30; // +0x30
    void* unk38; // +0x38
    void* unk40; // +0x40
    void* unk48; // +0x48
    void* unk50; // +0x50
    void* unk58; // +0x58
    DisplayObjectBase* pDispObj; // +0x60
};
} // namespace fl_display
} // namespace Instances

inline bool IsDisplayObject(uint32_t traitsType) { return traitsType - 0x11 < 0xc; }

} // namespace AS3

class Value {
public:
    class ObjectInterface : public NewOverrideBase<327> {
    public:
        virtual ~ObjectInterface();
        bool GetCxform(void* pdata, Render::Cxform* pcx) const;

        MovieImpl* pMovieRoot; // +0x08
    };
};

// Copies the color transform of the display object behind pdata; fails for anything that is not a display object
// instance.
bool Value::ObjectInterface::GetCxform(void* pdata, Render::Cxform* pcx) const // src: PC_PDB_2019 0x1420a3df0
{
    AS3::Object* obj = static_cast<AS3::Object*>(pdata);
    if (!AS3::IsDisplayObject(obj->GetTraitsType()) || !obj->GetTraits().IsInstanceTraits()) {
        return false;
    }
    AS3::Instances::fl_display::DisplayObject* dobj = static_cast<AS3::Instances::fl_display::DisplayObject*>(obj);
    *pcx = dobj->pDispObj->GetCxform();
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a3df0
