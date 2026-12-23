// src/f4staging/f4blk_140ca0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140cac810
namespace f4m_140cac810 {
void FUN_140678b20(char*, char*, char*, char*, uint32_t);
extern char* DAT_1458d0880;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cac810(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x510));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x70));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x60));
    char* value4 = DAT_1458d0880;
    FUN_140678b20(value4, (arg0 + 0x540), value3, value2, value1);
}
}   // namespace f4m_140cac810

// @f4 0x140cac850
namespace f4m_140cac850 {
extern void* DAT_1458d0880;
void FUN_140678db0(void*);

void FUN_140cac850()
{
    FUN_140678db0(DAT_1458d0880);
}
}   // namespace f4m_140cac850

// @f4 0x140cacc20
namespace f4m_140cacc20 {
extern "C" void FUN_140cadc00(void* self);
extern "C" float FUN_141b12f30();
extern "C" void FUN_1405bfec0(void* self, uint32_t a, float b);
extern "C" void FUN_140caf570(void* self);

struct Cls_140cacc20 {
    uint8_t unk00[0x60];
    void* unk60;
    uint8_t unk68[0x516 - 0x68];
    uint8_t unk516;
};

extern "C" void FUN_140cacc20(Cls_140cacc20* self)
{
    FUN_140cadc00(self);
    uint32_t i = 0;
    do {
        float f = FUN_141b12f30();
        void* p = self->unk60;
        FUN_1405bfec0(p, i, f);
        void* p2 = self->unk60;
        void** vtbl = *reinterpret_cast<void***>(p2);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x0d])(p2, 0x4000);
        ++i;
        self->unk516 = 1;
    } while (i < 5);

    void* p3 = self->unk60;
    void** vtbl3 = *reinterpret_cast<void***>(p3);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl3[0x0d])(p3, 0x4000);

    FUN_140caf570(self);

    void* p4 = self->unk60;
    void** vtbl4 = *reinterpret_cast<void***>(p4);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl4[0x0d])(p4, 0x800);

    void* p5 = self->unk60;
    void** vtbl5 = *reinterpret_cast<void***>(p5);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl5[0x0d])(p5, 0x4000);
}
}   // namespace f4m_140cacc20

// @f4 0x140caccb0
namespace f4m_140caccb0 {
extern "C" void FUN_140cadac0(void* self);
extern "C" void FUN_1405bfec0(void* self, uint32_t index, float value);
extern "C" void FUN_140caf480(void* self);

struct Cls_140caccb0 {
    uint8_t unk00[0x60];
    void* unk60;
    uint8_t unk68[0x516 - 0x68];
    uint8_t unk516;
};

extern "C" void FUN_140caccb0(Cls_140caccb0* self)
{
    FUN_140cadac0(self);
    uint32_t i = 0;
    do {
        void* p = self->unk60;
        FUN_1405bfec0(p, i, 0.0f);
        void* q = self->unk60;
        void** vtbl = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x0d])(q, 0x4000);
        ++i;
        self->unk516 = 1;
    } while (i < 5);
    FUN_140caf480(self);
    void* r = self->unk60;
    void** vtbl2 = *reinterpret_cast<void***>(r);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl2[0x0d])(r, 0x800);
    void* s = self->unk60;
    void** vtbl3 = *reinterpret_cast<void***>(s);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl3[0x0d])(s, 0x4000);
}
}   // namespace f4m_140caccb0

// @f4 0x140cacd40
namespace f4m_140cacd40 {
extern "C" bool FUN_140cb1910(void* object, void* entry);

struct List
{
    void** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x58];
    void* field058;
    uint8_t unknown060[0x10];
    List* list070;
    uint8_t unknown078[0x498];
    uint32_t field510;
    uint8_t unknown514[4];
    uint8_t field518;
};

struct Global
{
    uint8_t unknown000[0x349c];
    uint32_t field349c;
};

extern "C" Global* DAT_1458d0880;

void FUN_140cacd40(Object* object, uint32_t index)
{
    List* list = object->list070;
    int result;
    if (list != NULL && index < list->count)
    {
        void* entry = list->entries[index];
        if (entry != NULL && FUN_140cb1910(object->field058, entry))
            result = 1;
        else
            result = 0;
    }
    else
        result = 0;

    object->field510 = index;
    object->field518 = (uint8_t)result;
    DAT_1458d0880->field349c = index;
}
}   // namespace f4m_140cacd40

// @f4 0x140cacdb0
namespace f4m_140cacdb0 {
struct Obj {
    char m_pad_0[0x60];
    void* m_v;
};

extern "C" void FUN_140cb1910(unsigned __int64, void*);
void FUN_140cacdb0(Obj* self, unsigned __int64 a) { FUN_140cb1910(a, self->m_v); }
}   // namespace f4m_140cacdb0

// @f4 0x140cacdd0
namespace f4m_140cacdd0 {
uint64_t FUN_1405b36e0(uint64_t, uint64_t);
uint64_t FUN_140da4320(uint64_t);
uint64_t FUN_140eb8aa0(uint64_t, uint64_t);
uint64_t FUN_1402a4740(uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;

void FUN_140cacdd0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (!(value1 == 0)) {
        FUN_1405b36e0(arg2, value1);
        const uint64_t value3 = DAT_145aa4388;
        const uint64_t callResult2 = FUN_140da4320(value3);
        if (!(arg2 != callResult2)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
            const uint64_t value6 = DAT_145aa4388;
            if (!(value5 == 0)) {
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + 0xd00);
                FUN_1402a4740(value7, value5);
                return;
            }
            FUN_140eb8aa0(value6, value5);
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_140cacdd0

// @f4 0x140cace40
namespace f4m_140cace40 {
// FUN_140cace40: returns the address of the part at +0x278 of the object held at +0x60.
// src: reasoned (name unknown)
struct Part_140cace40 {
    uint64_t unk00;  // 00
};

struct Inner_140cace40 {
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
    Part_140cace40 part;  // 278
};

struct Object_140cace40 {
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
    Inner_140cace40* inner;  // 60

    Part_140cace40* FUN_140cace40();
};

Part_140cace40* Object_140cace40::FUN_140cace40()
{
    return &inner->part;
}
}   // namespace f4m_140cace40

// @f4 0x140cace60
namespace f4m_140cace60 {
void FUN_1405bac40(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cace60(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    FUN_1405bac40(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x60));
    char* value4 = *reinterpret_cast<char**>(value3);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[13](value3, 0x4000);
    *reinterpret_cast<uint8_t*>((arg0 + 0x516)) = 0x1;
}
}   // namespace f4m_140cace60
