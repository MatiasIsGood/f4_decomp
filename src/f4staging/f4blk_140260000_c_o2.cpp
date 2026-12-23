// src/f4staging/f4blk_140260000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14026c040
namespace f4m_14026c040 {
// FUN_14026c040: passes the call on to the object held at +0x370.
// src: reasoned (name unknown)
struct Inner_14026c040 {
    uint64_t unk00;  // 00

    void FUN_1402667d0();
};

struct Object_14026c040 {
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
    Inner_14026c040* inner;  // 370

    void FUN_14026c040();
};

void Object_14026c040::FUN_14026c040()
{
    inner->FUN_1402667d0();
}
}   // namespace f4m_14026c040

// @f4 0x14026c2b0
namespace f4m_14026c2b0 {
extern float DAT_1458e1328;

struct Object2_14026c2b0 {
    float x; 
    float y; 
    float z; 
};

__declspec(align(16)) struct Point4_14026c2b0 {
    float x; 
    float y; 
    float z; 
    float w; 
};

__declspec(align(16)) struct Point4Pair_14026c2b0 {
    Point4_14026c2b0 first; 
    Point4_14026c2b0 second; 
};

struct Object_14026c2b0 {
    uint8_t unk00[0x738]; 
    Object2_14026c2b0* unk738; 
    Object2_14026c2b0* unk740; 
};

void FUN_14026c2b0(Object_14026c2b0* object, Point4Pair_14026c2b0* result)
{
    float scale = DAT_1458e1328;

    Object2_14026c2b0* first = object->unk738;
    Point4Pair_14026c2b0 computed;
    computed.first.x = scale * first->x;
    computed.first.y = scale * first->y;
    computed.first.z = scale * first->z;
    computed.first.w = 0.0f;

    Object2_14026c2b0* second = object->unk740;
    computed.second.x = scale * second->x;
    computed.second.y = scale * second->y;
    computed.second.z = scale * second->z;
    computed.second.w = 0.0f;

    *result = computed;
}
}   // namespace f4m_14026c2b0

// @f4 0x14026c710
namespace f4m_14026c710 {
void FUN_14026ca90();

void FUN_14026c710(void)
{
    FUN_14026ca90();
    return;
}
}   // namespace f4m_14026c710
