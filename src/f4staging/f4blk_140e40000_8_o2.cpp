// src/f4staging/f4blk_140e40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x140e48310
namespace f4m_140e48310 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e48310(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x587] = v; }
}   // namespace f4m_140e48310

// @f4 0x140e48330
namespace f4m_140e48330 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset587(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1415]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e48330

// @f4 0x140e48350
namespace f4m_140e48350 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x2bc.  src: reasoned name
struct Part {
    char unknown000[0x2bc];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float FUN_140e48350() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e48350() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140e48350

// @f4 0x140e48380
namespace f4m_140e48380 {
// FUN_140e48380: sets the float at +0x2BC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e48380 {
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
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint32_t unk2B8;  // 2B8
    float    value;  // 2BC
};

struct Object_140e48380 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e48380* inner;  // 10

    void FUN_140e48380(float a_value);
};

void Object_140e48380::FUN_140e48380(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e48380

// @f4 0x140e483a0
namespace f4m_140e483a0 {
struct Target
{
    uint8_t unknown000[0x520];
    uint32_t unknown520;
    uint32_t unknown524;
    uint32_t unknown528;
    uint8_t unknown52c[0xc];
    uint32_t unknown538;
};

struct Source
{
    uint8_t unknown000[0x10];
    Target* target;
};

bool FUN_140e483a0(Source* source, uint32_t* valuesOut, uint32_t* extraOut)
{
    if (source->target != nullptr)
    {
        Target* target = source->target;
        valuesOut[0] = target->unknown520;
        valuesOut[1] = target->unknown524;
        valuesOut[2] = target->unknown528;
        *extraOut = source->target->unknown538;
    }
    return source->target != nullptr;
}
}   // namespace f4m_140e483a0

// @f4 0x140e483f0
namespace f4m_140e483f0 {
struct Point3_140e483f0
{
    float x; 
    float y; 
    float z; 
};

struct TargetData_140e483f0
{
    char pad00[0x520];
    Point3_140e483f0 position;   
    char pad2c[0x538 - 0x52c];
    float value;       
};

struct Owner
{
    char pad00[0x10];
    TargetData_140e483f0* target;
};

void FUN_140e483f0(Owner* owner, const Point3_140e483f0* point, float value)
{
    TargetData_140e483f0* target = owner->target;
    if (target != 0)
    {
        target->position = *point;
        owner->target->value = value;
    }
}
}   // namespace f4m_140e483f0

// @f4 0x140e48430
namespace f4m_140e48430 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset534(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[333];
    }
    return 0.0f;
}
}   // namespace f4m_140e48430

// @f4 0x140e48450
namespace f4m_140e48450 {
// FUN_140e48450: sets the float at +0x534 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e48450 {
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
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint32_t unk530;  // 530
    float    value;  // 534
};

struct Object_140e48450 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e48450* inner;  // 10

    void FUN_140e48450(float a_value);
};

void Object_140e48450::FUN_140e48450(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e48450

// @f4 0x140e48470
namespace f4m_140e48470 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset52C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[331];
    }
    return 0.0f;
}
}   // namespace f4m_140e48470

// @f4 0x140e48490
namespace f4m_140e48490 {
// FUN_140e48490: sets the float at +0x52C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e48490 {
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
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint32_t unk528;  // 528
    float    value;  // 52C
};

struct Object_140e48490 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e48490* inner;  // 10

    void FUN_140e48490(float a_value);
};

void Object_140e48490::FUN_140e48490(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e48490

// @f4 0x140e484b0
namespace f4m_140e484b0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset530(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[332];
    }
    return 0.0f;
}
}   // namespace f4m_140e484b0

// @f4 0x140e484d0
namespace f4m_140e484d0 {
// FUN_140e484d0: sets the float at +0x530 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e484d0 {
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
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    float    value;  // 530
};

struct Object_140e484d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e484d0* inner;  // 10

    void FUN_140e484d0(float a_value);
};

void Object_140e484d0::FUN_140e484d0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e484d0

// @f4 0x140e484f0
namespace f4m_140e484f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0x52c.  src: reasoned name
struct Part {
    char unknown000[0x52c];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e484f0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e484f0() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e484f0

// @f4 0x140e48510
namespace f4m_140e48510 {
struct Point3 {
    float x;
    float y;
    float z;
};

struct Target {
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint32_t unk528;
    Point3 point;
};

struct Owner {
    void FUN_140e48510(const Point3& point);

    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

// Copies the point into the target at 0x52C, when there is a target.
void Owner::FUN_140e48510(const Point3& point)
{
    if (target) {
        target->point = point;
    }
}
}   // namespace f4m_140e48510

// @f4 0x140e48540
namespace f4m_140e48540 {
extern float DAT_142c4b1f4;

struct FUN_140e48540_Target
{
    uint8_t  unk00[0x2c0];
    uint32_t bits; // 0x2c0
};

// Reasoned: stores the default value's bits into the target (0x10).
struct FUN_140e48540_Object
{
    void FUN_140e48540();

    uint8_t               unk00[0x10];
    FUN_140e48540_Target* target; // 0x10
};

void FUN_140e48540_Object::FUN_140e48540()
{
    if (target)
    {
        float value = DAT_142c4b1f4;
        target->bits = *(uint32_t*)&value;
    }
}
}   // namespace f4m_140e48540

// @f4 0x140e48570
namespace f4m_140e48570 {
extern "C" float DAT_145ac7a08;

// The object the value is written through.  src: reasoned name
struct ValueOwner
{
    uint8_t m_auGap00[0x10];
    void* m_pTarget;  // 0x10
};

// The target whose 0x2c0 word receives the bit pattern.  src: reasoned name
struct ValueTarget
{
    uint8_t m_auGap00[0x2c0];
    uint32_t m_uiField2C0;  // 0x2c0
};

// src: reasoned name — copies the global float's bit pattern into the target word.
void FUN_140e48570(ValueOwner* self)
{
    ValueTarget* target = (ValueTarget*)self->m_pTarget;
    if (target != NULL)
    {
        union
        {
            float m_fValue;
            uint32_t m_uiBits;
        } value;
        value.m_fValue = DAT_145ac7a08;
        target->m_uiField2C0 = value.m_uiBits;
    }
}
}   // namespace f4m_140e48570

// @f4 0x140e485a0
namespace f4m_140e485a0 {
extern "C" {
    extern void FUN_140e6a930(void* rcx);
}

extern "C" void FUN_140e485a0(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x1a0;
        FUN_140e6a930(adjusted_ptr);
    }
}
}   // namespace f4m_140e485a0

// @f4 0x140e485c0
namespace f4m_140e485c0 {
// FUN_140e485c0: sets the float at +0x3F0 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e485c0 {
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
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    float    value;  // 3F0
};

struct Object_140e485c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e485c0* inner;  // 10

    void FUN_140e485c0(float a_value);
};

void Object_140e485c0::FUN_140e485c0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e485c0

// @f4 0x140e485e0
namespace f4m_140e485e0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F0(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[252];
    }
    return 0.0f;
}
}   // namespace f4m_140e485e0

// @f4 0x140e48600
namespace f4m_140e48600 {
// FUN_140e48600: sets the float at +0x540 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e48600 {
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
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    float    value;  // 540
};

struct Object_140e48600 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e48600* inner;  // 10

    void FUN_140e48600(float a_value);
};

void Object_140e48600::FUN_140e48600(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e48600

// @f4 0x140e48620
namespace f4m_140e48620 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset540(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[336];
    }
    return 0.0f;
}
}   // namespace f4m_140e48620

// @f4 0x140e48640
namespace f4m_140e48640 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset56E(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1390]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e48640

// @f4 0x140e48660
namespace f4m_140e48660 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e48660(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x56e] = v; }
}   // namespace f4m_140e48660

// @f4 0x140e48680
namespace f4m_140e48680 {
// Sets a flag and optionally copies a dword value from a source structure.
// src: reasoned name
void SetFlagAndCopyValue_140e48680(void* pThis, unsigned char flag, void* pSrc)
{
    void* pTarget = *(void**)((char*)pThis + 0x10);
    if (pTarget == 0)
    {
        return;
    }

    if (pSrc != 0)
    {
        *(uint32_t*)((char*)pTarget + 0x340) = *(uint32_t*)((char*)pSrc + 0x14);
    }

    *(unsigned char*)((char*)*(void**)((char*)pThis + 0x10) + 0x582) = flag;
    *(unsigned char*)((char*)*(void**)((char*)pThis + 0x10) + 0x583) = 1;
}
}   // namespace f4m_140e48680

// @f4 0x140e486c0
namespace f4m_140e486c0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x583.  src: reasoned name
struct Part {
    char unknown000[0x583];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e486c0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e486c0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e486c0

// @f4 0x140e486e0
namespace f4m_140e486e0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x90.  src: reasoned name
struct Part {
    char unknown000[0x90];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e486e0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e486e0() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140e486e0

// @f4 0x140e488b0
namespace f4m_140e488b0 {
// src: PDB 1.10.155
struct MiddleLowProcessData;
// src: PDB 1.10.155
struct MiddleHighProcessData;

// src: PDB 1.10.155
struct HighProcessData
{
    char pad[0x374];
    float fMaxAlpha;
};

// src: PDB 1.10.155
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// AIProcess::SetMaxAlpha  // src: PDB 1.10.155
void FUN_140e488b0(AIProcess* process, float afAlpha)
{
    HighProcessData* pHigh = process->pHigh;
    if (pHigh != nullptr)
        pHigh->fMaxAlpha = afAlpha;
}
}   // namespace f4m_140e488b0

// @f4 0x140e488d0
namespace f4m_140e488d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x374.  src: reasoned name
struct Part {
    char unknown000[0x374];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float FUN_140e488d0() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e488d0() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e488d0

// @f4 0x140e48900
namespace f4m_140e48900 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x593.  src: reasoned name
struct Part {
    char unknown000[0x593];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e48900() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e48900() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e48900

// @f4 0x140e48920
namespace f4m_140e48920 {
struct HighProcessData
{
    uint8_t& StatusFlag()
    {
        const size_t statusFlagOffset = 0x593;
        return reinterpret_cast<uint8_t*>(this)[statusFlagOffset];
    }
};

struct ActorProcess
{
    void* processDispatch;
    void* middleProcess;
    HighProcessData* highProcess;

    void FUN_140e48920(uint8_t status);
};

void ActorProcess::FUN_140e48920(uint8_t status)
{
    HighProcessData* process = highProcess;
    if (process)
        process->StatusFlag() = status;
}
}   // namespace f4m_140e48920

// @f4 0x140e48940
namespace f4m_140e48940 {
struct Point3_140e48940
{
    float x;
    float y;
    float z;
};

struct Source_140e48940
{
    int32_t mode;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Point3_140e48940 p0;
    uint32_t pad0;
    Point3_140e48940 p1;
    uint32_t pad1;
    Point3_140e48940 p2;
    uint32_t pad2;
    Point3_140e48940 p3;
    uint32_t pad3;
    Point3_140e48940 p4;
    uint32_t pad4;
    Point3_140e48940 p5;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint8_t flag;
};

struct Target_140e48940
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    Point3_140e48940 p0;
    Point3_140e48940 p1;
    Point3_140e48940 p2;
    Point3_140e48940 p3;
    Point3_140e48940 p4;
    Point3_140e48940 p5;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13c;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14c;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15c;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19c;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint32_t unk1a8;
    uint32_t unk1ac;
    uint32_t unk1b0;
    uint32_t unk1b4;
    uint32_t unk1b8;
    uint32_t unk1bc;
    uint32_t unk1c0;
    uint32_t unk1c4;
    uint32_t unk1c8;
    uint32_t unk1cc;
    uint32_t unk1d0;
    uint32_t unk1d4;
    uint32_t unk1d8;
    uint32_t unk1dc;
    uint32_t unk1e0;
    uint32_t unk1e4;
    uint32_t unk1e8;
    uint32_t unk1ec;
    uint32_t unk1f0;
    uint32_t unk1f4;
    uint32_t unk1f8;
    uint32_t unk1fc;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21c;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22c;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23c;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24c;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25c;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26c;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27c;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29c;
    uint32_t unk2a0;
    uint32_t unk2a4;
    uint32_t unk2a8;
    uint32_t unk2ac;
    uint32_t unk2b0;
    uint32_t unk2b4;
    uint32_t unk2b8;
    uint32_t unk2bc;
    uint32_t unk2c0;
    uint32_t unk2c4;
    uint32_t unk2c8;
    uint32_t unk2cc;
    uint32_t unk2d0;
    uint32_t unk2d4;
    uint32_t unk2d8;
    uint32_t unk2dc;
    uint32_t unk2e0;
    uint32_t unk2e4;
    uint32_t unk2e8;
    uint32_t unk2ec;
    uint32_t unk2f0;
    uint32_t unk2f4;
    uint32_t unk2f8;
    uint32_t unk2fc;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30c;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31c;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32c;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33c;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34c;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35c;
    uint32_t unk360;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t unk36c;
    uint32_t unk370;
    uint32_t unk374;
    uint32_t unk378;
    uint32_t unk37c;
    uint32_t unk380;
    uint32_t unk384;
    uint32_t unk388;
    uint32_t unk38c;
    uint32_t unk390;
    uint32_t unk394;
    uint32_t unk398;
    uint32_t unk39c;
    uint32_t unk3a0;
    uint32_t unk3a4;
    uint32_t unk3a8;
    uint32_t unk3ac;
    uint32_t unk3b0;
    uint32_t unk3b4;
    uint32_t unk3b8;
    uint32_t unk3bc;
    uint32_t unk3c0;
    uint32_t unk3c4;
    uint32_t unk3c8;
    uint32_t unk3cc;
    uint32_t unk3d0;
    uint32_t unk3d4;
    uint32_t unk3d8;
    uint32_t unk3dc;
    uint32_t unk3e0;
    uint32_t unk3e4;
    uint32_t unk3e8;
    uint32_t unk3ec;
    uint32_t unk3f0;
    uint32_t unk3f4;
    uint32_t unk3f8;
    uint32_t unk3fc;
    uint32_t unk400;
    uint32_t unk404;
    uint32_t unk408;
    uint32_t unk40c;
    uint32_t unk410;
    uint32_t unk414;
    uint32_t unk418;
    uint32_t unk41c;
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;
    uint32_t unk42c;
    uint32_t unk430;
    uint32_t unk434;
    uint32_t unk438;
    uint32_t unk43c;
    uint32_t unk440;
    uint32_t unk444;
    uint32_t unk448;
    uint32_t unk44c;
    uint32_t unk450;
    uint32_t unk454;
    uint32_t unk458;
    uint32_t unk45c;
    uint32_t unk460;
    uint32_t unk464;
    uint32_t unk468;
    uint32_t unk46c;
    uint32_t unk470;
    uint32_t unk474;
    uint32_t unk478;
    uint32_t unk47c;
    uint32_t unk480;
    uint32_t unk484;
    uint32_t unk488;
    uint32_t unk48c;
    uint32_t unk490;
    uint32_t unk494;
    uint32_t unk498;
    uint32_t unk49c;
    uint32_t unk4a0;
    uint32_t unk4a4;
    uint32_t unk4a8;
    uint32_t unk4ac;
    uint32_t unk4b0;
    uint32_t unk4b4;
    uint32_t unk4b8;
    uint32_t unk4bc;
    uint32_t unk4c0;
    uint32_t unk4c4;
    uint32_t unk4c8;
    uint32_t unk4cc;
    uint32_t unk4d0;
    uint32_t unk4d4;
    uint32_t unk4d8;
    uint32_t unk4dc;
    uint32_t unk4e0;
    uint32_t unk4e4;
    uint32_t unk4e8;
    uint32_t unk4ec;
    uint32_t unk4f0;
    uint32_t unk4f4;
    uint32_t unk4f8;
    uint32_t unk4fc;
    uint32_t unk500;
    uint32_t unk504;
    uint32_t unk508;
    uint32_t unk50c;
    uint32_t unk510;
    uint32_t unk514;
    uint32_t unk518;
    uint32_t unk51c;
    uint32_t unk520;
    uint32_t unk524;
    uint32_t unk528;
    uint32_t unk52c;
    uint32_t unk530;
    uint32_t unk534;
    uint32_t unk538;
    uint32_t unk53c;
    uint32_t unk540;
    uint32_t unk544;
    uint32_t unk548;
    uint32_t unk54c;
    uint32_t unk550;
    uint32_t unk554;
    uint32_t unk558;
    uint32_t unk55c;
    uint32_t unk560;
    uint32_t unk564;
    uint32_t unk568;
    uint32_t unk56c;
    uint32_t unk570;
    uint32_t unk574;
    uint32_t unk578;
    uint32_t unk57c;
    uint32_t unk580;
    uint32_t unk584;
    uint32_t unk588;
    uint32_t unk58c;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint8_t unk59c;
    uint8_t unk59d;
    uint8_t unk59e;
    uint8_t flag;
};

struct Owner_140e48940
{
    uint64_t unk00;
    uint64_t unk08;
    Target_140e48940* target;
};

void FUN_1424f34f0(Source_140e48940*, void*);
void FUN_1424f3390(void*);

void FUN_140e48940(Owner_140e48940* owner, Source_140e48940* source)
{
    Target_140e48940* target = owner->target;
    if (target != nullptr)
    {
        owner->target->p0 = source->p0;
        owner->target->p1 = source->p1;
        owner->target->p2 = source->p2;
        owner->target->p3 = source->p3;
        owner->target->p4 = source->p4;
        owner->target->p5 = source->p5;
        owner->target->flag = source->flag;
        if (source->mode != -1)
            FUN_1424f34f0(source, (uint8_t*)owner->target + 0x110);
        else
            FUN_1424f3390((uint8_t*)owner->target + 0x110);
    }
}
}   // namespace f4m_140e48940

// @f4 0x140e48a50
namespace f4m_140e48a50 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3& operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
};

extern NiPoint3 DAT_145c08da0;
extern char DAT_1465946b0;

namespace MovementUtils {
    void ComputeDirectionFromEulerAngles(const NiPoint3& aAngles, NiPoint3& arOutDirection);
}

class IMovementPathingInterface {
public:
    virtual ~IMovementPathingInterface();
    virtual float GetSpeed() const;
    virtual void GetDesiredAngles(NiPoint3& arAngles) const;
    virtual void GetLocation(NiPoint3& arLocation) const;
};

struct BSTSmartPointerIntrusiveRefCount;

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void v1();
    virtual void v2();
    virtual void* QueryInterface(const void* apID) const;
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }
};

class IMovementState {
public:
    virtual ~IMovementState();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual float GetMovementSpeed() const;
    virtual void v6();
    virtual void v7();
    virtual void GetDesiredLocation(NiPoint3& arLocation) const;
    virtual void GetEulerAngles(NiPoint3& arAngles) const;
};

class ActorBase {
public:
    virtual ~ActorBase();
    char pad[0x120];
};

class Actor : public ActorBase, public IMovementState {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

struct HighProcessData {
    char pad00[0xc8];
    NiPoint3 DesiredMovementDirection;
    NiPoint3 DesiredLocation;
    NiPoint3 PathingVelocity;
    NiPoint3 PathingLocation;
    NiPoint3 PathingDirection;
    NiPoint3 PathingDesiredLocation;
    char pad110[0x59f - 0x110];
    bool bPathingDataDirty;
};

class AIProcess {
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
    void SetDesiredPathingDataFromMovementController(const Actor& arActor);
};

// src: PC_PDB_2019 0x140e48a50
void AIProcess::SetDesiredPathingDataFromMovementController(const Actor& arActor)
{
    if (pHigh && arActor.QMovementControllerNPC()) {
        IMovementPathingInterface* pPathing = static_cast<IMovementPathingInterface*>(
            arActor.QMovementControllerNPC()->QueryInterface(&DAT_1465946b0));
        if (pPathing) {
            NiPoint3 movementEuler;
            arActor.GetEulerAngles(movementEuler);
            MovementUtils::ComputeDirectionFromEulerAngles(movementEuler, pHigh->DesiredMovementDirection);
            pHigh->DesiredMovementDirection *= arActor.GetMovementSpeed();
            arActor.GetDesiredLocation(pHigh->DesiredLocation);
            pHigh->PathingVelocity = DAT_145c08da0;
            pPathing->GetLocation(pHigh->PathingLocation);
            NiPoint3 desiredMovementAngle;
            pPathing->GetDesiredAngles(desiredMovementAngle);
            MovementUtils::ComputeDirectionFromEulerAngles(desiredMovementAngle - pHigh->PathingLocation, pHigh->PathingDirection);
            pHigh->PathingDirection *= pPathing->GetSpeed();
            arActor.GetDesiredLocation(pHigh->PathingDesiredLocation);
            pHigh->bPathingDataDirty = false;
        }
    }
}
}   // namespace f4m_140e48a50

// @f4 0x140e48c30
namespace f4m_140e48c30 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

extern const NiPoint3 DAT_145c08da0;

struct MiddleHighProcessData {
    uint8_t unk00[0xC8];
    NiPoint3 unkC8;
    NiPoint3 unkD4;
    NiPoint3 unkE0;
    NiPoint3 unkEC;
    NiPoint3 unkF8;
    NiPoint3 unk104;
    uint8_t unk110[0x48F];
    uint8_t unk59F;
};

class AIProcess {
public:
    uint8_t unk00[0x10];
    MiddleHighProcessData* middleHigh;

    void ClearDesiredPathingData();
};

void AIProcess::ClearDesiredPathingData() {
    if (middleHigh) {
        middleHigh->unkC8 = DAT_145c08da0;
        middleHigh->unkD4 = DAT_145c08da0;
        middleHigh->unkE0 = DAT_145c08da0;
        middleHigh->unkEC = DAT_145c08da0;
        middleHigh->unkF8 = DAT_145c08da0;
        middleHigh->unk104 = DAT_145c08da0;
        middleHigh->unk59F = 0;
    }
}
}   // namespace f4m_140e48c30

// @f4 0x140e48d90
namespace f4m_140e48d90 {
// AIProcess::QPathingCurrentMovementSpeed  // src: PDB 1.10.155

struct HighProcessData
{
    char pad[0xc8];
    NiPoint3 PathingCurrentMovementSpeed;
};

struct AIProcess
{
    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
};

extern unsigned char DAT_145c08da0[];

const NiPoint3* FUN_140e48d90(AIProcess* apThis)
{
    HighProcessData* pHigh = apThis->pHigh;
    if (pHigh != nullptr)
        return &pHigh->PathingCurrentMovementSpeed;
    return (const NiPoint3*)DAT_145c08da0;
}
}   // namespace f4m_140e48d90

// @f4 0x140e48db0
namespace f4m_140e48db0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0xd4.  src: reasoned name
struct Part {
    char unknown000[0xd4];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e48db0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e48db0() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e48db0

// @f4 0x140e48dd0
namespace f4m_140e48dd0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0xe0.  src: reasoned name
struct Part {
    char unknown000[0xe0];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e48dd0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e48dd0() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e48dd0

// @f4 0x140e48df0
namespace f4m_140e48df0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0xec.  src: reasoned name
struct Part {
    char unknown000[0xec];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e48df0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e48df0() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e48df0

// @f4 0x140e48e10
namespace f4m_140e48e10 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0xf8.  src: reasoned name
struct Part {
    char unknown000[0xf8];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e48e10() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e48e10() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e48e10

// @f4 0x140e48e30
namespace f4m_140e48e30 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0x104.  src: reasoned name
struct Part {
    char unknown000[0x104];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e48e30() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e48e30() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e48e30

// @f4 0x140e48e50
namespace f4m_140e48e50 {
struct Sub_140e48e50 {
    uint8_t unk000[0x110];
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
};

struct Obj_140e48e50 {
    uint64_t unk00;
    uint64_t unk08;
    Sub_140e48e50* unk10;
};

extern "C" bool FUN_140e48e50(Obj_140e48e50* self, uint32_t* out)
{
    Sub_140e48e50* sub = self->unk10;
    bool result = sub != nullptr;
    if (sub != nullptr) {
        out[0] = sub->unk110;
        out[1] = sub->unk114;
        out[2] = sub->unk118;
        out[3] = sub->unk11c;
    }
    return result;
}
}   // namespace f4m_140e48e50

// @f4 0x140e48e90
namespace f4m_140e48e90 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset59F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1439]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e48e90
