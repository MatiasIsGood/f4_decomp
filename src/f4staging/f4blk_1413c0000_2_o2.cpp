// src/f4staging/f4blk_1413c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413c2010
namespace f4m_1413c2010 {
struct ErrorMessage1413c2010
{
    void* vtable;      
    const char* text;  
};

struct TargetVtable1413c2010
{
    void* unk00[60];                                                    
    void (*unk1e0)(void*, ErrorMessage1413c2010*, uint32_t, uint32_t);  
};

struct FixedString1413c2010
{
    void* data;     
    uint64_t unk08; 
};

struct MessageTarget1413c2010
{
    TargetVtable1413c2010* vtable;  
};

extern "C" {
extern void* DAT_142d8dce0;
extern void* DAT_1458ceb28;
extern const char DAT_142d9d078[];
extern const char DAT_142d9d0a0[];
void FUN_14124c0d0(void* global, void* cameraShot, void* attach, void* attach2);
}

void FUN_14270a120(void*, int, void*, void*);
void FUN_14270a140(void*);
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);

static inline void ReportMissing_1413c2010(MessageTarget1413c2010* target, uint32_t code, const char* text)
{
    ErrorMessage1413c2010 message;
    reinterpret_cast<void (*)(ErrorMessage1413c2010*)>(&FUN_14270a120)(&message);
    FixedString1413c2010 fixedText;
    message.text = text;
    message.vtable = &DAT_142d8dce0;
    FUN_141b41ca0(&fixedText);
    target->vtable->unk1e0(target, &message, code, 2);
    FUN_141b41e60(&fixedText);
    FUN_14270a140(&message);
}

void FUN_1413c2010(MessageTarget1413c2010* target, uint32_t code, void* unused, void* cameraShot, void* attachRef)
{
    if (cameraShot != 0)
    {
        if (attachRef != 0)
        {
            FUN_14124c0d0(DAT_1458ceb28, cameraShot, attachRef, attachRef);
            return;
        }
    }
    else
    {
        ReportMissing_1413c2010(target, code, DAT_142d9d078);
        if (attachRef != 0)
            return;
    }
    ReportMissing_1413c2010(target, code, DAT_142d9d0a0);
}
}   // namespace f4m_1413c2010

// @f4 0x1413c2130
namespace f4m_1413c2130 {
extern void* DAT_1458d3308;

void FUN_1413bdec0(void*, void*, uint32_t);
void* FUN_141b41fe0(void*);

void FUN_1413c2130(void*, void*, void*, void* object)
{
    FUN_1413bdec0(DAT_1458d3308, FUN_141b41fe0(object), 1);
}
}   // namespace f4m_1413c2130

// @f4 0x1413c2160
namespace f4m_1413c2160 {
struct Ret {
    char m_pad_0x0[0x10];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_1413c2160() { return *(void**)((char*)FUN_14006b1f0() + 0x10); }
}   // namespace f4m_1413c2160

// @f4 0x1413c2180
namespace f4m_1413c2180 {
// FUN_1413c2180: the pointer at +0x98 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c2180 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    void*    value;  // 98
};

Inner_1413c2180* FUN_14006b1f0();

void* FUN_1413c2180()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c2180

// @f4 0x1413c21a0
namespace f4m_1413c21a0 {
// FUN_1413c21a0: the pointer at +0x250 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c21a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    void*    value;  // 250
};

Inner_1413c21a0* FUN_14006b1f0();

void* FUN_1413c21a0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c21a0

// @f4 0x1413c21c0
namespace f4m_1413c21c0 {
// FUN_1413c21c0: the pointer at +0xD8 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c21c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    void*    value;  // D8
};

Inner_1413c21c0* FUN_14006b1f0();

void* FUN_1413c21c0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c21c0

// @f4 0x1413c21e0
namespace f4m_1413c21e0 {
// FUN_1413c21e0: the pointer at +0x248 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c21e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    void*    value;  // 248
};

Inner_1413c21e0* FUN_14006b1f0();

void* FUN_1413c21e0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c21e0

// @f4 0x1413c2200
namespace f4m_1413c2200 {
// FUN_1413c2200: the pointer at +0x170 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c2200 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    void*    value;  // 170
};

Inner_1413c2200* FUN_14006b1f0();

void* FUN_1413c2200()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c2200

// @f4 0x1413c2220
namespace f4m_1413c2220 {
// FUN_1413c2220: the pointer at +0xC0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c2220 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    void*    value;  // C0
};

Inner_1413c2220* FUN_14006b1f0();

void* FUN_1413c2220()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c2220

// @f4 0x1413c2240
namespace f4m_1413c2240 {
// FUN_1413c2240: the pointer at +0x88 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c2240 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    void*    value;  // 88
};

Inner_1413c2240* FUN_14006b1f0();

void* FUN_1413c2240()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c2240

// @f4 0x1413c2260
namespace f4m_1413c2260 {
// FUN_1413c2260: the pointer at +0x100 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c2260 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    void*    value;  // 100
};

Inner_1413c2260* FUN_14006b1f0();

void* FUN_1413c2260()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c2260

// @f4 0x1413c2280
namespace f4m_1413c2280 {
struct Ret {
    char m_pad_0x0[0x18];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_1413c2280() { return *(void**)((char*)FUN_14006b1f0() + 0x18); }
}   // namespace f4m_1413c2280

// @f4 0x1413c22a0
namespace f4m_1413c22a0 {
// FUN_1413c22a0: the pointer at +0x140 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1413c22a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    void*    value;  // 140
};

Inner_1413c22a0* FUN_14006b1f0();

void* FUN_1413c22a0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1413c22a0
