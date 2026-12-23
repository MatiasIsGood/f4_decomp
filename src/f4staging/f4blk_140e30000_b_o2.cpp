// src/f4staging/f4blk_140e30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x140e3b010
namespace f4m_140e3b010 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset575(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1397]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3b010

// @f4 0x140e3b030
namespace f4m_140e3b030 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset576(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1398]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3b030

// @f4 0x140e3b050
namespace f4m_140e3b050 {
// The object referenced through the owner's state pointer. Its layout is only
// known as far as the slot this accessor reads.  src: reasoned name
struct Target
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    void* slot430;                 // +0x430
};

// The owner of the state pointer.  src: reasoned name
struct Owner
{
    uint64_t unk000;                 // +0x00
    uint64_t unk008;                 // +0x08
    Target* target;                  // +0x10
};

// Returns the state slot of the target, or null when no target is set.
void* FUN_140e3b050(Owner* self)
{
    Target* target = self->target;
    return target ? target->slot430 : nullptr;
}
}   // namespace f4m_140e3b050

// @f4 0x140e3b070
namespace f4m_140e3b070 {
struct ActorOwner_140e3b070
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct ActorProcess_140e3b070
{
    char pad00[0x430];
    void* unk430;
    char pad438[0x595 - 0x438];
    bool unk595;
};

void FUN_140e3b070(ActorOwner_140e3b070* owner, void* value)
{
    ActorProcess_140e3b070* process = (ActorProcess_140e3b070*)owner->unk10;
    if (process == NULL)
        return;

    process->unk430 = value;

    process = (ActorProcess_140e3b070*)owner->unk10;
    if (value == NULL)
    {
        if (process != NULL)
            process->unk595 = false;
    }
    else
    {
        if (process != NULL)
            process->unk595 = true;
    }
}
}   // namespace f4m_140e3b070

// @f4 0x140e3b0b0
namespace f4m_140e3b0b0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_140e3b0b0(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x55c) : 0; }
}   // namespace f4m_140e3b0b0

// @f4 0x140e3b0d0
namespace f4m_140e3b0d0 {
// The part's setting at +0x55c.  src: reasoned name
struct Part {
    char unknown000[0x55c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e3b0d0(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e3b0d0(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3b0d0

// @f4 0x140e3b0f0
namespace f4m_140e3b0f0 {
unsigned char FUN_140e2a570(__int64, __int64, int);

unsigned char FUN_140e3b0f0(__int64 obj, __int64 value)
{
    __int64 ptr;
    unsigned int value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    if (ptr != 0) {
        value2 = *(int*)((char*)ptr + 0x55c);
        if ((int)value2 > 0) {
            if ((int)value2 > 9) {
                if (value2 != 10) {
                    if (value2 == 11) goto done;
                    if (value2 != 12) goto done2;
                }
                return FUN_140e2a570(obj, value, value2) == 0;
            }
            done:
            return 1;
        }
    }
    done2:
    return 0;
}
}   // namespace f4m_140e3b0f0

// @f4 0x140e3b150
namespace f4m_140e3b150 {
// The part's value at +0x560.  src: reasoned name
struct Part {
    char unknown000[0x560];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e3b150() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e3b150() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e3b150

// @f4 0x140e3b170
namespace f4m_140e3b170 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};

extern unsigned char DAT_1458d0888[];
void FUN_1400983b0(__int64, int, int);
void FUN_14018bf80(__int64, __int64, __int64);
void FUN_14018c160(__int64, __int64, __int64, int);

void FUN_140e3b170(__int64 obj, __int64 value, __int64 value2)
{
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value3;
    __int64 ptr6;
    __int64 ptr = *(__int64*)((char*)obj + 0x10);
    if (ptr != 0) {
        ptr2 = *(__int64*)((char*)ptr + 0x560);
        if (ptr2 != 0) {
            ptr3 = ((VObject*)ptr2)->Unk_33();
            if (ptr3 != 0) {
                FUN_1400983b0(*(__int64*)((char*)ptr3 + 0x100), (unsigned int)(0 + 2), 0);
                FUN_14018c160(*(__int64*)DAT_1458d0888, ptr3, value2, 0);
            }
        }
        *(__int64*)((char*)*(__int64*)((char*)obj + 0x10) + 0x560) = value;
        ptr4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x10) + 0x560);
        if (ptr4 != 0) {
            if (((VObject2*)ptr4)->Unk_33() != 0) {
                ptr5 = *(__int64*)((char*)obj + 0x10);
                value3 = *(__int64*)DAT_1458d0888;
                ptr6 = *(__int64*)((char*)ptr5 + 0x560);
                FUN_14018bf80(value3, ((VObject3*)ptr6)->Unk_33(), value2);
            }
        }
    }
}
}   // namespace f4m_140e3b170

// @f4 0x140e3b250
namespace f4m_140e3b250 {
// src: RTTI (class key)
class Actor;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x568];
    BSPointerHandle<Actor> queuedDialogueTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetQueuedDialogueTarget(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetQueuedDialogueTarget(BSPointerHandle<Actor> handle)
{
    if (middleHigh) {
        middleHigh->queuedDialogueTarget = handle;
    }
}
}   // namespace f4m_140e3b250

// @f4 0x140e3b270
namespace f4m_140e3b270 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset574(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1396]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3b270

// @f4 0x140e3b290
namespace f4m_140e3b290 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3b290(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x574] = v; }
}   // namespace f4m_140e3b290

// @f4 0x140e3b2b0
namespace f4m_140e3b2b0 {
// FUN_140e3b2b0: sets the float at +0x3EC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3b2b0 {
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
    uint32_t unk3E8;  // 3E8
    float    value;  // 3EC
};

struct Object_140e3b2b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3b2b0* inner;  // 10

    void FUN_140e3b2b0(float a_value);
};

void Object_140e3b2b0::FUN_140e3b2b0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3b2b0

// @f4 0x140e3b2d0
namespace f4m_140e3b2d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x3ec.  src: reasoned name
struct Part {
    char unknown000[0x3ec];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float FUN_140e3b2d0() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e3b2d0() const
{
    return part ? part->value : 20.0f;
}
}   // namespace f4m_140e3b2d0

// @f4 0x140e3b300
namespace f4m_140e3b300 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset570(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1392]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3b300

// @f4 0x140e3b320
namespace f4m_140e3b320 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3b320(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x570] = v; }
}   // namespace f4m_140e3b320

// @f4 0x140e3b340
namespace f4m_140e3b340 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3C8(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[242];
    }
    return 0.0f;
}
}   // namespace f4m_140e3b340

// @f4 0x140e3b360
namespace f4m_140e3b360 {
// FUN_140e3b360: sets the float at +0x3C8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3b360 {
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
    float    value;  // 3C8
};

struct Object_140e3b360 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3b360* inner;  // 10

    void FUN_140e3b360(float a_value);
};

void Object_140e3b360::FUN_140e3b360(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3b360

// @f4 0x140e3b380
namespace f4m_140e3b380 {
struct SomeData_140e3b380
{
    char pad00[0x190];
    uint32_t field190; 
    uint32_t field194; 
    uint32_t field198; 
};

struct SomeOwner_140e3b380
{
    char pad00[0x10];
    SomeData_140e3b380* data; 
};

void FUN_140e3b380(SomeOwner_140e3b380* owner, uint32_t value)
{
    SomeData_140e3b380* data = owner->data;
    if (data != 0)
    {
        data->field198 = data->field194;
        data = owner->data;
        data->field194 = data->field190;
        owner->data->field190 = value;
    }
}
}   // namespace f4m_140e3b380

// @f4 0x140e3b3c0
namespace f4m_140e3b3c0 {
struct HighProcessData { char unk00[0x190]; unsigned int uiPreviousDynamicIdleCRCs[3]; };
class AIProcess
{
public:
    char unk00[0x10];
    HighProcessData* pHigh;
    void FUN_140e3b3c0(unsigned int* CRCA, unsigned int auiRequestSize) const;
};
// src: PC_PDB_2019 0x140e3b3c0
void AIProcess::FUN_140e3b3c0(unsigned int* CRCA, unsigned int auiRequestSize) const
{
    if (pHigh && CRCA)
    {
        unsigned int n = auiRequestSize < 3 ? auiRequestSize : 3;
        for (unsigned int i = 0; i < n; ++i)
            CRCA[i] = pHigh->uiPreviousDynamicIdleCRCs[i];
    }
}
}   // namespace f4m_140e3b3c0

// @f4 0x140e3b410
namespace f4m_140e3b410 {
// FUN_140e3b410: sets the float at +0x3E4 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3b410 {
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
    uint32_t unk3E0;  // 3E0
    float    value;  // 3E4
};

struct Object_140e3b410 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3b410* inner;  // 10

    void FUN_140e3b410(float a_value);
};

void Object_140e3b410::FUN_140e3b410(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3b410

// @f4 0x140e3b720
namespace f4m_140e3b720 {
// Engine types reached by this function. Layouts follow the 1.10.155 symbols.
// src: PDB 1.10.155

class Actor;
class TESNPC;
class TESPackage;
class FleePackage;
class NiAVObject;
struct TESObjectCELL;
struct MiddleHighProcessData;
struct HighProcessData;

// A reference handle is a 32-bit index into the reference table.
struct BSPointerHandle
{
	unsigned int uiHandle;
};

// An interned string; the pointer is the string pool entry.
struct BSFixedString
{
	const void* pData;
};

// The virtual functions of Actor this code reaches.
struct ActorVtbl
{
	void* pUnk000[140];                                            // 0x000
	NiAVObject* (__fastcall* Get3D)(Actor* apThis);                // 0x460
	void* pUnk468[107];                                            // 0x468
	void (__fastcall* InitiateFlee)(Actor* apThis, Actor* apTarget, bool abCheckLineOfSight, bool abRunOnce, bool abFleeToReference,
		TESObjectCELL* apCell, Actor* apFleeTo, float afRadius, float afDelay);  // 0x7C0
};

class Actor
{
public:
	ActorVtbl* pVtbl;  // 0x000
};

// A package keeps its type byte at 0x24; 22 is the flee package.
class TESPackage
{
public:
	char pad00[0x24];          // 0x000
	unsigned char ucPackType;  // 0x024
};

class AIProcess
{
public:
	MiddleHighProcessData* pMiddleLow;    // 0x000
	MiddleHighProcessData* pMiddleHigh;   // 0x008
	HighProcessData* pHigh;               // 0x010

	void StartCombatFleePackage(Actor* apActor, Actor* apTarget);
};

// Data the unit reads, by address.
extern "C" const float DAT_142c4b1f0;          // -1.0f
extern "C" const char DAT_142c57a60[];         // "%s%s"
extern "C" const char DAT_142d42480[];         // "AnimFaceArchetypeAfraid"
extern "C" unsigned __int64 DAT_1437152b8;     // the female entry of the sex-name table

// Functions the unit calls, by address.
TESNPC* FUN_140d702a0(Actor* apActor);                                          // Actor::GetActorBase
TESPackage* FUN_1405b38f0(TESNPC* apActorBase, Actor* apActor);                 // TESNPC::ComputeEnterCombatOverrideInteruptPackage
void FUN_140e7a900(AIProcess* apThis, Actor* apActor, TESPackage* apPackage,
	Actor* apTarget);                                                           // AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh
TESPackage* FUN_140e72bb0(AIProcess* apThis);                                   // AIProcess::GetRunOncePackage
BSPointerHandle* FUN_140411410(Actor* apReference, BSPointerHandle* pResult);   // TESObjectREFR::GetHandle
void FUN_140f54d30(FleePackage* apPackage, BSPointerHandle* pHandle);           // FleePackage::AddAvoidedRef
unsigned int FUN_140d74610(Actor* apActor);                                     // Actor::GetSex
BSFixedString* FUN_141b41d40(BSFixedString* pString, const char* pText);                  // BSFixedString::BSFixedString
void FUN_141b41e60(BSFixedString* pString);                                     // BSFixedString::~BSFixedString
const char* FUN_141b41fe0(BSFixedString* pString);                              // BSFixedString::QString
bool FUN_140e78cc0(AIProcess* apThis, Actor* apActor,
	const BSFixedString& arExpression);                                         // AIProcess::TransitionToExpression
int FUN_1400431d0(char* pBuffer, size_t uiSize, const char* pFormat, ...);      // BSsprintf

// AIProcess::StartCombatFleePackage
// src: PC_PDB_2019 0x140e3b720
void AIProcess::StartCombatFleePackage(Actor* apActor, Actor* apTarget)
{
	char buffer[0x100];
	BSFixedString sAfraid;

	if (this->pMiddleHigh == nullptr)
		return;

	TESPackage* pOverridePackage = FUN_1405b38f0(FUN_140d702a0(apActor), apActor);
	if (pOverridePackage != nullptr)
	{
		if (this->pHigh == nullptr || apActor->pVtbl->Get3D(apActor) != nullptr)
			FUN_140e7a900(this, apActor, pOverridePackage, apTarget);
		return;
	}

	TESPackage* pRunOncePackage = FUN_140e72bb0(this);
	if (pRunOncePackage != nullptr && pRunOncePackage->ucPackType == 22)
	{
		// The handle is written into the storage the face name reuses later.
		FUN_140f54d30((FleePackage*)pRunOncePackage, FUN_140411410(apTarget, (BSPointerHandle*)&sAfraid));
		return;
	}

	apActor->pVtbl->InitiateFlee(apActor, apTarget, true, true, false, nullptr, nullptr,
		DAT_142c4b1f0, DAT_142c4b1f0);

	FUN_141b41d40(&sAfraid, DAT_142d42480);

	if (FUN_140d74610(apActor) == 1)
	{
		FUN_1400431d0(buffer, 0x100, DAT_142c57a60, (const char*)DAT_1437152b8,
			FUN_141b41fe0(&sAfraid));
		BSFixedString sExpression;
		bool bTransitioned = FUN_140e78cc0(this, apActor, *FUN_141b41d40(&sExpression, buffer));
		FUN_141b41e60(&sExpression);
		if (bTransitioned)
			goto finished;
	}
	FUN_140e78cc0(this, apActor, sAfraid);

finished:
	FUN_141b41e60(&sAfraid);
}
}   // namespace f4m_140e3b720

// @f4 0x140e3b8d0
namespace f4m_140e3b8d0 {
extern void* DAT_145ac64f0;

void FUN_140d5ebd0(void*);

void FUN_140e3b8d0(void*, void*, void* value3)
{
    if (value3 != 0) {
        FUN_140d5ebd0(DAT_145ac64f0);
    }
}
}   // namespace f4m_140e3b8d0

// @f4 0x140e3ba60
namespace f4m_140e3ba60 {
// FUN_140e3ba60: sets the float at +0x358 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3ba60 {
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
    float    value;  // 358
};

struct Object_140e3ba60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3ba60* inner;  // 10

    void FUN_140e3ba60(float a_value);
};

void Object_140e3ba60::FUN_140e3ba60(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3ba60

// @f4 0x140e3ba80
namespace f4m_140e3ba80 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset358(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[214];
    }
    return 0.0f;
}
}   // namespace f4m_140e3ba80

// @f4 0x140e3baa0
namespace f4m_140e3baa0 {
// FUN_140e3baa0: sets the float at +0x35C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3baa0 {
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
    uint32_t unk358;  // 358
    float    value;  // 35C
};

struct Object_140e3baa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3baa0* inner;  // 10

    void FUN_140e3baa0(float a_value);
};

void Object_140e3baa0::FUN_140e3baa0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3baa0

// @f4 0x140e3bac0
namespace f4m_140e3bac0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset35C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[215];
    }
    return 0.0f;
}
}   // namespace f4m_140e3bac0

// @f4 0x140e3bae0
namespace f4m_140e3bae0 {
class AIProcess;

class ActorState
{
    friend class AIProcess;
public:
    virtual ~ActorState();

    uint16_t GetMoveModeForMaxSpeed(uint8_t aucMaxSpeed);

    // src: CommonLibF4
    uint32_t : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t : 8;
    uint32_t forceRun : 1;

    uint32_t GetLifeState() const { return lifeState; }
    uint32_t GetFlyState() const { return flyState; }
    bool GetForceRun() const { return static_cast<bool>(forceRun); }
    uint16_t GetMoveMode() const { return DoGetMoveMode(); }

protected:
    uint16_t DoGetMoveMode() const;
};

class TESObjectREFR : public TESForm
{
    uint64_t pad020[(0x110 - 0x20) / sizeof(uint64_t)];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint64_t pad008[2];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123();
    virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131();
    virtual void V132(); virtual void V133(); virtual void V134(); virtual void V135();
    virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual void V140(); virtual void V141(); virtual void V142(); virtual void V143();
    virtual void V144(); virtual void V145(); virtual void V146(); virtual void V147();
    virtual void V148(); virtual void V149(); virtual void V150(); virtual void V151();
    virtual void V152(); virtual void V153(); virtual void V154(); virtual void V155();
    virtual void V156(); virtual void V157(); virtual void V158(); virtual void V159();
    virtual void V160(); virtual void V161(); virtual void V162(); virtual void V163();
    virtual void V164(); virtual void V165(); virtual void V166(); virtual void V167();
    virtual void V168(); virtual void V169(); virtual void V170(); virtual void V171();
    virtual void V172(); virtual void V173(); virtual void V174(); virtual void V175();
    virtual void V176(); virtual void V177(); virtual void V178(); virtual void V179();
    virtual void V180(); virtual void V181(); virtual void V182(); virtual void V183();
    virtual void V184(); virtual void V185(); virtual void V186(); virtual void V187();
    virtual void V188(); virtual void V189(); virtual void V190(); virtual void V191();
    virtual void V192(); virtual void V193(); virtual void V194(); virtual void V195();
    virtual void V196(); virtual void V197(); virtual void V198(); virtual void V199();
    virtual void V200(); virtual void V201(); virtual void V202(); virtual void V203();
    virtual void V204(); virtual void V205(); virtual void V206(); virtual void V207();
    virtual void V208(); virtual void V209(); virtual void V210(); virtual void V211();
    virtual void V212(); virtual void V213(); virtual void V214(); virtual void V215();
    virtual void V216(); virtual void V217(); virtual void V218(); virtual void V219();
    virtual void V220(); virtual void V221(); virtual void V222(); virtual void V223();
    virtual void V224(); virtual void V225(); virtual void V226(); virtual void V227();
    virtual void V228(); virtual void V229(); virtual void V230(); virtual void V231();
    virtual void V232(); virtual void V233(); virtual void V234(); virtual void V235();
    virtual void V236(); virtual void V237(); virtual void V238(); virtual void V239();
    virtual void V240(); virtual void V241(); virtual void V242(); virtual void V243();
    virtual void V244(); virtual void V245(); virtual void V246(); virtual void V247();
    virtual void V248(); virtual void V249(); virtual void V250(); virtual void V251();
    virtual bool IsInCombat() const;

};

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;

class ActorPackage
{
public:
    // src: CommonLibF4
    uint64_t pad000[3];
    uint32_t target;
    int currentProcedureIndex;
    float packageStartTime;
    uint32_t modifiedPackageFlag;
    uint16_t modifiedInterruptFlag;
    int8_t actorPackageFlags;
    uint8_t preferredSpeed;

    bool HasMaxSpeed() const { return static_cast<bool>((modifiedPackageFlag >> 13) & 1); }
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    int CalculateMoveMode(Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e3bae0
int AIProcess::CalculateMoveMode(Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel)
{
    int iMoveMode = 0x41;
    if (pHigh)
    {
        iMoveMode = apActor->GetMoveMode();
        ActorPackage* pPkg = GetActorPackageThatIsRunning();
        uint32_t uiLifeState = apActor->GetLifeState();
        if (uiLifeState == 6 || uiLifeState == 3)
            return 0;

        if (apActor->IsInCombat())
            return 0x81;

        if (pPkg && pPkg->HasMaxSpeed())
            return apActor->GetMoveModeForMaxSpeed(pPkg->preferredSpeed);

        if (apActor->GetForceRun())
            return 0x81;

        if (!iMoveMode)
            iMoveMode = 0x41;

        if (balarmcombat)
        {
            iMoveMode = 0x81;
        }
        else if (abpuretravel)
        {
            const ActorState& rState = *apActor;
            uint32_t uiFlyState = rState.GetFlyState();
            if (uiFlyState == 0 || uiFlyState == 5)
                iMoveMode = 0x41;
            else
                iMoveMode |= 0x800;
        }
        else
        {
            if (apActor->GetMoveMode() & 0x80)
                iMoveMode = (afDistanceSq < afShortDistSq) ? 0x41 : 0x81;
            else
                iMoveMode = (afDistanceSq > afLongDistSq) ? 0x81 : 0x41;
        }
    }
    return iMoveMode;
}
}   // namespace f4m_140e3bae0

// @f4 0x140e3bf50
namespace f4m_140e3bf50 {
struct ControlledObjectData
{
    char unk000[0x378];
    float value;
};

struct ControlledObjectOwner
{
    void* vtable;
    void* unk08;
    ControlledObjectData* data;
};

// src: reasoned name (forwards a float to the owned data when present)
void FUN_140e3bf50(ControlledObjectOwner* owner, float value)
{
    if (owner->data)
        owner->data->value = value;
}
}   // namespace f4m_140e3bf50

// @f4 0x140e3bfc0
namespace f4m_140e3bfc0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset380(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[224];
    }
    return 0.0f;
}
}   // namespace f4m_140e3bfc0

// @f4 0x140e3bfe0
namespace f4m_140e3bfe0 {
// FUN_140e3bfe0: sets the float at +0x380 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3bfe0 {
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
    float    value;  // 380
};

struct Object_140e3bfe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3bfe0* inner;  // 10

    void FUN_140e3bfe0(float a_value);
};

void Object_140e3bfe0::FUN_140e3bfe0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3bfe0
