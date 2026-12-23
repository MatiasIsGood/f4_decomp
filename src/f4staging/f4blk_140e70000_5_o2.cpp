// src/f4staging/f4blk_140e70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140e752d0
namespace f4m_140e752d0 {
// The part's value at +0x3c0.  src: reasoned name
struct Part {
    char unknown000[0x3c0];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e752d0() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e752d0() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e752d0

// @f4 0x140e752f0
namespace f4m_140e752f0 {
// The part's setting at +0x3c0.  src: reasoned name
struct Part {
    char unknown000[0x3c0];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e752f0(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e752f0(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e752f0

// @f4 0x140e75310
namespace f4m_140e75310 {
struct Obj {
    char m_pad_0x0[0x8];
    char* m_value;
};

int FUN_140e75310(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x478) : -1; }
}   // namespace f4m_140e75310

// @f4 0x140e75330
namespace f4m_140e75330 {
struct Obj {
    char m_pad_0x0[0x8];
    char* m_value;
};

int FUN_140e75330(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x47c) : -1; }
}   // namespace f4m_140e75330

// @f4 0x140e75350
namespace f4m_140e75350 {
struct TargetObject
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk_field_97;
    uint64_t unk_field_98;
    uint64_t unk_field_99;
    uint64_t unk_field_100;
    uint64_t unk_field_101;
    uint64_t unk_field_102;
    uint64_t unk_field_103;
    uint64_t unk_field_104;
    uint64_t unk_field_105;
    uint64_t unk_field_106;
    uint64_t unk_field_107;
    uint64_t unk_field_108;
    uint64_t unk_field_109;
    uint64_t unk_field_110;
    uint64_t unk_field_111;
    uint64_t unk_field_112;
    uint64_t unk_field_113;
    uint64_t unk_field_114;
    uint64_t unk_field_115;
    uint64_t unk_field_116;
    uint64_t unk_field_117;
    uint64_t unk_field_118;
    uint64_t unk_field_119;
    uint64_t unk_field_120;
    uint64_t unk_field_121;
    uint64_t unk_field_122;
    uint64_t unk_field_123;
    uint64_t unk_field_124;
    uint64_t unk_field_125;
    uint64_t unk_field_126;
    uint64_t unk_field_127;
    uint64_t unk_field_128;
    uint64_t unk_field_129;
    uint64_t unk_field_130;
    uint64_t unk_field_131;
    uint64_t unk_field_132;
    uint64_t unk_field_133;
    uint64_t unk_field_134;
    uint64_t unk_field_135;
    uint64_t unk_field_136;
    uint64_t unk_field_137;
    uint64_t unk_field_138;
    uint64_t unk_field_139;
    uint64_t unk_field_140;
    uint64_t unk_field_141;
    uint64_t unk_field_142;
    uint64_t unk_field_143;
    uint32_t unk478;
};

extern "C" void FUN_140e75350(void* rcx, uint32_t edx)
{
    
    
    
    
    struct Container
    {
        uint64_t unk00;
        TargetObject* target;
    };

    Container* container = (Container*)rcx;
    TargetObject* target = container->target;

    if (target != nullptr)
    {
        target->unk478 = edx;
    }
}
}   // namespace f4m_140e75350

// @f4 0x140e75370
namespace f4m_140e75370 {
// name: callers IsCurrentFurnitureRef/Obj, CurrentFurnitureHasKeyword

extern uint32_t DAT_1438cce04;

// src: reasoned name (returns the value at offset 0x3a4 of the object held at +8, or a global default)
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* self, uint32_t* out)
{
    char* obj = *(char**)((char*)self + 8);
    uint32_t* value;
    if (obj) {
        value = (uint32_t*)(obj + 0x3a4);
    } else {
        value = &DAT_1438cce04;
    }
    *out = *value;
    return out;
}
}   // namespace f4m_140e75370

// @f4 0x140e753a0
namespace f4m_140e753a0 {
// A 32-bit handle with a copy constructor.
struct Handle {
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

extern const Handle DAT_1438cce04;  // the empty handle

struct Owner {
    uint64_t unk00;
    char* linked;

    Handle FUN_140e753a0() const;
};

// FUN_140e753a0: the handle at +0x3a8 of the linked object, or the empty handle when nothing is linked.  src: reasoned name (placeholder kept)
Handle Owner::FUN_140e753a0() const
{
    const Handle* source = linked ? (const Handle*)(linked + 0x3a8) : &DAT_1438cce04;
    return *source;
}
}   // namespace f4m_140e753a0

// @f4 0x140e755e0
namespace f4m_140e755e0 {
// The part's setting at +0x4b7.  src: reasoned name
struct Part {
    char unknown000[0x4b7];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e755e0();
};

// Sets the part's setting to 1, if there is a part.
void Owner::FUN_140e755e0()
{
    if (part)
        part->setting = 1;
}
}   // namespace f4m_140e755e0

// @f4 0x140e75600
namespace f4m_140e75600 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B7(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1207]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e75600

// @f4 0x140e75620
namespace f4m_140e75620 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0xdc.  src: reasoned name
struct Part {
    char unknown000[0xdc];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_140e75620() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e75620() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e75620

// @f4 0x140e75640
namespace f4m_140e75640 {
void FUN_140e75640(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(value1 + 0xdc) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        *reinterpret_cast<uint32_t*>(value1 + 0xe0) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(value1 + 0xe4) = value6;
    }
}
}   // namespace f4m_140e75640

// @f4 0x140e75670
namespace f4m_140e75670 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset418(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[262];
    }
    return 0.0f;
}
}   // namespace f4m_140e75670

// @f4 0x140e75690
namespace f4m_140e75690 {
// FUN_140e75690: sets the float at +0x418 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e75690 {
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
    float    value;  // 418
};

struct Object_140e75690 {
    uint64_t unk00;  // 00
    Inner_140e75690* inner;  // 08

    void FUN_140e75690(float a_value);
};

void Object_140e75690::FUN_140e75690(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e75690

// @f4 0x140e756b0
namespace f4m_140e756b0 {
extern "C" {
extern float DAT_142c4b1f0;
}

struct FloatOwner {
    char precedingFields[0x41c];
    float value;
};

struct Holder {
    void* precedingField;
    FloatOwner* owner;
};

// FUN_140e756b0: returns the owner's value, or a default when there is no owner.
float FUN_140e756b0(Holder* self)
{
    FloatOwner* owner = self->owner;
    if (owner)
        return owner->value;
    return DAT_142c4b1f0;
}
}   // namespace f4m_140e756b0

// @f4 0x140e756e0
namespace f4m_140e756e0 {
// FUN_140e756e0: sets the float at +0x41C of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e756e0 {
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
    uint32_t unk418;  // 418
    float    value;  // 41C
};

struct Object_140e756e0 {
    uint64_t unk00;  // 00
    Inner_140e756e0* inner;  // 08

    void FUN_140e756e0(float a_value);
};

void Object_140e756e0::FUN_140e756e0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e756e0

// @f4 0x140e75700
namespace f4m_140e75700 {
struct Owner {
    uint64_t unk00;
    char* linked;
};

// FUN_140e75700: copies the pointer at +0x470 of the linked object and reports whether it is set.  src: reasoned name (placeholder kept)
bool FUN_140e75700(Owner* self, void** result)
{
    if (self->linked)
        *result = *(void**)(self->linked + 0x470);
    return self->linked && *result;
}
}   // namespace f4m_140e75700

// @f4 0x140e75730
namespace f4m_140e75730 {
struct FUN_140e75730_Struct
{
    uint64_t unk00;
    uint64_t* unk08;
};

extern "C" void FUN_140e75730(FUN_140e75730_Struct* self, uint64_t* val_rdx)
{
    uint64_t* r8 = self->unk08;

    if (r8 != nullptr)
    {
        uint64_t rax = *val_rdx;
        uint64_t* target = (uint64_t*)r8;
        target[0x470 / 8] = rax;
    }
}
}   // namespace f4m_140e75730

// @f4 0x140e75750
namespace f4m_140e75750 {
struct Obj {
    char m_pad_0x0[0x8];
    char* m_value;
};

int FUN_140e75750(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x478) : 0; }
}   // namespace f4m_140e75750

// @f4 0x140e75770
namespace f4m_140e75770 {
struct TargetObject
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk_field_97;
    uint64_t unk_field_98;
    uint64_t unk_field_99;
    uint64_t unk_field_100;
    uint64_t unk_field_101;
    uint64_t unk_field_102;
    uint64_t unk_field_103;
    uint64_t unk_field_104;
    uint64_t unk_field_105;
    uint64_t unk_field_106;
    uint64_t unk_field_107;
    uint64_t unk_field_108;
    uint64_t unk_field_109;
    uint64_t unk_field_110;
    uint64_t unk_field_111;
    uint64_t unk_field_112;
    uint64_t unk_field_113;
    uint64_t unk_field_114;
    uint64_t unk_field_115;
    uint64_t unk_field_116;
    uint64_t unk_field_117;
    uint64_t unk_field_118;
    uint64_t unk_field_119;
    uint64_t unk_field_120;
    uint64_t unk_field_121;
    uint64_t unk_field_122;
    uint64_t unk_field_123;
    uint64_t unk_field_124;
    uint64_t unk_field_125;
    uint64_t unk_field_126;
    uint64_t unk_field_127;
    uint64_t unk_field_128;
    uint64_t unk_field_129;
    uint64_t unk_field_130;
    uint64_t unk_field_131;
    uint64_t unk_field_132;
    uint64_t unk_field_133;
    uint64_t unk_field_134;
    uint64_t unk_field_135;
    uint64_t unk_field_136;
    uint64_t unk_field_137;
    uint64_t unk_field_138;
    uint64_t unk_field_139;
    uint64_t unk_field_140;
    uint64_t unk_field_141;
    uint64_t unk_field_142;
    uint64_t unk_field_143;
    uint32_t unk478;
};

extern "C" void FUN_140e75770(void* rcx, uint32_t edx)
{
    
    
    
    
    struct Container
    {
        uint64_t unk00;
        TargetObject* target;
    };

    Container* container = (Container*)rcx;
    TargetObject* target = container->target;

    if (target != nullptr)
    {
        target->unk478 = edx;
    }
}
}   // namespace f4m_140e75770

// @f4 0x140e75790
namespace f4m_140e75790 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x4b6.  src: reasoned name
struct Part {
    char unknown000[0x4b6];
    bool flag;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool FUN_140e75790() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e75790() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e75790

// @f4 0x140e757b0
namespace f4m_140e757b0 {
// The part's byte setting at +0x4b6.  src: reasoned name
struct Part {
    char unknown000[0x4b6];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e757b0(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e757b0(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e757b0

// @f4 0x140e757d0
namespace f4m_140e757d0 {
void FUN_140e757d0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x3a4);
        *reinterpret_cast<uint32_t*>(value1 + 0x3a8) = value2;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + 0x478);
        *reinterpret_cast<uint32_t*>(value4 + 0x47c) = value5;
    }
}
}   // namespace f4m_140e757d0
