// src/f4staging/f4blk_140e30000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140e35130
namespace f4m_140e35130 {
// Forward declarations for types referenced by offset
struct HighProcessData; // src: PDB 1.10.155
struct MiddleHighProcessData; // src: PDB 1.10.155
struct CachedValues; // src: PDB 1.10.155
struct MiddleLowProcessData; // src: PDB 1.10.155

// AIProcess layout (src: PDB 1.10.155)
// Offset 0x00: MiddleLowProcessData *pMiddleLow
// Offset 0x08: MiddleHighProcessData *pMiddleHigh
// Offset 0x10: HighProcessData *pHigh
// Offset 0x58: CachedValues *pCachedValues
// Offset 0xDF: unsigned char ucProcessLevel
struct AIProcess // src: PDB 1.10.155
{
    MiddleLowProcessData *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    HighProcessData *pHigh;
    char pad_0x18[0x58 - 0x18];
    CachedValues *pCachedValues;
    char pad_0x60[0xDF - 0x60];
    unsigned char ucProcessLevel;
};

// Callees
extern void FUN_140e6a160(HighProcessData *pHigh); // src: PDB 1.10.155 (HighProcessData::~HighProcessData)
extern void FUN_140e84950(MiddleHighProcessData *pMiddleHigh); // src: PDB 1.10.155 (MiddleHighProcessData::~MiddleHighProcessData)
extern void FUN_140e91e50(CachedValues *pCachedValues); // src: PDB 1.10.155 (CachedValues::~CachedValues)
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, int b); // MemoryManager::Deallocate
extern void FUN_141b0f450(void *cbuffer, unsigned *uiinitFence); // MemoryManager::UpdateInitState

// Globals
extern unsigned char DAT_1438cc980[]; // MemoryManager cbuffer
extern unsigned int DAT_1438cce00; // MemoryManager uiinitFence

// AIProcess::MoveToLow  // src: PDB 1.10.155
void FUN_140e35130(AIProcess *process)
{
    HighProcessData *pHigh = process->pHigh;
    process->ucProcessLevel = 3;
    if (pHigh != nullptr)
    {
        FUN_140e6a160(pHigh);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pHigh, 0);
        process->pHigh = nullptr;
    }
    MiddleHighProcessData *pMiddleHigh = process->pMiddleHigh;
    if (pMiddleHigh != nullptr)
    {
        FUN_140e84950(pMiddleHigh);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pMiddleHigh, 0);
        CachedValues *pCachedValues = process->pCachedValues;
        process->pMiddleHigh = nullptr;
        if (pCachedValues != nullptr)
        {
            FUN_140e91e50(pCachedValues);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, pCachedValues, 0);
        }
        process->pCachedValues = nullptr;
    }
    MiddleLowProcessData *pMiddleLow = process->pMiddleLow;
    if (process->pMiddleLow != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pMiddleLow, 0);
        process->pMiddleLow = nullptr;
    }
}
}   // namespace f4m_140e35130

// @f4 0x140e35270
namespace f4m_140e35270 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e35270(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57c] = v; }
}   // namespace f4m_140e35270

// @f4 0x140e35290
namespace f4m_140e35290 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57C(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1404]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e35290

// @f4 0x140e352b0
namespace f4m_140e352b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x20.  src: reasoned name
struct Part {
    char unknown000[0x20];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e352b0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e352b0() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140e352b0

// @f4 0x140e35d50
namespace f4m_140e35d50 {
void FUN_140e35d50(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0x571) = static_cast<uint8_t>(arg2);
    if (static_cast<uint8_t>(arg2) == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(value3 + 0x596) = 1;
    return;
}
}   // namespace f4m_140e35d50

// @f4 0x140e35d80
namespace f4m_140e35d80 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x571.  src: reasoned name
struct Part {
    char unknown000[0x571];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e35d80() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e35d80() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e35d80

// @f4 0x140e35da0
namespace f4m_140e35da0 {
struct FUN_140e35da0_Target
{
    uint8_t unk00[0x10];
    void* ptr_rdx;
};

struct FUN_140e35da0_Data
{
    uint8_t unk00[0x59c];
    uint8_t flag;
};

extern "C" void FUN_140e35da0(FUN_140e35da0_Target* self)
{
    FUN_140e35da0_Data* data = (FUN_140e35da0_Data*)self->ptr_rdx;
    if (data != nullptr)
    {
        data->flag = (data->flag == 0);
    }
}
}   // namespace f4m_140e35da0

// @f4 0x140e35dd0
namespace f4m_140e35dd0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59c.  src: reasoned name
struct Part {
    char unknown000[0x59c];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e35dd0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e35dd0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e35dd0

// @f4 0x140e35df0
namespace f4m_140e35df0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59d.  src: reasoned name
struct Part {
    char unknown000[0x59d];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e35df0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e35df0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e35df0

// @f4 0x140e35e10
namespace f4m_140e35e10 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e35e10(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59d] = v; }
}   // namespace f4m_140e35e10

// @f4 0x140e35e30
namespace f4m_140e35e30 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e35e30(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x572] = v; }
}   // namespace f4m_140e35e30

// @f4 0x140e35e50
namespace f4m_140e35e50 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x572.  src: reasoned name
struct Part {
    char unknown000[0x572];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e35e50() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e35e50() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e35e50

// @f4 0x140e35e70
namespace f4m_140e35e70 {
// The part's setting at +0x458.  src: reasoned name
struct Part {
    char unknown000[0x458];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e35e70(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e35e70(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e35e70

// @f4 0x140e35e90
namespace f4m_140e35e90 {
// The part's value at +0x458.  src: reasoned name
struct Part {
    char unknown000[0x458];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e35e90() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e35e90() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e35e90

// @f4 0x140e35eb0
namespace f4m_140e35eb0 {
// FUN_140e35eb0: sets the float at +0x544 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e35eb0 {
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
    uint32_t unk540;  // 540
    float    value;  // 544
};

struct Object_140e35eb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e35eb0* inner;  // 10

    void FUN_140e35eb0(float a_value);
};

void Object_140e35eb0::FUN_140e35eb0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e35eb0

// @f4 0x140e35ed0
namespace f4m_140e35ed0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset544(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[337];
    }
    return 0.0f;
}
}   // namespace f4m_140e35ed0

// @f4 0x140e35ef0
namespace f4m_140e35ef0 {
struct TimerOwner_140e35ef0;

struct TimedActor_140e35ef0 {
    uint8_t unk000[0x544];
    float remainingTime;
};

struct TimerOwner_140e35ef0 {
    uint8_t unk00[0x10];
    TimedActor_140e35ef0* actor;
};

extern float DAT_145b5b6d0;

void FUN_140db94f0(void* target);

void FUN_140e35ef0(TimerOwner_140e35ef0* owner, void* target)
{
    if (target == 0)
        return;

    if (owner->actor != 0 && owner->actor->remainingTime > 0.0f)
    {
        owner->actor->remainingTime -= DAT_145b5b6d0;
        if (0.0f >= owner->actor->remainingTime)
        {
            FUN_140db94f0(target);
            owner->actor->remainingTime = 0.0f;
        }
    }
}
}   // namespace f4m_140e35ef0

// @f4 0x140e35f60
namespace f4m_140e35f60 {
// Sets the float at +0x548 of the object at +0x10, when there is one.

struct Target
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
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
	uint64_t unk540;  // 540
	float value;  // 548
};

struct Holder140e35f60
{
	void FUN_140e35f60(float a_value);

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	Target* target;   // 10
};

void Holder140e35f60::FUN_140e35f60(float a_value)
{
	if (target)
		target->value = a_value;
}
}   // namespace f4m_140e35f60

// @f4 0x140e35f80
namespace f4m_140e35f80 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x548.  src: reasoned name
struct Part {
    char unknown000[0x548];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float FUN_140e35f80() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e35f80() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140e35f80

// @f4 0x140e35fb0
namespace f4m_140e35fb0 {
struct FUN_140e35fb0_Data
{
    uint8_t  unk000[0x54c];
    uint16_t value; // 0x54c
};

// Reasoned: updates the 16-bit value of the optional data at 0x10.
struct FUN_140e35fb0_Owner
{
    void FUN_140e35fb0(uint16_t v);

    uint8_t        unk00[0x10];
    FUN_140e35fb0_Data* data; // 0x10
};

void FUN_140e35fb0_Owner::FUN_140e35fb0(uint16_t v)
{
    if (data)
        data->value = v;
}
}   // namespace f4m_140e35fb0

// @f4 0x140e35fd0
namespace f4m_140e35fd0 {
struct FUN_140e35fd0_Data
{
    uint8_t  unk000[0x54c];
    uint16_t value; // 0x54c
};

// Reasoned: the 16-bit value of the data at 0x10, or 0.
struct FUN_140e35fd0_Owner
{
    uint16_t FUN_140e35fd0() const;

    uint8_t             unk00[0x10];
    FUN_140e35fd0_Data* data; // 0x10
};

uint16_t FUN_140e35fd0_Owner::FUN_140e35fd0() const
{
    uint16_t result = 0;
    if (data)
        result = data->value;
    return result;
}
}   // namespace f4m_140e35fd0
