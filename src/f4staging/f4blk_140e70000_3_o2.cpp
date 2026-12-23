// src/f4staging/f4blk_140e70000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e73370
namespace f4m_140e73370 {
extern "C" void* DAT_145aa4388;
extern "C" bool FUN_140e99520(void* self);
extern "C" void FUN_140e0eaa0(void* self, uint8_t a, uint8_t b, uint8_t c);
extern "C" bool FUN_140e72ed0(void* self, void* arg);

struct Cls_140e73370 {
    uint8_t unk00[8];
    uint8_t* unk08;
};

extern "C" void FUN_140e73370(Cls_140e73370* self, void* arg)
{
    if (!FUN_140e99520(DAT_145aa4388)) {
        uint8_t* p = self->unk08;
        if (p != nullptr) {
            if (*reinterpret_cast<int*>(p + 0x478) == -1) {
                FUN_140e0eaa0(arg, 1, 1, 1);
                return;
            }
            if (!FUN_140e72ed0(self, arg)) {
                uint8_t* q = self->unk08;
                if (q != nullptr) {
                    *reinterpret_cast<uint16_t*>(q + 0x494) = 0;
                }
            }
        }
    }
}
}   // namespace f4m_140e73370

// @f4 0x140e73400
namespace f4m_140e73400 {
extern "C" bool FUN_14047c9d0(void* self);
extern "C" bool FUN_14047c9a0(void* self);
extern "C" void* FUN_1403153b0(void* self, uint32_t a);

struct Cls_140e73400 {
    uint8_t unk00[8];
    void* unk08;
};

struct Cls_140e73400_arg {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

extern "C" bool FUN_140e73400(Cls_140e73400* self, Cls_140e73400_arg* arg, uint32_t flags)
{
    if (self->unk08 == nullptr || arg == nullptr) {
        return false;
    }
    bool di = FUN_14047c9d0(arg);
    void* rcx;
    if (FUN_14047c9a0(arg)) {
        rcx = arg->unk_e0;
    } else {
        rcx = nullptr;
    }
    if (!di) {
        if (rcx == nullptr) {
            return false;
        }
        if (FUN_1403153b0(rcx, flags) == nullptr) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140e73400

// @f4 0x140e738c0
namespace f4m_140e738c0 {
// The part's setting at +0x420.  src: reasoned name
struct Part {
    char unknown000[0x420];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e738c0();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_140e738c0()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e738c0

// @f4 0x140e738e0
namespace f4m_140e738e0 {
struct FUN_140e738e0_Data
{
    uint8_t unk00[0x68];
    void*   value; // 0x68
};

// Reasoned: whether the data (0x08) has a value (0x68).
struct FUN_140e738e0_Object
{
    bool FUN_140e738e0() const;

    uint64_t            unk00;
    FUN_140e738e0_Data* data; // 0x08
};

bool FUN_140e738e0_Object::FUN_140e738e0() const
{
    void* value = data ? data->value : NULL;
    return value != NULL;
}
}   // namespace f4m_140e738e0

// @f4 0x140e73910
namespace f4m_140e73910 {
// The part's value at +0x3f8.  src: reasoned name
struct Part {
    char unknown000[0x3f8];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e73910() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e73910() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e73910

// @f4 0x140e73930
namespace f4m_140e73930 {
// The part's setting at +0x3f8.  src: reasoned name
struct Part {
    char unknown000[0x3f8];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e73930(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e73930(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e73930

// @f4 0x140e73950
namespace f4m_140e73950 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x238.  src: reasoned name
struct Part {
    char unknown000[0x238];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_140e73950() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e73950() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140e73950

// @f4 0x140e73970
namespace f4m_140e73970 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset428(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[266];
    }
    return 0.0f;
}
}   // namespace f4m_140e73970

// @f4 0x140e73990
namespace f4m_140e73990 {
// FUN_140e73990: sets the float at +0x428 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e73990 {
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
    float    value;  // 428
};

struct Object_140e73990 {
    uint64_t unk00;  // 00
    Inner_140e73990* inner;  // 08

    void FUN_140e73990(float a_value);
};

void Object_140e73990::FUN_140e73990(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e73990

// @f4 0x140e739b0
namespace f4m_140e739b0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset42C(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[267];
    }
    return 0.0f;
}
}   // namespace f4m_140e739b0

// @f4 0x140e739d0
namespace f4m_140e739d0 {
// FUN_140e739d0: sets the float at +0x42C of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e739d0 {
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
    uint32_t unk428;  // 428
    float    value;  // 42C
};

struct Object_140e739d0 {
    uint64_t unk00;  // 00
    Inner_140e739d0* inner;  // 08

    void FUN_140e739d0(float a_value);
};

void Object_140e739d0::FUN_140e739d0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e739d0

// @f4 0x140e739f0
namespace f4m_140e739f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0xb8.  src: reasoned name
struct Part {
    char unknown000[0xb8];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_140e739f0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e739f0() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e739f0

// @f4 0x140e73a10
namespace f4m_140e73a10 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetC0(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[48];
    }
    return 0.0f;
}
}   // namespace f4m_140e73a10

// @f4 0x140e73a30
namespace f4m_140e73a30 {
// FUN_140e73a30: sets the float at +0xC0 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e73a30 {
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
    float    value;  // C0
};

struct Object_140e73a30 {
    uint64_t unk00;  // 00
    Inner_140e73a30* inner;  // 08

    void FUN_140e73a30(float a_value);
};

void Object_140e73a30::FUN_140e73a30(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e73a30

// @f4 0x140e73a50
namespace f4m_140e73a50 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetB8(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[46];
    }
    return 0.0f;
}
}   // namespace f4m_140e73a50

// @f4 0x140e73a70
namespace f4m_140e73a70 {
// FUN_140e73a70: sets the float at +0xB8 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e73a70 {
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
    float    value;  // B8
};

struct Object_140e73a70 {
    uint64_t unk00;  // 00
    Inner_140e73a70* inner;  // 08

    void FUN_140e73a70(float a_value);
};

void Object_140e73a70::FUN_140e73a70(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e73a70

// @f4 0x140e73a90
namespace f4m_140e73a90 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetBC(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[47];
    }
    return 0.0f;
}
}   // namespace f4m_140e73a90

// @f4 0x140e73ab0
namespace f4m_140e73ab0 {
void FUN_140e73ab0(void *object, float value) {
  char *bytes = static_cast<char *>(object);
  void *nested = *reinterpret_cast<void **>(bytes + 8);
  if (nested) {
    *reinterpret_cast<float *>(static_cast<char *>(nested) + 0xbc) = value;
  }
}
}   // namespace f4m_140e73ab0

// @f4 0x140e73ad0
namespace f4m_140e73ad0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetCC(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[51];
    }
    return 0.0f;
}
}   // namespace f4m_140e73ad0

// @f4 0x140e73af0
namespace f4m_140e73af0 {
// FUN_140e73af0: sets the float at +0xCC of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e73af0 {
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
    uint32_t unkC8;  // C8
    float    value;  // CC
};

struct Object_140e73af0 {
    uint64_t unk00;  // 00
    Inner_140e73af0* inner;  // 08

    void FUN_140e73af0(float a_value);
};

void Object_140e73af0::FUN_140e73af0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e73af0

// @f4 0x140e73b10
namespace f4m_140e73b10 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetC4(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[49];
    }
    return 0.0f;
}
}   // namespace f4m_140e73b10

// @f4 0x140e73b30
namespace f4m_140e73b30 {
struct Target_140e73b30
{
    char pad00[0xC4];
    float value;            // 0xC4
};

struct Holder_140e73b30
{
    char pad00[8];
    Target_140e73b30* target;   // 0x08
};

void FUN_140e73b30(Holder_140e73b30* self, float value)
{
    if (self->target)
        self->target->value = value;
}
}   // namespace f4m_140e73b30

// @f4 0x140e73b50
namespace f4m_140e73b50 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetC8(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[50];
    }
    return 0.0f;
}
}   // namespace f4m_140e73b50

// @f4 0x140e73b70
namespace f4m_140e73b70 {
// FUN_140e73b70: sets the float at +0xC8 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e73b70 {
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
    float    value;  // C8
};

struct Object_140e73b70 {
    uint64_t unk00;  // 00
    Inner_140e73b70* inner;  // 08

    void FUN_140e73b70(float a_value);
};

void Object_140e73b70::FUN_140e73b70(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e73b70

// @f4 0x140e73b90
namespace f4m_140e73b90 {
// The part's byte setting at +0x4ab.  src: reasoned name
struct Part {
    char unknown000[0x4ab];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e73b90(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e73b90(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e73b90

// @f4 0x140e73bb0
namespace f4m_140e73bb0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AB(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1195]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e73bb0

// @f4 0x140e73bd0
namespace f4m_140e73bd0 {
// The part's byte setting at +0x4af.  src: reasoned name
struct Part {
    char unknown000[0x4af];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e73bd0(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e73bd0(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e73bd0

// @f4 0x140e73bf0
namespace f4m_140e73bf0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AF(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1199]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e73bf0

// @f4 0x140e73c10
namespace f4m_140e73c10 {
class AIProcess;
class BSAnimationGraphManager;
class BSFixedString;
class NiAVObject;
class TESBoundObject;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;
struct MiddleLowProcessData;
struct MiddleHighProcessData;

enum SIT_SLEEP_STATE {
    kNotSittingOrSleeping
}; // src: reasoned name

enum KNOCK_STATE {
    kKnockNormal,
    kKnockOut = 3,
    kKnockQueued = 6
}; // src: reasoned name

// src: modding community
enum COL_LAYER {
    kLayerBiped = 8
};

namespace bhkUtilFunctions {
namespace AttachCollisionObjectsMassMode {
enum Enum {
    kRestoreMass = 1
}; // src: reasoned name
}
void SetLayerAndGroup(NiAVObject* object, COL_LAYER layer, unsigned int group);
void AttachCollisionObjects(NiAVObject* object, AttachCollisionObjectsMassMode::Enum massMode);
}

// src: PC_PDB_2019 0x140d961b0
class CFilter {
public:
    unsigned short GetGroup() const { return group; }

private:
    unsigned short layerAndFlags;
    unsigned short group;
};

// src: RTTI
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

private:
    long refCount;
};

// src: RTTI
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    void Reset() {
        T* object = pointer;
        if (object) {
            object->DecRef();
        }
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI
namespace RagdollSystemUtils {
struct SetPhysicsWorldFunctor {
    bhkWorld* world;
    bool defer;
};
struct AddRagdollToWorldFunctor { bool added; };
struct UpdateRagdollConstraints { bool updated; };
struct RemoveAttachmentsFromWorldFunctor { bool removed; };
struct RestoreOriginalMassInRagdollFunctor { bool restored; };
}

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& functor);
};

// src: RTTI
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual bool GetGraphVariableImpl(const BSFixedString& name, int& value) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& name, float& value) const;
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& manager) const;

    template <class Functor>
    void ForEachAnimationGraph(Functor& functor) {
        BSTSmartPointer<BSAnimationGraphManager> manager;
        if (GetAnimationGraphManagerImpl(manager)) {
            manager->ForEachAnimationGraph(functor);
        }
        manager.Reset();
    }
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: reasoned names from event source registration and notification
template <class Event>
class BSTEventSource {
    template <class Item>
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    SinkArray<BSTEventSink<Event>*> sinks;
    SinkArray<BSTEventSink<Event>*> pendingRegisters;
    SinkArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
struct BGSActorCellEvent;

// src: RTTI
class TESForm {
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void Save();
    virtual void LoadHeader();
    virtual void Sort();
    virtual void CreateDuplicateForm();
    virtual bool AddChange(int changeFlags);

private:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BSHandleRefObject : public BSIntrusiveRefCounted {};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<BGSActorCellEvent> {
public:
    virtual NiAVObject* Get3D() const;

    TESObjectCELL* parentCell;
    TESBoundObject* objectReference;
    NiPoint3 angle;
    NiPoint3 location;
    void* loadedData;
    void* extraList;
    void* inventoryList;
    void* activationData;
    void* referenceLighting;
    void* referenceAnimation;
};

// src: RTTI
class MagicTarget {
public:
    virtual ~MagicTarget();

    void* deferredEffects;
    unsigned char flags;
};

// src: RTTI
class ActorState {
public:
    virtual ~ActorState();
    virtual unsigned short DoGetMoveMode() const;
    virtual unsigned short DoGetMoveModeBits() const;
    virtual bool DoSetMoveMode(unsigned short mode);
    virtual bool DoSetMoveModeBits(unsigned short mode);
    virtual bool DoClearMoveModeBits(unsigned short mode);
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetMovementHeading() const;
    virtual void DoGetPathingLocation() const;
    virtual bool DoGetCurrentMaxSpeeds() const;
    virtual float DoGetMovementHeight() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters() const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetFlightAngleGain() const;
    virtual bool DoCanRotate() const;
    virtual void DoGetFaceTargetSource() const;
    virtual bool DoShouldDecelerateToStop() const;
    virtual void DoGetMaxAngles() const;
    virtual void DoGetDirectionVector() const;
    virtual void DoGetDirectionAngles() const;
    virtual void DoGetRotation() const;
    virtual void DoGetTransform() const;
    virtual void DoGetCCRotation() const;
    virtual void DoGetCCTransform() const;
    virtual float DoGetMinSpeed() const;
    virtual float DoGetMaxSpeed() const;
    virtual void DoGetMaxRotationSpeed() const;
    virtual void DoGetCurrentWalkRunPercent() const;
    virtual bool SetWeaponMagicDrawn(bool drawn);
    virtual bool SetSneaking(bool sneaking);
    virtual bool SetInIronSightsImpl(bool inSights);
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE state);
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;

    KNOCK_STATE GetKnockState() const { return static_cast<KNOCK_STATE>(knockState); }
    void SetKnockState(KNOCK_STATE state) { knockState = static_cast<unsigned int>(state); }

private:
    unsigned int movementAndLifeState : 21;
    unsigned int knockState : 4;
    unsigned int combatState : 7;
    unsigned int additionalState;
};

struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;

// src: PC_PDB_2019 0x140e73c10
class Actor :
    public TESObjectREFR,
    public MagicTarget,
    public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>,
    public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>,
    public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>,
    public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor,
    public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent> {
public:
    void StopInteractingQuick(bool stopAnimation, bool clearInteraction, bool force);
    void InterruptCast(bool refund);
    CFilter GetCollisionFilter() const;
    NiAVObject* GetRoot3D() const;

    bool CanRagdoll() const { return canRagdoll; } // src: reasoned name

private:
    unsigned int actorFlags : 31;
    unsigned int canRagdoll : 1;
};

// src: PC_PDB_2019 0x140e73c10
class AIProcess {
public:
    void KnockParalyze(Actor& arActor);

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x1403b49a0
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

// src: reasoned names for the scene and simulation data owned by the physics world
class bhkWorld {
public:
    hknpBSWorld* GetWorld() const { return world; }

private:
    virtual ~bhkWorld();

    void* scene;
    void* collisionFilter;
    void* stepListeners;
    void* contactListeners;
    void* bodyListeners;
    void* worldOriginData;
    void* worldGravityData;
    void* systems;
    void* constraints;
    void* collisionObjects;
    void* worldSignals;
    hknpBSWorld* world;
};

struct KnockParalyzeEquippedItem;

extern "C" {
void FUN_140e8a790(AIProcess* process, unsigned char equipIndex, const KnockParalyzeEquippedItem& callback);
bool FUN_14081d3f0(IAnimationGraphManagerHolder* holder, const BSFixedString& variable, int value);
void FUN_140e86550(Actor& actor);
void FUN_141d6d890(hknpBSWorld* world);
void FUN_141d6d8b0(hknpBSWorld* world);
void FUN_141d6d8f0(hknpBSWorld* world);
extern const BSFixedString DAT_1458d5248;
}

extern "C" __declspec(thread) bool DAT_146a8d539; // Physics command deferral flag.

// src: reasoned name for the scoped Havok access mode
class PhysicsWorldLock {
public:
    enum Mode {
        kRead,
        kWrite,
        kDeferred
    };

    explicit PhysicsWorldLock(bhkWorld* wrapper, Mode access) : mode(access) {
        if (!DAT_146a8d539) {
            if (wrapper) {
                world = wrapper->GetWorld();
                if (world) {
                    FUN_141d6d890(world);
                }
            } else {
                world = nullptr;
            }
        } else {
            mode = kDeferred;
            world = nullptr;
        }
    }

    void Unlock() {
        if (world) {
            if (mode == kRead) {
                FUN_141d6d8f0(world);
            } else {
                FUN_141d6d8b0(world);
            }
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: reasoned name for the equipped-item visitor's reference capture
struct KnockParalyzeEquippedItemState {
    bool alreadyProcessed;
};

struct KnockParalyzeEquippedItem {
    bool* alreadyProcessed;
};

// src: PC_PDB_2019 0x140e73c10
void AIProcess::KnockParalyze(Actor& arActor) {
    const KNOCK_STATE knockState = arActor.GetKnockState();
    if (pMiddleHigh && arActor.CanRagdoll() &&
        (knockState == kKnockNormal || knockState == kKnockQueued)) {
        if (arActor.DoGetSitSleepState() != kNotSittingOrSleeping) {
            arActor.StopInteractingQuick(true, true, false);
        }
        arActor.InterruptCast(false);

        KnockParalyzeEquippedItemState itemState = {};
        const KnockParalyzeEquippedItem visitEquippedItem = {&itemState.alreadyProcessed};
        FUN_140e8a790(this, 43, visitEquippedItem);
        arActor.AddChange(4);

        bhkWorld* world = arActor.parentCell ? arActor.parentCell->GetHavokWorld() : nullptr;
        RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc = {world, false};
        arActor.ForEachAnimationGraph(setWorldFunc);
        arActor.SetKnockState(kKnockOut);

        PhysicsWorldLock lock(world, PhysicsWorldLock::kWrite);
        const unsigned int group = arActor.GetCollisionFilter().GetGroup();
        bhkUtilFunctions::SetLayerAndGroup(arActor.TESObjectREFR::Get3D(), kLayerBiped, group);

        RagdollSystemUtils::AddRagdollToWorldFunctor addRagdollFunc = {false};
        arActor.ForEachAnimationGraph(addRagdollFunc);
        RagdollSystemUtils::UpdateRagdollConstraints updateRagdollConstraintsFunc = {false};
        arActor.ForEachAnimationGraph(updateRagdollConstraintsFunc);
        RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor removeAttachmentsFunc = {false};
        arActor.ForEachAnimationGraph(removeAttachmentsFunc);
        RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor restoreOriginalMassInRagdollFunc = {false};
        arActor.ForEachAnimationGraph(restoreOriginalMassInRagdollFunc);

        bhkUtilFunctions::AttachCollisionObjects(arActor.GetRoot3D(),
                                                bhkUtilFunctions::AttachCollisionObjectsMassMode::kRestoreMass);
        FUN_14081d3f0(&arActor, DAT_1458d5248, 1);
        FUN_140e86550(arActor);
        lock.Unlock();
    }
}
}   // namespace f4m_140e73c10

// @f4 0x140e73f40
namespace f4m_140e73f40 {
struct Point_140e73f40
{
    float x;
    float y;
    float z;
};

extern void* DAT_145ac64f0;

void FUN_140d598b0(void* manager, void* a, float x, float y, float z, float w);

struct Object_140e73f40
{
    void FUN_140e73f40(void* a, const Point_140e73f40* point, float w);

    void* unk00;
    void* unk08; // 0x08
};

void Object_140e73f40::FUN_140e73f40(void* a, const Point_140e73f40* point, float w)
{
    if (unk08)
    {
        FUN_140d598b0(DAT_145ac64f0, a, point->x, point->y, point->z, w);
    }
}
}   // namespace f4m_140e73f40
