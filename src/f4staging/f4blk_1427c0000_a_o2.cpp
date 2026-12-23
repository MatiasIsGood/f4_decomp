// src/f4staging/f4blk_1427c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1427ca000
namespace f4m_1427ca000 {
// FUN_1427ca000: sets the float at +0xB4 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca000 {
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
    uint32_t unkB0;  // B0
    float    value;  // B4
};

struct Object_1427ca000 {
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
    Inner_1427ca000* inner;  // 58

    void FUN_1427ca000(float a_value);
};

void Object_1427ca000::FUN_1427ca000(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca000

// @f4 0x1427ca010
namespace f4m_1427ca010 {
uint32_t FUN_1427ca010(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint32_t*>(value2 + 0x48) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x4c) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x50) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x54) = value8;
    return value8;
}
}   // namespace f4m_1427ca010

// @f4 0x1427ca030
namespace f4m_1427ca030 {
// FUN_1427ca030: sets the float at +0x84 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca030 {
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
    uint32_t unk80;  // 80
    float    value;  // 84
};

struct Object_1427ca030 {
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
    Inner_1427ca030* inner;  // 58

    void FUN_1427ca030(float a_value);
};

void Object_1427ca030::FUN_1427ca030(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca030

// @f4 0x1427ca040
namespace f4m_1427ca040 {
struct Arr {
    char m_arr[0x89];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void FUN_141b41ed0(void*);
void FUN_1427ca040(Obj* self) { FUN_141b41ed0(&self->m_p->m_arr[0x88]); }
}   // namespace f4m_1427ca040

// @f4 0x1427ca050
namespace f4m_1427ca050 {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedDwordAt58Offset70(uint32_t* const* fields, uint32_t value) {
    fields[11][28] = value;
}
}   // namespace f4m_1427ca050

// @f4 0x1427ca060
namespace f4m_1427ca060 {
// FUN_1427ca060: sets or clears flag 0x8000 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_1427ca060 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_1427ca060(bool a_set);
};

void Object_1427ca060::FUN_1427ca060(bool a_set)
{
    if (a_set) {
        flags |= 0x8000;
    } else {
        flags &= ~0x8000;
    }
}
}   // namespace f4m_1427ca060

// @f4 0x1427ca080
namespace f4m_1427ca080 {
// FUN_1427ca080: sets the float at +0xB0 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca080 {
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
    float    value;  // B0
};

struct Object_1427ca080 {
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
    Inner_1427ca080* inner;  // 58

    void FUN_1427ca080(float a_value);
};

void Object_1427ca080::FUN_1427ca080(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca080

// @f4 0x1427ca090
namespace f4m_1427ca090 {
struct Arr {
    char m_arr[0xa1];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void FUN_141b41ed0(void*);
void FUN_1427ca090(Obj* self) { FUN_141b41ed0(&self->m_p->m_arr[0xa0]); }
}   // namespace f4m_1427ca090

// @f4 0x1427ca0a0
namespace f4m_1427ca0a0 {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedByteAt58OffsetB6(uint8_t* const* fields, uint8_t value) {
    fields[11][182] = value;
}
}   // namespace f4m_1427ca0a0

// @f4 0x1427ca0b0
namespace f4m_1427ca0b0 {
struct Arr {
    char m_arr[0x99];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void FUN_141b41ed0(void*);
void FUN_1427ca0b0(Obj* self) { FUN_141b41ed0(&self->m_p->m_arr[0x98]); }
}   // namespace f4m_1427ca0b0

// @f4 0x1427ca0c0
namespace f4m_1427ca0c0 {
uint32_t FUN_1427ca0c0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint32_t*>(value2 + 0x38) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x3c) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x40) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x44) = value8;
    return value8;
}
}   // namespace f4m_1427ca0c0

// @f4 0x1427ca0e0
namespace f4m_1427ca0e0 {
// FUN_1427ca0e0: sets the float at +0x90 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca0e0 {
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
    float    value;  // 90
};

struct Object_1427ca0e0 {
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
    Inner_1427ca0e0* inner;  // 58

    void FUN_1427ca0e0(float a_value);
};

void Object_1427ca0e0::FUN_1427ca0e0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca0e0

// @f4 0x1427ca0f0
namespace f4m_1427ca0f0 {
struct Arr {
    char m_arr[0x91];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void FUN_141b41ed0(void*);
void FUN_1427ca0f0(Obj* self) { FUN_141b41ed0(&self->m_p->m_arr[0x90]); }
}   // namespace f4m_1427ca0f0

// @f4 0x1427ca100
namespace f4m_1427ca100 {
struct Object;
struct Type1_58;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
};

struct Type1_58
{
	char pad00[0xb5];
	unsigned char ub5;
};



void FUN_1427ca100(Object* apThis, float afArg1)
{
	Type1_58* v0 = apThis->p58;
	apThis->p58->ub5 = (unsigned char)((__int64)(afArg1 * 255.0f));
}
}   // namespace f4m_1427ca100

// @f4 0x1427ca120
namespace f4m_1427ca120 {
struct Object_1427ca120 {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Sets or clears bit 48 of the flags at +0x108.
void FUN_1427ca120(Object_1427ca120* object, bool set)
{
    if (set) {
        object->flags |= 0x1000000000000ull;
    } else {
        object->flags &= ~0x1000000000000ull;
    }
}
}   // namespace f4m_1427ca120

// @f4 0x1427ca150
namespace f4m_1427ca150 {
void FUN_141b41ed0(void *adjusted);

void FUN_1427ca150(void *object) {
  char *nested = static_cast<char *>(
      *reinterpret_cast<void **>(static_cast<char *>(object) + 0x58));
  FUN_141b41ed0(nested + 0xa8);
}
}   // namespace f4m_1427ca150

// @f4 0x1427ca1a0
namespace f4m_1427ca1a0 {
// FUN_1427ca1a0: sets the float at +0xB0 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca1a0 {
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
    float    value;  // B0
};

struct Object_1427ca1a0 {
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
    Inner_1427ca1a0* inner;  // 58

    void FUN_1427ca1a0(float a_value);
};

void Object_1427ca1a0::FUN_1427ca1a0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca1a0

// @f4 0x1427ca1b0
namespace f4m_1427ca1b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

void FUN_141b41ed0(void*);

void FUN_1427ca1b0(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->mc0);
}
}   // namespace f4m_1427ca1b0

// @f4 0x1427ca1c0
namespace f4m_1427ca1c0 {
// FUN_1427ca1c0: sets the float at +0x88 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca1c0 {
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
    float    value;  // 88
};

struct Object_1427ca1c0 {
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
    Inner_1427ca1c0* inner;  // 58

    void FUN_1427ca1c0(float a_value);
};

void Object_1427ca1c0::FUN_1427ca1c0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca1c0

// @f4 0x1427ca1d0
namespace f4m_1427ca1d0 {
// FUN_1427ca1d0: sets the float at +0x80 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca1d0 {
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
    float    value;  // 80
};

struct Object_1427ca1d0 {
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
    Inner_1427ca1d0* inner;  // 58

    void FUN_1427ca1d0(float a_value);
};

void Object_1427ca1d0::FUN_1427ca1d0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca1d0

// @f4 0x1427ca1e0
namespace f4m_1427ca1e0 {
struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct DestStruct
{
    uint8_t unk00[0x58];
    void* target;
};

struct TargetStruct
{
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" void FUN_1427ca1e0(DestStruct* dest, SourceStruct* src)
{
    TargetStruct* target = *(TargetStruct**)((uint8_t*)dest + 0x58);

    target->unk38 = src->unk00;
    target->unk3c = src->unk04;
    target->unk40 = src->unk08;
}
}   // namespace f4m_1427ca1e0

// @f4 0x1427ca200
namespace f4m_1427ca200 {
struct Settings {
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
    uint32_t unk88;
    float value;
};

struct Owner {
    void FUN_1427ca200(float value);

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
    Settings* settings;
};

// Stores the value in the owner's settings at 0x8C.
void Owner::FUN_1427ca200(float value)
{
    settings->value = value;
}
}   // namespace f4m_1427ca200

// @f4 0x1427ca210
namespace f4m_1427ca210 {
// FUN_1427ca210: sets the float at +0xAC of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca210 {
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
    uint32_t unkA8;  // A8
    float    value;  // AC
};

struct Object_1427ca210 {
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
    Inner_1427ca210* inner;  // 58

    void FUN_1427ca210(float a_value);
};

void Object_1427ca210::FUN_1427ca210(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca210

// @f4 0x1427ca220
namespace f4m_1427ca220 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void FUN_141b41ed0(void*);

void FUN_1427ca220(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->me8);
}
}   // namespace f4m_1427ca220

// @f4 0x1427ca230
namespace f4m_1427ca230 {
class RefObject_1427ca230 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Data_1427ca230 {
    char pad00[0x78];
    RefObject_1427ca230* object;  // 78
};
struct Owner_1427ca230 {
    char pad00[0x58];
    Data_1427ca230* data;  // 58
};

// Sets the reference-counted object at +0x78 of the data.
void FUN_1427ca230(Owner_1427ca230* owner, RefObject_1427ca230* object)
{
    Data_1427ca230* data = owner->data;
    RefObject_1427ca230* old = data->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        data->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1427ca230

// @f4 0x1427ca260
namespace f4m_1427ca260 {
// An object with 16-bit flags at +0x28.
struct Flags_1427ca260
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* unk10;             // 10
	void* unk18;             // 18
	void* unk20;             // 20
	unsigned short m_flags;  // 28

	void FUN_1427ca260();
};

// Sets flag 0x4000.
void Flags_1427ca260::FUN_1427ca260()
{
	m_flags |= 0x4000;
}
}   // namespace f4m_1427ca260

// @f4 0x1427ca2d0
namespace f4m_1427ca2d0 {
struct Target_1427ca2d0
{
    char pad[0xd5];
    uint8_t flag;            // 0xd5
};

struct Obj_1427ca2d0
{
    char pad[0x58];
    Target_1427ca2d0* target;   // 0x58

    void FUN_1427ca2d0(uint8_t value);
};

void Obj_1427ca2d0::FUN_1427ca2d0(uint8_t value)
{
    if (value == 1)
        target->flag = value;
}
}   // namespace f4m_1427ca2d0

// @f4 0x1427ca350
namespace f4m_1427ca350 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_1427ca350
{
    explicit ScopedMemoryContext_1427ca350(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1427ca350() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Property_1427ca350;

Property_1427ca350* FUN_1427caac0(void* memory) throw();
void FUN_1427bb730(Property_1427ca350* self, Property_1427ca350* copy, void* arg) throw();

Property_1427ca350* FUN_1427ca350(Property_1427ca350* self, void* arg)
{
    ScopedMemoryContext_1427ca350 scope(0x1c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x88, 0, false);
    Property_1427ca350* copy = memory ? FUN_1427caac0(memory) : 0;
    {
        ScopedMemoryContext_1427ca350 inner(0x1c);
        FUN_1427bb730(self, copy, arg);
    }
    return copy;
}
}   // namespace f4m_1427ca350

// @f4 0x1427ca420
namespace f4m_1427ca420 {
struct SceneObject;
struct CloneContext;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1427bb730(const SceneObject* source, SceneObject* destination, CloneContext* context);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_1427ca420(const SceneObject* source, SceneObject* destination, CloneContext* context)
{
    AllocationContextScope scope;
    scope.Enter(0x1c);
    FUN_1427bb730(source, destination, context);
    scope.Leave();
}
}   // namespace f4m_1427ca420

// @f4 0x1427ca470
namespace f4m_1427ca470 {
struct Object_1427ca470;

struct Object2_1427ca470 {
    void* unk00;                     
};

struct Object3_1427ca470 {
    float red;                       
    float green;                     
    float blue;                      
    float alpha;                     
};

struct StreamReader_1427ca470 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* dst, uint32_t size);
    uint64_t position;               
};

struct Object4_1427ca470 {
    uint8_t unk00[8];                
    uint32_t version;                
    uint8_t unk0c[0x38c];            
    StreamReader_1427ca470* reader;  

    void Read(void* dst, uint32_t size) {
        StreamReader_1427ca470* streamReader = reader;
        uint64_t count = streamReader->unk28(dst, size);
        streamReader->position += count;
    }
};

struct Material_1427ca470 {
    uint8_t unk00[0x38];             
    uint8_t unk38[0x10];             
    Object3_1427ca470 color;        
    uint8_t unk58[0x28];             
    uint32_t unk80;                  
    uint32_t unk84;                  
    Object2_1427ca470 unk88;   
    Object2_1427ca470 unk90;   
    Object2_1427ca470 unk98;   
    Object2_1427ca470 unkA0;   
    Object2_1427ca470 unkA8;   
    float unkB0;                     
    uint8_t unkB4;                   
    uint8_t unkB5;                   
    uint8_t unkB6;                   
};

struct Property_1427ca470 {
    uint8_t unk00[0x58];             
    Material_1427ca470* material;    
};

extern "C" {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern Object2_1427ca470 DAT_1458d4170;
extern int DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint64_t DAT_142b57d10;

Object_1427ca470* FUN_141b0e470(uint64_t* manager);
void FUN_141b0f450(uint64_t* manager, int* state);
void* FUN_141b13f70(Object_1427ca470* heap, uint64_t size, uint64_t alignment);
Material_1427ca470* FUN_142884610(void* memory);
void FUN_1427bc560(Property_1427ca470* property, void* material, bool flag);
void FUN_1427bb860(Property_1427ca470* property, Object4_1427ca470* stream, Material_1427ca470* material);
void FUN_141bb9b80(Object4_1427ca470* stream, Object2_1427ca470* str);
void FUN_141ba9bc0(Object3_1427ca470* color, Object4_1427ca470* stream);
Object2_1427ca470& FUN_141b41ed0(Object2_1427ca470* dest, const Object2_1427ca470& src);
void FUN_141b41d40(Object2_1427ca470* self, const char* text);
void FUN_142936bcc(void* target);
}

static inline void EnsureEmptyString_1427ca470()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
}

void FUN_1427ca470(Property_1427ca470* property, Object4_1427ca470& stream)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Object_1427ca470* heap = FUN_141b0e470(&DAT_1438cc980);
    void* memory = FUN_141b13f70(heap, 0xb8, 8);
    Material_1427ca470* material = memory ? FUN_142884610(memory) : 0;

    FUN_1427bc560(property, 0, false);
    property->material = material;
    FUN_1427bb860(property, &stream, material);

    FUN_141bb9b80(&stream, &material->unk88);

    uint32_t colorBits;
    stream.Read(&colorBits, 4);
    material->unkB4 = static_cast<uint8_t>(colorBits);
    uint8_t green = static_cast<uint8_t>(colorBits >> 8);
    if (green != 0)
        material->unkB5 = green;
    material->unkB6 = static_cast<uint8_t>(colorBits >> 16);

    stream.Read(&material->unk38, 0x10);
    FUN_141ba9bc0(&material->color, &stream);

    stream.Read(&material->unk84, 4);
    stream.Read(&material->unk80, 4);
    FUN_141bb9b80(&stream, &material->unk90);

    if (stream.version >= 0x6c)
    {
        FUN_141bb9b80(&stream, &material->unk98);
        FUN_141bb9b80(&stream, &material->unkA8);
    }
    else
    {
        EnsureEmptyString_1427ca470();
        FUN_141b41ed0(&material->unk98, DAT_1458d4170);
        EnsureEmptyString_1427ca470();
        FUN_141b41ed0(&material->unkA8, DAT_1458d4170);
    }

    if (stream.version >= 0x6e)
    {
        FUN_141bb9b80(&stream, &material->unkA0);
        stream.Read(&material->unkB0, 4);
    }
    else
    {
        EnsureEmptyString_1427ca470();
        FUN_141b41ed0(&material->unkA0, DAT_1458d4170);
        material->unkB0 = 1.0f;
    }
}
}   // namespace f4m_1427ca470

// @f4 0x1427ca730
namespace f4m_1427ca730 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// Brings the memory manager up and returns blocks to its scrap heap.
// src: reasoned name
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);
extern "C" void FUN_141b14580(void* heap, void* block);

// Refreshes the property, rebuilds its render material and configures the new
// material.  src: reasoned name
extern "C" void FUN_1427bb7c0(void* self);
extern "C" void FUN_1427bc560(void* self, void* material, bool flag);
extern "C" int FUN_141b42170(void* value);
extern "C" void FUN_142884cc0(void* material, bool flag);

class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves the material blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
typedef class
{
public:
    ScrapHeap* GetThreadScrapHeap();
} MemoryManager;

struct Material;

// The property that owns the render material.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0x10];
    void* m_pValue;        // 0x10
    uint8_t m_auGap18[0x40];
    Material* m_pMaterial; // 0x58
};

// The render state the caller passes in.  src: reasoned name
struct RenderState
{
    uint8_t m_auGap000[0x3d6];
    uint8_t m_uiFlags;     // 0x3d6
};

struct Material
{
    virtual ~Material();
};

// src: reasoned name — rebuilds the property's material and sets it up.
void FUN_1427ca730(Owner* self, RenderState* state)
{
    FUN_1427bb7c0(self);

    Material* material = self->m_pMaterial;
    self->m_pMaterial = NULL;
    FUN_1427bc560(self, material, false);

    if (material != NULL)
    {
        material->~Material();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(((MemoryManager*)DAT_1438cc980)->GetThreadScrapHeap(), material);
    }

    Material* created = self->m_pMaterial;
    if (created != NULL)
    {
        bool alternate = (state->m_uiFlags & 1) != 0;
        FUN_142884cc0(created, (FUN_141b42170(&self->m_pValue) == 0) & alternate);
    }
}
}   // namespace f4m_1427ca730

// @f4 0x1427ca800
namespace f4m_1427ca800 {
void FUN_1427bb7d0();

void FUN_1427ca800(void)
{
    FUN_1427bb7d0();
    return;
}
}   // namespace f4m_1427ca800

// @f4 0x1427ca810
namespace f4m_1427ca810 {
struct Object_1427ca810
{
    const char* text;                    
};

struct Color_1427ca810
{
    float red;                           
    float green;                         
    float blue;                          
};

struct Writer_1427ca810
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual uint64_t unk30(const void* data, uint32_t size) = 0;

    uint64_t position;                   
};

struct Stream_1427ca810
{
    uint8_t unk00[0x3a0];                
    Writer_1427ca810* writer;            
};

struct EffectData_1427ca810
{
    uint8_t unk00[0x38];                 
    uint8_t unk38[0x10];                 
    Color_1427ca810 unk48;               
    uint8_t unk54[0x2c];                 
    float unk80;                         
    float unk84;                         
    Object_1427ca810 unk88;         
    Object_1427ca810 unk90;         
    Object_1427ca810 unk98;         
    Object_1427ca810 unkA0;         
    Object_1427ca810 unkA8;         
    uint32_t unkB0;                      
    uint8_t unkB4;                       
    uint8_t unkB5;                       
    uint8_t unkB6;                       
};

struct EffectShader_1427ca810
{
    uint8_t unk00[0x58];                 
    EffectData_1427ca810* data;          
};

void FUN_1427bb7e0(EffectShader_1427ca810* self, Stream_1427ca810* stream);
const char* FUN_141b41fe0(const Object_1427ca810* text);
void FUN_141bb99c0(Stream_1427ca810* stream, const char* text);
void FUN_141ba9c70(Color_1427ca810* color, Stream_1427ca810* stream);

static inline void SaveString_1427ca810(Object_1427ca810* text, Stream_1427ca810* stream)
{
    FUN_141bb99c0(stream, FUN_141b41fe0(text));
}

static inline void WriteRaw_1427ca810(Writer_1427ca810* writer, void* data, uint32_t size)
{
    writer->position += writer->unk30(data, size);
}

static inline void WriteFloat_1427ca810(Writer_1427ca810* writer, float value)
{
    WriteRaw_1427ca810(writer, &value, 4);
}

void FUN_1427ca810(EffectShader_1427ca810* self, Stream_1427ca810* stream)
{
    FUN_1427bb7e0(self, stream);

    EffectData_1427ca810* data = self->data;
    SaveString_1427ca810(&data->unk88, stream);

    EffectData_1427ca810* packedData = self->data;
    uint32_t color = ((packedData->unkB5 | uint32_t(packedData->unkB6) << 8) << 8) | packedData->unkB4;
    WriteRaw_1427ca810(stream->writer, &color, 4);

    WriteRaw_1427ca810(stream->writer, &self->data->unk38, 0x10);

    FUN_141ba9c70(&self->data->unk48, stream);

    WriteFloat_1427ca810(stream->writer, self->data->unk84);
    WriteFloat_1427ca810(stream->writer, self->data->unk80);

    SaveString_1427ca810(&self->data->unk90, stream);
    SaveString_1427ca810(&self->data->unk98, stream);
    SaveString_1427ca810(&self->data->unkA8, stream);
    SaveString_1427ca810(&self->data->unkA0, stream);

    WriteRaw_1427ca810(stream->writer, &self->data->unkB0, 4);
}
}   // namespace f4m_1427ca810

// @f4 0x1427ca9d0
namespace f4m_1427ca9d0 {
void FUN_1427bb850();

void FUN_1427ca9d0(void)
{
    FUN_1427bb850();
    return;
}
}   // namespace f4m_1427ca9d0

// @f4 0x1427ca9e0
namespace f4m_1427ca9e0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_1427caac0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_1427ca9e0 {
    uint32_t prev;

    AutoTag_1427ca9e0(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_1427ca9e0()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_1427ca9e0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0x88-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_1427ca9e0()
{
    AutoTag_1427ca9e0 guard(0x3b);
    void* obj = FUN_141b0efd0(GetMemMgr_1427ca9e0(), 0x88, 0, false);
    if (obj) {
        return FUN_1427caac0(obj);
    }
    return 0;
}
}   // namespace f4m_1427ca9e0

// @f4 0x1427caa70
namespace f4m_1427caa70 {
struct BSEffectShaderProperty;
struct NiStream;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1427bb940(BSEffectShaderProperty* property, NiStream* stream) throw();

void FUN_1427caa70(BSEffectShaderProperty* property, NiStream* stream) {
    const unsigned int kShaderPropertyContext = 0x1C;
    const unsigned int previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = kShaderPropertyContext;
    FUN_1427bb940(property, stream);
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_1427caa70

// @f4 0x1427caac0
namespace f4m_1427caac0 {
extern "C" void FUN_1427bb950(void* self);
extern "C" void FUN_1427bc560(void* self, void* arg, uint32_t flags);
extern "C" void FUN_1427bc3e0(void* self, int index, bool flag);
extern "C" void* DAT_1430857c8;
extern "C" void* DAT_146732ca0;

struct BSEffectShaderProperty_1427caac0 {
    void* vtable;
    uint8_t unk08[0x68];
    void* unk70;
    void* unk78;
};

extern "C" BSEffectShaderProperty_1427caac0* FUN_1427caac0(BSEffectShaderProperty_1427caac0* self)
{
    FUN_1427bb950(self);
    self->vtable = &DAT_1430857c8;
    self->unk70 = nullptr;
    self->unk78 = nullptr;
    FUN_1427bc560(self, DAT_146732ca0, 0);
    FUN_1427bc3e0(self, 0x1f, true);
    FUN_1427bc3e0(self, 0x20, true);
    return self;
}
}   // namespace f4m_1427caac0

// @f4 0x1427cab50
namespace f4m_1427cab50 {
class BSEffectShaderProperty;

int FUN_1427cab50(const BSEffectShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427cab50

// @f4 0x1427cab60
namespace f4m_1427cab60 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    void restore() const { DAT_146a8c9c0 = previous; }
};

struct Texture;
struct TextureMethods {
    void* destructor;
    void (*deleteThis)(Texture*);
};
struct Texture {
    TextureMethods* methods;
    long references;
};

struct TextureRef {
    Texture* value;

    void operator=(const TextureRef& other) {
        Texture* previous = value;
        Texture* replacement = other.value;
        if (previous != replacement) {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            value = replacement;
            if (previous) {
                long remaining = _InterlockedDecrement(&previous->references);
                if (remaining == 0)
                    previous->methods->deleteThis(previous);
            }
        }
    }
};

extern TextureRef DAT_146542000, DAT_146541fa8, DAT_146541fc8, DAT_146541ff8, DAT_146541fb0;
struct TextureName { const char* text; };
extern unsigned FUN_141b42170(const TextureName*);

struct EffectMaterial {
    char surfaceParameters[0x58];
    TextureRef textures[6];
    TextureName names[5];
    char textureSettings[5];
    unsigned char lightingInfluence;
};

struct SceneObject;
struct SceneMethods {
    void* baseMethods[6];
    void* (*asFadeNode)(SceneObject*);
    void* objectMethods[10];
    void* (*asParticlesGeometry)(SceneObject*);
};
struct SceneObject {
    SceneMethods* methods;
    char objectData[0x20];
    SceneObject* parent;
    char transform[0xd8];
    uint64_t flags;
    bool isFadeBoundary() const { return ((flags >> 14) & 1) != 0; }
};

struct Geometry : SceneObject {
    char geometryData[0x40];
    uint64_t geometryFlags;
    unsigned attributeOffset(unsigned index) const {
        return static_cast<unsigned>((geometryFlags >> (4 * index + 2)) & 0x3c);
    }
};

struct BSEffectShaderProperty {
    char propertyData[0x30];
    uint64_t flags;
    char renderData[0x20];
    EffectMaterial* material;
};
extern void FUN_1427bc3e0(BSEffectShaderProperty*, unsigned, bool);

bool FUN_1427cab60(BSEffectShaderProperty* property, Geometry* geometry) {
    MemoryContext context(28);
    // The vertex-color attribute is present when its offset is nonzero.
    FUN_1427bc3e0(property, 37, geometry->attributeOffset(5) != 0);
    if ((property->flags & (uint64_t(1) << 62)) > 0 &&
        !(property->material->lightingInfluence * (1.0f / 255.0f) > 0.0f))
        FUN_1427bc3e0(property, 62, false);

    for (SceneObject* node = geometry; node->parent; node = node->parent) {
        if (node->isFadeBoundary() && node->methods->asFadeNode(node))
            break;
    }
    if ((property->flags & 128) > 0 && geometry->methods->asParticlesGeometry(geometry))
        FUN_1427bc3e0(property, 7, false);

    if (FUN_141b42170(&property->material->names[0]) && !property->material->textures[0].value)
        property->material->textures[0] = DAT_146542000;
    if (FUN_141b42170(&property->material->names[1]) && !property->material->textures[1].value)
        property->material->textures[1] = DAT_146541fa8;
    if (FUN_141b42170(&property->material->names[2]) && !property->material->textures[2].value)
        property->material->textures[2] = DAT_146541fc8;
    if (FUN_141b42170(&property->material->names[4]) && !property->material->textures[4].value)
        property->material->textures[4] = DAT_146541ff8;
    if (FUN_141b42170(&property->material->names[3]) && !property->material->textures[3].value)
        property->material->textures[3] = DAT_146541fb0;
    context.restore();
    return true;
}
}   // namespace f4m_1427cab60
