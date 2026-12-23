// src/f4staging/f4blk_140df0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x140df3170
namespace f4m_140df3170 {
class Actor;

// src: RTTI (slot 224 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df3170(Actor* object)
{
}
}   // namespace f4m_140df3170

// @f4 0x140df3180
namespace f4m_140df3180 {
struct Obj {
    char m_pad[0xf9];
    unsigned char m_value;
};

void FUN_140df3180(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140df3180

// @f4 0x140df3190
namespace f4m_140df3190 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140df3190(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0xE02)) &= 0xF7;
    uint8_t value1 = arg1 & 1;
    uint8_t value2 = value1 << 3;
    *reinterpret_cast<uint8_t*>((arg0 + 0xE02)) |= value2;
}
}   // namespace f4m_140df3190

// @f4 0x140df31b0
namespace f4m_140df31b0 {
// src: reasoned - float setter at 0xcd8
void FUN_140df31b0(void* self, float v)
{
    *(float*)((char*)self + 0xcd8) = v;
}
}   // namespace f4m_140df31b0

// @f4 0x140df31c0
namespace f4m_140df31c0 {
struct UnkObject {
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
    void* unk60;
};

void FUN_140df31c0(UnkObject* self, void* value) {
    self->unk60 = value;
}
}   // namespace f4m_140df31c0

// @f4 0x140df31d0
namespace f4m_140df31d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
};
void FUN_140df31d0(UnknownRecord* record, int value)
{
    record->unk58 = value;
}
}   // namespace f4m_140df31d0

// @f4 0x140df31e0
namespace f4m_140df31e0 {
struct Obj {
    char m_pad[0xd8];
    int m_value;
};

void FUN_140df31e0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140df31e0

// @f4 0x140df31f0
namespace f4m_140df31f0 {
extern __declspec(thread) uint64_t DAT_146a8c890;

void FUN_140df31f0(uint64_t arg1)
{
    DAT_146a8c890 = arg1;
}
}   // namespace f4m_140df31f0

// @f4 0x140df3210
namespace f4m_140df3210 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask800(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x800;
    } else {
        fields[180] &= ~0x800;
    }
}
}   // namespace f4m_140df3210

// @f4 0x140df3230
namespace f4m_140df3230 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x1;
    } else {
        fields[180] &= ~0x1;
    }
}
}   // namespace f4m_140df3230

// @f4 0x140df3250
namespace f4m_140df3250 {
struct Self140df3250 {
    short f00;
    short f02;
};

// src: reasoned — writes two 16-bit fields
void FUN_140df3250(Self140df3250* self, short a, short b)
{
    self->f00 = a;
    self->f02 = b;
}
}   // namespace f4m_140df3250

// @f4 0x140df3260
namespace f4m_140df3260 {
// A float kept as a one-member struct.
struct FUN_140df3260_Value
{
    float value;
};

// Reasoned: stores the value at 0x48.
struct FUN_140df3260_Object
{
    void FUN_140df3260(float value);

    uint8_t             unk00[0x48];
    FUN_140df3260_Value stored; // 0x48
};

void FUN_140df3260_Object::FUN_140df3260(float value)
{
    FUN_140df3260_Value v = { value };
    stored = v;
}
}   // namespace f4m_140df3260

// @f4 0x140df3270
namespace f4m_140df3270 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt20Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[8] |= 0x20;
    } else {
        fields[8] &= ~0x20;
    }
}
}   // namespace f4m_140df3270

// @f4 0x140df3280
namespace f4m_140df3280 {
struct Self140df3280 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    int f28;
    unsigned int value;
};

// src: reasoned — clears the given bits in the field at 0x2c
void FUN_140df3280(Self140df3280* self, unsigned int mask)
{
    self->value &= ~mask;
}
}   // namespace f4m_140df3280

// @f4 0x140df3290
namespace f4m_140df3290 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask1000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x1000000;
    } else {
        fields[180] &= ~0x1000000;
    }
}
}   // namespace f4m_140df3290

// @f4 0x140df32b0
namespace f4m_140df32b0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x400;
    } else {
        fields[180] &= ~0x400;
    }
}
}   // namespace f4m_140df32b0

// @f4 0x140df32d0
namespace f4m_140df32d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask10000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x10000;
    } else {
        fields[180] &= ~0x10000;
    }
}
}   // namespace f4m_140df32d0

// @f4 0x140df32f0
namespace f4m_140df32f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
};
void FUN_140df32f0(UnknownRecord* record, unsigned char value)
{
    record->unk1c = value;
}
}   // namespace f4m_140df32f0

// @f4 0x140df3300
namespace f4m_140df3300 {
struct ObjectWithFloat4c {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  uint32_t unk48;
  float value4c;
};

void FUN_140df3300(ObjectWithFloat4c *object, float value) {
  object->value4c = value;
}
}   // namespace f4m_140df3300

// @f4 0x140df3310
namespace f4m_140df3310 {
// Stores value into the object's float slot at offset 0x50, its twenty-first float field.
void FUN_140df3310(float* fields, float value)
{
    fields[20] = value;
}
}   // namespace f4m_140df3310

// @f4 0x140df3320
namespace f4m_140df3320 {
struct Self140df3320 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300; void* f308; void* f310; void* f318; void* f320; void* f328; void* f330; void* f338; void* f340; void* f348; void* f350; void* f358; void* f360; void* f368; void* f370; void* f378; void* f380; void* f388; void* f390; void* f398; void* f3a0; int f3a8;
    float value;
};

// src: reasoned - field accessor at offset 0x3ac
void FUN_140df3320(Self140df3320* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140df3320

// @f4 0x140df3330
namespace f4m_140df3330 {
struct Obj {
    char m_pad[0xd88];
    int m_value;
};

void FUN_140df3330(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140df3330

// @f4 0x140df3340
namespace f4m_140df3340 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask4000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x4000;
    } else {
        fields[272] &= ~0x4000;
    }
}
}   // namespace f4m_140df3340

// @f4 0x140df3360
namespace f4m_140df3360 {
struct Obj {
    char m_pad_0x0[0x370];
    void* m_value;
};

void FUN_140df3360(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140df3360

// @f4 0x140df3370
namespace f4m_140df3370 {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void FUN_140df3370(bool on);
};

// Turns flag 0x40 on or off.
void Flags::FUN_140df3370(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}
}   // namespace f4m_140df3370

// @f4 0x140df3390
namespace f4m_140df3390 {
// FUN_140df3390: sets or clears flag 0x100 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_140df3390 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_140df3390(bool a_set);
};

void Object_140df3390::FUN_140df3390(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_140df3390

// @f4 0x140df33b0
namespace f4m_140df33b0 {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void FUN_140df33b0(bool on);
};

// Turns flag 0x20 on or off.
void Flags::FUN_140df33b0(bool on)
{
    if (on)
        bits |= 0x20;
    else
        bits &= ~0x20;
}
}   // namespace f4m_140df33b0

// @f4 0x140df33d0
namespace f4m_140df33d0 {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void FUN_140df33d0(bool on);
};

// Turns flag 0x8 on or off.
void Flags::FUN_140df33d0(bool on)
{
    if (on)
        bits |= 0x8;
    else
        bits &= ~0x8;
}
}   // namespace f4m_140df33d0

// @f4 0x140df33f0
namespace f4m_140df33f0 {
void FUN_140df33f0(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace f4m_140df33f0

// @f4 0x140df3410
namespace f4m_140df3410 {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void FUN_140df3410(bool on);
};

// Turns flag 0x4 on or off.
void Flags::FUN_140df3410(bool on)
{
    if (on)
        bits |= 0x4;
    else
        bits &= ~0x4;
}
}   // namespace f4m_140df3410

// @f4 0x140df3430
namespace f4m_140df3430 {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void FUN_140df3430(bool on);
};

// Turns flag 0x10 on or off.
void Flags::FUN_140df3430(bool on)
{
    if (on)
        bits |= 0x10;
    else
        bits &= ~0x10;
}
}   // namespace f4m_140df3430

// @f4 0x140df3450
namespace f4m_140df3450 {
extern "C" void FUN_140df3450(void* rcx, uint8_t r8)
{
    uint16_t* target = (uint16_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target |= 0x200;
    }
    else
    {
        *target &= 0xfdff;
    }
}
}   // namespace f4m_140df3450

// @f4 0x140df3470
namespace f4m_140df3470 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask80(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x80;
    } else {
        fields[272] &= ~0x80;
    }
}
}   // namespace f4m_140df3470

// @f4 0x140df3490
namespace f4m_140df3490 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void FUN_140df3490(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_140df3490

// @f4 0x140df34a0
namespace f4m_140df34a0 {
// An object with 32-bit flags at +0x48.  src: reasoned name
struct Flags {
    char unknown000[0x48];
    uint32_t bits;

    void FUN_140df34a0(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_140df34a0(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_140df34a0

// @f4 0x140df34b0
namespace f4m_140df34b0 {
// An object with 32-bit flags at +0x2c.  src: reasoned name
struct Flags {
    char unknown000[0x2c];
    uint32_t bits;

    void FUN_140df34b0(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_140df34b0(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_140df34b0

// @f4 0x140df34c0
namespace f4m_140df34c0 {
// An object with 32-bit flags at +0x64.  src: reasoned name
struct Flags {
    char unknown000[0x64];
    uint32_t bits;

    void FUN_140df34c0(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_140df34c0(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_140df34c0

// @f4 0x140df34d0
namespace f4m_140df34d0 {
struct Obj {
    char m_pad[0xfa];
    unsigned char m_value;
};

void FUN_140df34d0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140df34d0

// @f4 0x140df34e0
namespace f4m_140df34e0 {
// The object whose float at 8 is written.
struct ScalarHolder
{
    uint64_t unk00;
    float value;
};

void FUN_140df34e0(ScalarHolder* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140df34e0

// @f4 0x140df34f0
namespace f4m_140df34f0 {
// FUN_140df34f0: sets or clears flag 0x2000 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct Object_140df34f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t unk28;  // 28
    uint16_t flags;  // 2A

    void FUN_140df34f0(bool a_set);
};

void Object_140df34f0::FUN_140df34f0(bool a_set)
{
    if (a_set) {
        flags |= 0x2000;
    } else {
        flags &= ~0x2000;
    }
}
}   // namespace f4m_140df34f0

// @f4 0x140df3510
namespace f4m_140df3510 {
// A flags word with a three-bit field at bit 14.  src: reasoned name
struct Flags
{
    char pad0[8];
    unsigned int m_uiLow : 14;   // bits 0..13
    unsigned int m_uiValue : 3;  // bits 14..16
    unsigned int m_uiHigh : 15;  // bits 17..31
};

// Stores the three-bit field.  src: reasoned name
bool FUN_140df3510(Flags* self, unsigned int aValue)
{
    self->m_uiValue = aValue;
    return true;
}
}   // namespace f4m_140df3510

// @f4 0x140df3530
namespace f4m_140df3530 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    unsigned char unk4c;
};
void FUN_140df3530(UnknownRecord* record, unsigned char value)
{
    record->unk4c = value;
}
}   // namespace f4m_140df3530

// @f4 0x140df3540
namespace f4m_140df3540 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x8;
    } else {
        fields[180] &= ~0x8;
    }
}
}   // namespace f4m_140df3540

// @f4 0x140df3560
namespace f4m_140df3560 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x10;
    } else {
        fields[180] &= ~0x10;
    }
}
}   // namespace f4m_140df3560

// @f4 0x140df3580
namespace f4m_140df3580 {
struct Self140df3580 {
    int f000;
    float value;
};

// src: reasoned - field accessor at offset 0x4
void FUN_140df3580(Self140df3580* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140df3580

// @f4 0x140df3590
namespace f4m_140df3590 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt8Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[2] |= 0x1;
    } else {
        fields[2] &= ~0x1;
    }
}
}   // namespace f4m_140df3590

// @f4 0x140df35a0
namespace f4m_140df35a0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void FUN_140df35a0(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace f4m_140df35a0

// @f4 0x140df35c0
namespace f4m_140df35c0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace f4m_140df35c0

// @f4 0x140df35e0
namespace f4m_140df35e0 {
struct Obj {
    char m_pad[0x98];
    unsigned char m_value;
};

void FUN_140df35e0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140df35e0

// @f4 0x140df35f0
namespace f4m_140df35f0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x8;
    } else {
        fields[272] &= ~0x8;
    }
}
}   // namespace f4m_140df35f0

// @f4 0x140df3610
namespace f4m_140df3610 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask40000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x40000;
    } else {
        fields[180] &= ~0x40000;
    }
}
}   // namespace f4m_140df3610

// @f4 0x140df3630
namespace f4m_140df3630 {
struct Flags_140df3630 {
    char pad[0xc];
    uint32_t flags;
};

bool FUN_140df3630(Flags_140df3630* self, bool value)
{
    self->flags &= ~0x400u;
    self->flags |= (uint32_t)(value & 1) << 10;
    return true;
}
}   // namespace f4m_140df3630

// @f4 0x140df3650
namespace f4m_140df3650 {
struct Object;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
};



void FUN_140df3650(Object* apThis, unsigned int auiArg1)
{
	apThis->uc = apThis->uc & 0xfff3ffff;
	apThis->uc = apThis->uc | (((unsigned int)auiArg1 & 3) << 0x12);
}
}   // namespace f4m_140df3650

// @f4 0x140df3670
namespace f4m_140df3670 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    unsigned char unk40;
};
void FUN_140df3670(UnknownRecord* record, unsigned char value)
{
    record->unk40 = value;
}
}   // namespace f4m_140df3670

// @f4 0x140df3680
namespace f4m_140df3680 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt10Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[16] |= 0x2;
    } else {
        fields[16] &= ~0x2;
    }
}
}   // namespace f4m_140df3680

// @f4 0x140df3690
namespace f4m_140df3690 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask2(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x2;
    } else {
        fields[271] &= ~0x2;
    }
}
}   // namespace f4m_140df3690

// @f4 0x140df36b0
namespace f4m_140df36b0 {
struct Obj {
    char m_pad[0x94];
    unsigned char m_value;
};

void FUN_140df36b0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140df36b0

// @f4 0x140df36c0
namespace f4m_140df36c0 {
struct Obj {
    char m_pad[0xfb];
    unsigned char m_value;
};

void FUN_140df36c0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140df36c0

// @f4 0x140df36d0
namespace f4m_140df36d0 {
// Does nothing (an empty override or callback).
void FUN_140df36d0()
{
}
}   // namespace f4m_140df36d0

// @f4 0x140df36e0
namespace f4m_140df36e0 {
extern "C" float DAT_145ac66f4;

struct Vec4_140df36e0 {
    float x;
    float y;
    float z;
    float w;
};

struct Cls_140df36e0 {
    void** vtable;
};

extern "C" void FUN_140df36e0(Cls_140df36e0* self, Vec4_140df36e0* in)
{
    float s = DAT_145ac66f4;
    Vec4_140df36e0 out;
    out.x = s * in->x;
    out.y = s * in->y;
    out.z = s * in->z;
    out.w = 0.0f;
    void** vt = self->vtable;
    typedef void (*Fn)(Cls_140df36e0*, Vec4_140df36e0*);
    Fn fn = reinterpret_cast<Fn>(vt[0x1d0 / 8]);
    fn(self, &out);
}
}   // namespace f4m_140df36e0

// @f4 0x140df38a0
namespace f4m_140df38a0 {
struct Vec4_140df38a0 {
    float x;
    float y;
    float z;
    float w;
};

extern "C" void FUN_140df38a0(void* self, Vec4_140df38a0* src)
{
    Vec4_140df38a0 tmp;
    tmp.x = src->y;
    tmp.y = src->z;
    tmp.z = src->w;
    tmp.w = src->x;
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, Vec4_140df38a0*)>(vtable[2])(self, &tmp);
}
}   // namespace f4m_140df38a0

// @f4 0x140df3950
namespace f4m_140df3950 {
extern __m128 DAT_145ac67d0;

// Reasoned: passes the scaled vector to the virtual at 0x08.
class FUN_140df3950_Target
{
public:
    virtual void Unk000();
    virtual void Set(const __m128* value); // 0x08

    void FUN_140df3950(const __m128* value);
};

void FUN_140df3950_Target::FUN_140df3950(const __m128* value)
{
    __m128 scaled = _mm_mul_ps(*value, DAT_145ac67d0);
    Set(&scaled);
}
}   // namespace f4m_140df3950

// @f4 0x140df3c00
namespace f4m_140df3c00 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x20;
    } else {
        fields[180] &= ~0x20;
    }
}
}   // namespace f4m_140df3c00

// @f4 0x140df3c20
namespace f4m_140df3c20 {
void FUN_140e23020(char*, uint32_t);
void FUN_140e23000(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140df3c20(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        FUN_140e23000(arg0, 0x100);
        return true;
    }
    FUN_140e23020(arg0, 0x100);
    return true;
}
}   // namespace f4m_140df3c20

// @f4 0x140df3d30
namespace f4m_140df3d30 {
void FUN_140e23020(char*, uint32_t);
void FUN_140e23000(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140df3d30(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        FUN_140e23000(arg0, 0x400);
        return true;
    }
    FUN_140e23020(arg0, 0x400);
    return true;
}
}   // namespace f4m_140df3d30

// @f4 0x140df3f60
namespace f4m_140df3f60 {
class Actor;

// src: RTTI (slot 226 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140df3f60(Actor* object)
{
}
}   // namespace f4m_140df3f60

// @f4 0x140df3f70
namespace f4m_140df3f70 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask100(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x100;
    } else {
        fields[180] &= ~0x100;
    }
}
}   // namespace f4m_140df3f70

// @f4 0x140df3f90
namespace f4m_140df3f90 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask200000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x200000;
    } else {
        fields[180] &= ~0x200000;
    }
}
}   // namespace f4m_140df3f90

// @f4 0x140df3fb0
namespace f4m_140df3fb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_140df3fb0(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_140df3fb0

// @f4 0x140df3fc0
namespace f4m_140df3fc0 {
// An object holding a pair of floats at +0x8/+0xC (its first field is not known here).
struct FloatPairHolder
{
	void* unk00;
	float m_first;   // 08
	float m_second;  // 0C

	void FUN_140df3fc0(float a_first, float a_second);
};

// Sets both floats of the pair.
void FloatPairHolder::FUN_140df3fc0(float a_first, float a_second)
{
	m_first = a_first;
	m_second = a_second;
}
}   // namespace f4m_140df3fc0

// @f4 0x140df3fd0
namespace f4m_140df3fd0 {
struct Object;

struct Object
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
};


void FUN_140df3fd0(Object* apArg1)
{
    apArg1->vf28();
}
}   // namespace f4m_140df3fd0

// @f4 0x140df3fe0
namespace f4m_140df3fe0 {
class Actor;

bool FUN_140df3fe0(const Actor*)
{
    return true;
}
}   // namespace f4m_140df3fe0

// @f4 0x140df3ff0
namespace f4m_140df3ff0 {
// Reasoned: the top bit of the flag byte at 0xe01.
struct FUN_140df3ff0_Object
{
    uint8_t FUN_140df3ff0() const;

    uint8_t unk000[0xe01];
    uint8_t unkLow : 7; // 0xe01
    uint8_t top : 1;    // bit 7
};

uint8_t FUN_140df3ff0_Object::FUN_140df3ff0() const
{
    return top;
}
}   // namespace f4m_140df3ff0
