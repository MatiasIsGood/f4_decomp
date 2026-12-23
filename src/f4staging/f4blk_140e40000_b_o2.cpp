// src/f4staging/f4blk_140e40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x140e4b2b0
namespace f4m_140e4b2b0 {
uint64_t FUN_140e665d0(uint64_t, uint64_t);
uint64_t FUN_140e66750(uint64_t, uint64_t);
uint64_t FUN_140f91ee0(uint64_t, uint64_t, uint8_t);

uint64_t FUN_140e4b2b0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value181 == 0) {
        return arg2;
    } else {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value181 + 0x2b8);
        const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361 + 0x18);
        if (!(value431 == 0)) {
            FUN_140f91ee0(arg2, value361, 1);
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value601 + 0x2b8);
        FUN_140e665d0(arg3, value671);
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult931 = FUN_140e66750(arg4, (value791 + 0x2d0));
        return callResult931;
    }
}
}   // namespace f4m_140e4b2b0

// @f4 0x140e4b330
namespace f4m_140e4b330 {
uint64_t FUN_140e665d0(uint64_t, uint64_t);
uint64_t FUN_140f91ee0(uint64_t, uint64_t, uint8_t);

uint64_t FUN_140e4b330(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value131 == 0) {
        return arg2;
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x2b8);
        const uint32_t value351 = *reinterpret_cast<const uint32_t*>(value281 + 0xb8);
        if (!(value351 == 0)) {
            FUN_140f91ee0(arg2, (value281 + 0xa0), 1);
        }
        const uint64_t value621 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value621 + 0x2b8);
        const uint64_t callResult831 = FUN_140e665d0(arg3, (value691 + 0xa0));
        return callResult831;
    }
}
}   // namespace f4m_140e4b330

// @f4 0x140e4b3a0
namespace f4m_140e4b3a0 {
uint64_t FUN_140e665d0(uint64_t, uint64_t);
uint64_t FUN_140e66750(uint64_t, uint64_t);
uint64_t FUN_140f91ee0(uint64_t, uint64_t, uint8_t);

uint64_t FUN_140e4b3a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value181 == 0) {
        return arg2;
    } else {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value181 + 0x2b8);
        const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361 + 0x58);
        if (!(value431 == 0)) {
            FUN_140f91ee0(arg2, (value361 + 0x40), 1);
        }
        const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x2b8);
        FUN_140e665d0(arg3, (value711 + 0x40));
        const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult1011 = FUN_140e66750(arg4, (value871 + 0x310));
        return callResult1011;
    }
}
}   // namespace f4m_140e4b3a0

// @f4 0x140e4ba40
namespace f4m_140e4ba40 {
// FUN_140e4ba40: returns the address of the part at +0x300 of the object held at +0x10.
// src: reasoned (name unknown)
struct Part_140e4ba40 {
    uint64_t unk00;  // 00
};

struct Inner_140e4ba40 {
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
    Part_140e4ba40 part;  // 300
};

struct Object_140e4ba40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e4ba40* inner;  // 10

    Part_140e4ba40* FUN_140e4ba40();
};

Part_140e4ba40* Object_140e4ba40::FUN_140e4ba40()
{
    return &inner->part;
}
}   // namespace f4m_140e4ba40

// @f4 0x140e4ba60
namespace f4m_140e4ba60 {
// FUN_140e4ba60: returns the address of the part at +0x2E8 of the object held at +0x10.
// src: reasoned (name unknown)
struct Part_140e4ba60 {
    uint64_t unk00;  // 00
};

struct Inner_140e4ba60 {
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
    Part_140e4ba60 part;  // 2E8
};

struct Object_140e4ba60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e4ba60* inner;  // 10

    Part_140e4ba60* FUN_140e4ba60();
};

Part_140e4ba60* Object_140e4ba60::FUN_140e4ba60()
{
    return &inner->part;
}
}   // namespace f4m_140e4ba60

// @f4 0x140e4ba80
namespace f4m_140e4ba80 {
void FUN_140e4ba80(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x540);
    if (!(value2 >= _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x540) = (value2 - arg2);
    return;
}
}   // namespace f4m_140e4ba80
