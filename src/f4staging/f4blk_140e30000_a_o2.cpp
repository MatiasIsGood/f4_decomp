// src/f4staging/f4blk_140e30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140e3a0f0
namespace f4m_140e3a0f0 {
extern "C" void FUN_141b42740(void* self, void* name);
extern "C" void FUN_142936bcc(void* self);
extern "C" uint32_t DAT_1458d0688;
extern "C" char DAT_1458d0680;
extern "C" char DAT_142c4bb83;
extern "C" char DAT_142b543f0;

struct Cls_140e3a0f0 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void* FUN_140e3a0f0(Cls_140e3a0f0* self)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr) {
        return p + 0x2E0;
    }
    if ((DAT_1458d0688 & 1U) == 0) {
        DAT_1458d0688 |= 1U;
        FUN_141b42740(&DAT_1458d0680, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b543f0);
    }
    return &DAT_1458d0680;
}
}   // namespace f4m_140e3a0f0

// @f4 0x140e3a170
namespace f4m_140e3a170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x2e0];
    unsigned char m2e0; // +0x2e0
};

extern int DAT_1458d0688;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0680[];
void* FUN_141b42740(void*, void*);
void FUN_141b42850(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b543f0();

void FUN_140e3a170(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        if ((DAT_1458d0688 & 1) == 0)
        {
            DAT_1458d0688 = DAT_1458d0688 | 1;
            FUN_141b42740(DAT_1458d0680, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b543f0);
        }
        FUN_141b42850(&apArg1->m10->m2e0, DAT_1458d0680);
        return;
    }
}
}   // namespace f4m_140e3a170

// @f4 0x140e3a380
namespace f4m_140e3a380 {
// FUN_140e3a380: sets the float at +0x2D8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3a380 {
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
    float    value;  // 2D8
};

struct Object_140e3a380 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3a380* inner;  // 10

    void FUN_140e3a380(float a_value);
};

void Object_140e3a380::FUN_140e3a380(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3a380

// @f4 0x140e3a3a0
namespace f4m_140e3a3a0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_140e3a3a0(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;

  value1 = *(int64_t *)(argument1 + 0x10);
  if ((value1 == 0) || (value2 = *(int64_t *)(value1 + 0x2d0), value2 == 0)) {
    return;
  }
  do {
  } while (*(int64_t *)(value2 + 0x28) != argument2);
  *(uint64_t *)(value1 + 0x2d0) = *(uint64_t *)(value2 + 0x30);
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value2), (uint64_t)(0));
  return;
}
}   // namespace f4m_140e3a3a0

// @f4 0x140e3a420
namespace f4m_140e3a420 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x254.  src: reasoned name
struct Part {
    char unknown000[0x254];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float FUN_140e3a420() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e3a420() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e3a420

// @f4 0x140e3a450
namespace f4m_140e3a450 {
// The object whose field is written; the written float lives at offset 0x254.
struct TargetObject {
    char pad00[0x254];
    float value;
};

// The receiver: holds the target pointer at offset 0x10.
struct Container {
    char pad00[0x10];
    TargetObject* target;
};

void FUN_140e3a450(Container* self, float value) {
    TargetObject* target = self->target;
    if (target)
        target->value = value;
}
}   // namespace f4m_140e3a450

// @f4 0x140e3a470
namespace f4m_140e3a470 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset17C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[95];
    }
    return 0.0f;
}
}   // namespace f4m_140e3a470

// @f4 0x140e3a490
namespace f4m_140e3a490 {
// FUN_140e3a490: sets the float at +0x17C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3a490 {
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
    uint32_t unk178;  // 178
    float    value;  // 17C
};

struct Object_140e3a490 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3a490* inner;  // 10

    void FUN_140e3a490(float a_value);
};

void Object_140e3a490::FUN_140e3a490(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3a490

// @f4 0x140e3a4b0
namespace f4m_140e3a4b0 {
extern "C" {
    extern uint32_t DAT_1438cce04;
}

struct FUN_140e3a4b0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_140e3a4b0(FUN_140e3a4b0_Struct* self)
{
    uint64_t rdx = self->unk10;

    if (rdx != 0)
    {
        uint32_t val = DAT_1438cce04;
        uint32_t* target = (uint32_t*)rdx;
        target[0x270 / 4] = val;
    }
}
}   // namespace f4m_140e3a4b0

// @f4 0x140e3a690
namespace f4m_140e3a690 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_140ca0a90(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140e3a690(int64_t argument1)

{
  int64_t value1;
  
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x438);
    if (value1 != 0) {
      FUN_140ca0a90((uint64_t)(value1));
      if (DAT_1438cce00 != 2) {
        FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
      }
      FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    }
    *(uint64_t *)(*(int64_t *)(argument1 + 0x10) + 0x438) = 0;
    *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0x440) = 0;
    *(uint8_t *)(*(int64_t *)(argument1 + 0x10) + 0x579) = 0;
    *(uint8_t *)(*(int64_t *)(argument1 + 0x10) + 0x570) = 0;
    *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0x548) = 0xbf800000;
    *(uint16_t *)(*(int64_t *)(argument1 + 0x10) + 0x54c) = 0;
  }
  return;
}
}   // namespace f4m_140e3a690

// @f4 0x140e3a750
namespace f4m_140e3a750 {
extern "C" void* DAT_145aa4388;
extern "C" void FUN_140e3a7d0(void* self, void* a, uint32_t b, uint32_t c, void* d, void* e);

struct Cls_140e3a750 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void FUN_140e3a750(Cls_140e3a750* self, void* arg)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr && arg != nullptr && p[0x58a] == 0) {
        void* v = DAT_145aa4388;
        FUN_140e3a7d0(self, arg, 3, 0x20, nullptr, v);
        self->ptr10[0x58a] = 1;
    }
}
}   // namespace f4m_140e3a750

// @f4 0x140e3a7b0
namespace f4m_140e3a7b0 {
// The part's setting at +0x58a.  src: reasoned name
struct Part {
    char unknown000[0x58a];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e3a7b0();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_140e3a7b0()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e3a7b0

// @f4 0x140e3a9c0
namespace f4m_140e3a9c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10;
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
    virtual unsigned char vf78();
};

struct Object3
{
    uint8_t pad0[0x308];
    unsigned char m308;
    uint8_t pad309[0xf];
    unsigned int m318;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    int m0;
    int m4;
    void* m8;
    void* m10;
};

extern void* DAT_145aa4388;
void FUN_140003110(void*);
void* FUN_140e2aaa0(Object*, void*, void*, void*, unsigned char, unsigned char, unsigned char, unsigned char);
void* FUN_140e3a4d0(Object*, void*, int, int, void*, __int64, unsigned char, unsigned char, unsigned char, unsigned char);
void* FUN_140e6d840(Object4*, int, int);

void FUN_140e3a9c0(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 != 0)
    {
        unsigned char result = apArg2->vf78();
        if (result == 0 && apArg1->m10->m318 > 0)
        {
            Object4* sub = (Object4*)&apArg1->m10->m308;
            Object6* value3 = sub->m0->m0;
            FUN_140e6d840(sub, 0, 0 + 1);
            if (value3 != 0)
            {
                if (value3->m8 != 0)
                {
                    FUN_140e2aaa0(apArg1, apArg2, value3->m8, value3->m10, 0, 0, 0, 0);
                }
                else
                {
                    FUN_140e3a4d0(apArg1, apArg2, value3->m0, value3->m4, DAT_145aa4388, 0, 0, 0, 0, 0);
                }
            }
            FUN_140003110(value3);
            return;
        }
        FUN_140e2aaa0(apArg1, apArg2, 0, 0, 0, 0, 0, 0);
    }
}
}   // namespace f4m_140e3a9c0

// @f4 0x140e3aaf0
namespace f4m_140e3aaf0 {
extern "C" {
    extern void FUN_140e65f50(void* rcx, uint8_t dl);
}

struct FUN_140e3aaf0_Object
{
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void FUN_140e3aaf0(FUN_140e3aaf0_Object* rcx)
{
    void* ptr = rcx->unk10;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x308;
        FUN_140e65f50(adjusted_ptr, 1);
    }
}
}   // namespace f4m_140e3aaf0

// @f4 0x140e3ab10
namespace f4m_140e3ab10 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt10Offset318(const uint32_t* const* fields) {
    const uint32_t* values = fields[2];
    if (values && values[198]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3ab10

// @f4 0x140e3ab30
namespace f4m_140e3ab30 {
extern "C" void FUN_140e3a690(void* self);

// src: reasoned name
struct Object
{
    uint8_t m_auGap000[0x20];
    void*   m_pField20;   // 0x20
};

// src: reasoned name
struct Node
{
    uint8_t m_auGap000[0x438];
    Object* m_pField438;  // 0x438
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x10];
    Node*   m_pField10;   // 0x10
};

// src: reasoned name
Object* FUN_140e3ab30(Self* self)
{
    Node* node = self->m_pField10;
    if (!node)
        return NULL;

    Object* object = node->m_pField438;
    if (!object || object->m_pField20)
        return object;

    FUN_140e3a690(self);
    return NULL;
}
}   // namespace f4m_140e3ab30

// @f4 0x140e3ab70
namespace f4m_140e3ab70 {
struct FUN_140e3ab70_Input
{
    uint8_t unk00[0x10];
    void* ptr_rax;
};

struct FUN_140e3ab70_SubTarget
{
    uint8_t unk00[0x438];
    void* ptr_rax_final;
};

extern "C" void FUN_140e3ab70(FUN_140e3ab70_Input* self)
{
    void* rax_val = self->ptr_rax;
    if (rax_val != nullptr)
    {
        FUN_140e3ab70_SubTarget* sub_target = (FUN_140e3ab70_SubTarget*)rax_val;
        void* rax_final = sub_target->ptr_rax_final;
        if (rax_final != nullptr)
        {
            uint8_t* target = (uint8_t*)rax_final;
            target[0x3c] = 1;
        }
    }
}
}   // namespace f4m_140e3ab70

// @f4 0x140e3aba0
namespace f4m_140e3aba0 {
struct SubData
{
    uint8_t unk00[0x3c];
    uint8_t flag;
};

struct IntermediateData
{
    uint8_t unk00[0x438];
    SubData* subData;
};

struct TargetStruct
{
    uint8_t unk00[0x10];
    IntermediateData* intermediate;
};

extern "C" uint8_t FUN_140e3aba0(TargetStruct* self)
{
    if (self->intermediate != nullptr)
    {
        if (self->intermediate->subData != nullptr)
        {
            return self->intermediate->subData->flag;
        }
    }

    return 0;
}
}   // namespace f4m_140e3aba0

// @f4 0x140e3abd0
namespace f4m_140e3abd0 {
struct PathingRefCounted {
  virtual ~PathingRefCounted() throw();
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() {
    if (_InterlockedDecrement(&uiRefCount) == 0)
      delete this;
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer(T *p = 0) throw() : ptr(p) {
    if (p)
      p->Inc();
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old)
      old->Dec();
  }
  __forceinline void Set(T *p) throw() {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  __forceinline void Assign(const BSTSmartPointer &other) throw() {
    T *old = ptr;
    T *p = other.ptr;
    if (p != old) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  T *operator->() const { return ptr; }
};
struct IMovementParameters : PathingRefCounted {};
class BSPathingAvoidNodeArray;
extern void FUN_1406d84d0(BSPathingAvoidNodeArray *) throw();
class BSPathingAvoidNodeArray {
public:
  char nodes[24];
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() { FUN_1406d84d0(this); }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void ClearAlternateTangent() { uiClientData &= ~2; }
  void MarkStartTangent() { uiClientData |= 1; }
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
struct BSPathingStart {
  BSPathingLocation Location;
  float fHeading;
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char data = Location.uiClientData;
    Location = loc;
    Location.uiClientData = data;
  }
  void SetHeading(float angle) {
    fHeading = angle;
    Location.ClearAlternateTangent();
    Location.MarkStartTangent();
  }
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
  void SetPointToFace(const NiPoint3 &, float) throw();
};
struct BSPathingRequest : PathingRefCounted {
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSTSmartPointer<BSPathingAvoidNodeArray> spAvoidNodes;
  char restrictionsAndSearch[0xd8 - 0xa0];
  unsigned actorFlags;
  unsigned char traversalFlags;
  char actorAvoidance[0x100 - 0xdd];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderAndIdle[0x140 - 0x108];
};
extern void *FUN_1400030d0(size_t) throw();
class PathingRequestFlee : public BSPathingRequest {
public:
  static void *operator new(size_t n) throw() { return FUN_1400030d0(n); }
  PathingRequestFlee() throw();
  float fFleeDistance;
};
class Actor;
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *) throw();
};
extern Pathing *DAT_1458cd038;
extern unsigned __int64 DAT_145b5b6d8;
class TESPackage : public TESForm {
public:
  unsigned packFlags;
  unsigned char packageType;
  char packageData[0xc8 - 0x25];
};
class SpectatorPackage : public TESPackage {
public:
  unsigned __int64 iLastPathRequestTime;
  bool IsComplete() const throw();
  void Update(Actor *) throw();
  bool IsActorWithinThreatArea(Actor &) const throw();
  void LookAtCombatants(Actor *, bool) throw();
  void MakeCombatComment(Actor *, bool) throw();
  float GetEventRadius() const throw();
  BSPathingAvoidNodeArray *CreateAvoidNodeArray() const throw();
  NiPoint3 GetEventCenter() const throw();
};
struct ActorState {
  void *state;
  unsigned flags[2];
};
struct TESRace : TESForm {
  char raceData[0x1a0 - 0x20];
  unsigned dataFlags;
  bool HasFlag(unsigned bit) const { return (dataFlags >> bit) & 1; }
};
struct ActorDispatch {
  void *referenceMethods[199];
  float (*GetHeading)(Actor *) throw();
};
class Actor {
public:
  ActorDispatch *dispatch;
  char referenceState[0x128 - 8];
  ActorState movement;
  char actorData[0x418 - 0x138];
  TESRace *pRace;
  void EndInterruptPackage(bool) throw();
  unsigned char GetTraversalFlags() const throw();
};
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  void ProcessObserveCombat(Actor *apActor) throw();
};
extern TESPackage *FUN_140e2a710(AIProcess *) throw();
extern bool FUN_140daf800(const Actor *) throw();
extern bool FUN_140e22fe0(ActorState *, unsigned short) throw();
extern void FUN_140daf5f0(Actor *,
                          BSTSmartPointer<IMovementParameters> &) throw();
extern void FUN_1424c28b0(BSPathingRequest *) throw();
extern bool FUN_140dae680(Actor *,
                          const BSTSmartPointer<PathingRequestFlee> &) throw();

// src: PC_PDB_2019 0x140e3abd0
void AIProcess::ProcessObserveCombat(Actor *apActor) throw() {
  if (!pHigh)
    return;
  SpectatorPackage *package =
      static_cast<SpectatorPackage *>(FUN_140e2a710(this));
  if (!package || package->packageType != 24)
    return;
  if (package->IsComplete()) {
    apActor->EndInterruptPackage(false);
    return;
  }
  package->Update(apActor);
  bool threatened = package->IsActorWithinThreatArea(*apActor);
  if (!FUN_140daf800(apActor)) {
    package->LookAtCombatants(apActor, true);
    package->MakeCombatComment(apActor, true);
    if (DAT_145b5b6d8 > package->iLastPathRequestTime + 1500) {
      package->iLastPathRequestTime = DAT_145b5b6d8;
      float radius = package->GetEventRadius();
      FUN_140e22fe0(&apActor->movement, 128);
      if (threatened) {
        BSTSmartPointer<PathingRequestFlee> spfleeRequest(
            new PathingRequestFlee);
        spfleeRequest->traversalFlags = apActor->GetTraversalFlags();
        spfleeRequest->Start.SetLocation(
            DAT_1458cd038->MakePathingLocation(apActor));
        spfleeRequest->actorFlags =
            (spfleeRequest->actorFlags & ~4u) |
            ((unsigned(!apActor->pRace->HasFlag(20)) | 2u) << 2);
        spfleeRequest->Goal.fGoalRadius = 64.0f;
        {
          BSTSmartPointer<BSPathingAvoidNodeArray> avoid(
              package->CreateAvoidNodeArray());
          spfleeRequest->spAvoidNodes.Set(avoid.ptr);
        }
        spfleeRequest->fFleeDistance = radius + 128.0f;
        spfleeRequest->Start.SetHeading(apActor->dispatch->GetHeading(apActor));
        spfleeRequest->Goal.SetPointToFace(package->GetEventCenter(), FLT_MIN);
        spfleeRequest->Goal.Location.uiFlags |= 2;
        BSTSmartPointer<IMovementParameters> spparameters;
        FUN_140daf5f0(apActor, spparameters);
        spfleeRequest->spDefaultParameters.Assign(spparameters);
        FUN_1424c28b0(spfleeRequest.ptr);
        FUN_140dae680(apActor, spfleeRequest);
      }
    }
  } else {
    package->LookAtCombatants(apActor, true);
    package->MakeCombatComment(apActor, true);
  }
  if (!threatened)
    apActor->EndInterruptPackage(false);
}
}   // namespace f4m_140e3abd0

// @f4 0x140e3af60
namespace f4m_140e3af60 {
struct Inner_140e3af60 {
    uint8_t unk0[0x430];
    uint64_t f430;
    uint8_t unk438[0x55c - 0x438];
    uint32_t f55c;
    uint8_t unk560[0x575 - 0x560];
    uint8_t f575;
    uint8_t f576;
    uint8_t unk577[0x595 - 0x577];
    uint8_t f595;
};

struct Self_140e3af60 {
    uint64_t unk0[2];
    Inner_140e3af60* inner;
};

void FUN_140d7f980(void* r9, bool a2, uint32_t a3);

void FUN_140e3af60(Self_140e3af60* self, uint8_t dl, uint8_t r8b, void* r9) {
    if (!self->inner) {
        return;
    }
    self->inner->f575 = dl;
    if (!dl) {
        r8b = 0;
        if (self->inner->f576 != 0) {
            if (self->inner) {
                self->inner->f430 = 0;
                if (self->inner) {
                    self->inner->f595 = 0;
                }
            }
            if (self->inner) {
                self->inner->f55c = 0;
            }
            if (self->inner) {
                self->inner->f430 = 0;
                if (self->inner) {
                    self->inner->f595 = 0;
                }
            }
            FUN_140d7f980(r9, true, 0);
        }
    }
    self->inner->f576 = r8b;
}
}   // namespace f4m_140e3af60
