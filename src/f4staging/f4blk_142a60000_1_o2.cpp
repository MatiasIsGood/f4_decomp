// src/f4staging/f4blk_142a60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a611c0
namespace f4m_142a611c0 {
extern float DAT_145a059dc;
extern float DAT_145a05a10;
extern float DAT_145a05a14;
extern float DAT_145a05a18;

// Fills three global settings from one at startup.
void FUN_142a611c0()
{
    DAT_145a05a10 = DAT_145a059dc;
    DAT_145a05a14 = DAT_145a059dc;
    DAT_145a05a18 = DAT_145a059dc;
}
}   // namespace f4m_142a611c0

// @f4 0x142a611f0
namespace f4m_142a611f0 {
extern float DAT_143741b3c;
extern float DAT_145a05a00;
extern float DAT_145a05a04;
extern float DAT_145a05a08;

// Fills three global settings from one at startup.
void FUN_142a611f0()
{
    DAT_145a05a00 = DAT_143741b3c;
    DAT_145a05a04 = DAT_143741b3c;
    DAT_145a05a08 = DAT_143741b3c;
}
}   // namespace f4m_142a611f0

// @f4 0x142a61220
namespace f4m_142a61220 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbc210();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a61220() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbc210);
}
}   // namespace f4m_142a61220

// @f4 0x142a61250
namespace f4m_142a61250 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a61250()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a61250

// @f4 0x142a61260
namespace f4m_142a61260 {
void FUN_142bbc270();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a61260()
{
    FUN_142936bcc(FUN_142bbc270);
}
}   // namespace f4m_142a61260

// @f4 0x142a61270
namespace f4m_142a61270 {
void FUN_142bbc280();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a61270()
{
    FUN_142936bcc(FUN_142bbc280);
}
}   // namespace f4m_142a61270

// @f4 0x142a61280
namespace f4m_142a61280 {
void FUN_142bbc290();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a61280()
{
    FUN_142936bcc(FUN_142bbc290);
}
}   // namespace f4m_142a61280

// @f4 0x142a61290
namespace f4m_142a61290 {
void FUN_142bbc2a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a61290()
{
    FUN_142936bcc(FUN_142bbc2a0);
}
}   // namespace f4m_142a61290

// @f4 0x142a612a0
namespace f4m_142a612a0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd128;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc2b0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a612a0()
{
    FUN_141b41ca0(&DAT_1458cd128);
    return FUN_142936bcc(FUN_142bbc2b0);
}
}   // namespace f4m_142a612a0

// @f4 0x142a612c0
namespace f4m_142a612c0 {
struct GlobalObject;
extern GlobalObject DAT_1458ceba0;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc2c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a612c0()
{
    FUN_141b41ca0(&DAT_1458ceba0);
    return FUN_142936bcc(FUN_142bbc2c0);
}
}   // namespace f4m_142a612c0

// @f4 0x142a612e0
namespace f4m_142a612e0 {
struct GlobalObject;
extern GlobalObject DAT_145a03220;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc2d0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a612e0()
{
    FUN_141b41ca0(&DAT_145a03220);
    return FUN_142936bcc(FUN_142bbc2d0);
}
}   // namespace f4m_142a612e0

// @f4 0x142a61300
namespace f4m_142a61300 {
struct GlobalObject;
extern GlobalObject DAT_1458cd120;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc2e0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61300()
{
    FUN_141b41ca0(&DAT_1458cd120);
    return FUN_142936bcc(FUN_142bbc2e0);
}
}   // namespace f4m_142a61300

// @f4 0x142a61320
namespace f4m_142a61320 {
struct GlobalObject;
extern GlobalObject DAT_1458ceba8;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc2f0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61320()
{
    FUN_141b41ca0(&DAT_1458ceba8);
    return FUN_142936bcc(FUN_142bbc2f0);
}
}   // namespace f4m_142a61320

// @f4 0x142a61340
namespace f4m_142a61340 {
struct GlobalObject;
extern GlobalObject DAT_1458cd130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc300();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61340()
{
    FUN_141b41ca0(&DAT_1458cd130);
    return FUN_142936bcc(FUN_142bbc300);
}
}   // namespace f4m_142a61340

// @f4 0x142a61360
namespace f4m_142a61360 {
struct GlobalObject;
extern GlobalObject DAT_1458cd168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc310();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61360()
{
    FUN_141b41ca0(&DAT_1458cd168);
    return FUN_142936bcc(FUN_142bbc310);
}
}   // namespace f4m_142a61360

// @f4 0x142a61380
namespace f4m_142a61380 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc320();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61380()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142bbc320);
}
}   // namespace f4m_142a61380

// @f4 0x142a613a0
namespace f4m_142a613a0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc330();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a613a0()
{
    FUN_141b41ca0(&DAT_1458cd138);
    return FUN_142936bcc(FUN_142bbc330);
}
}   // namespace f4m_142a613a0

// @f4 0x142a613c0
namespace f4m_142a613c0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc340();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a613c0()
{
    FUN_141b41ca0(&DAT_1458cd140);
    return FUN_142936bcc(FUN_142bbc340);
}
}   // namespace f4m_142a613c0

// @f4 0x142a613e0
namespace f4m_142a613e0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd158;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc350();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a613e0()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(FUN_142bbc350);
}
}   // namespace f4m_142a613e0

// @f4 0x142a61400
namespace f4m_142a61400 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc360();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61400()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbc360);
}
}   // namespace f4m_142a61400

// @f4 0x142a61420
namespace f4m_142a61420 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc370();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61420()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbc370);
}
}   // namespace f4m_142a61420

// @f4 0x142a61440
namespace f4m_142a61440 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc380();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61440()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbc380);
}
}   // namespace f4m_142a61440

// @f4 0x142a61460
namespace f4m_142a61460 {
struct GlobalObject;
extern GlobalObject DAT_145a03228;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc390();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61460()
{
    FUN_141b41ca0(&DAT_145a03228);
    return FUN_142936bcc(FUN_142bbc390);
}
}   // namespace f4m_142a61460

// @f4 0x142a61480
namespace f4m_142a61480 {
extern float DAT_145a05a34;
extern float DAT_145a05a30;

// Derives one global setting from another at startup.
void FUN_142a61480()
{
    DAT_145a05a30 = DAT_145a05a34 * 15.0f;
}
}   // namespace f4m_142a61480

// @f4 0x142a614a0
namespace f4m_142a614a0 {
extern float DAT_143742114;
extern float DAT_145a05a34;

void FUN_142a614a0()
{
    DAT_145a05a34 = DAT_143742114;
}
}   // namespace f4m_142a614a0

// @f4 0x142a614c0
namespace f4m_142a614c0 {
extern float DAT_145a05a34;
extern float DAT_145a05a54;

// Derives one global setting from another at startup.
void FUN_142a614c0()
{
    DAT_145a05a54 = DAT_145a05a34 * 90.0f;
}
}   // namespace f4m_142a614c0

// @f4 0x142a614e0
namespace f4m_142a614e0 {
extern unsigned char DAT_145a05a40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a614e0()
{
	FUN_1414a5bf0(DAT_145a05a40, 0);
}
}   // namespace f4m_142a614e0

// @f4 0x142a614f0
namespace f4m_142a614f0 {
extern float DAT_14374211c;
extern float DAT_145a05a3c;

// Derives one global setting from another at startup.
void FUN_142a614f0()
{
    DAT_145a05a3c = 1.0f / DAT_14374211c;
}
}   // namespace f4m_142a614f0

// @f4 0x142a61510
namespace f4m_142a61510 {
extern float DAT_145a05a30;
extern float DAT_145a05a50;

void FUN_142a61510()
{
    DAT_145a05a50 = DAT_145a05a30;
}
}   // namespace f4m_142a61510

// @f4 0x142a61530
namespace f4m_142a61530 {
extern float DAT_145a05a30;
extern float DAT_145a05a38;

void FUN_142a61530()
{
    DAT_145a05a38 = DAT_145a05a30;
}
}   // namespace f4m_142a61530

// @f4 0x142a61550
namespace f4m_142a61550 {
extern float DAT_145a05a34;
extern float DAT_145a05a48;

void FUN_142a61550()
{
    DAT_145a05a48 = DAT_145a05a34;
}
}   // namespace f4m_142a61550

// @f4 0x142a61570
namespace f4m_142a61570 {
extern float DAT_145a05a34;
extern float DAT_145a05a4c;

void FUN_142a61570()
{
    DAT_145a05a4c = DAT_145a05a34;
}
}   // namespace f4m_142a61570

// @f4 0x142a61590
namespace f4m_142a61590 {
// Fills the parameter table of a package procedure (Weapon, Target, AlwaysHit, ...): each entry pairs a
// parameter name with the shared type check for its data type (a function-local static, constructed
// once and destroyed at exit).

// The type check of one package data type (BGSPackageDataTypeCheck<T>).  src: RTTI
struct PackageDataTypeCheck
{
    const void* vtable;
};

// One parameter of the table.
struct PackageDataParam
{
    const char* name;                    // 0x00
    PackageDataTypeCheck* typeCheck;     // 0x08
    bool unk10;                          // 0x10
};

extern const char DAT_142c49c98;   // BGSPackageDataTypeCheck<IAITarget> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1a8;
extern uint32_t DAT_1458cd1b0;
void FUN_142b519f0();
extern const char DAT_142c49cc8;   // BGSPackageDataTypeCheck<BGSPackageDataBool> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1b8;
extern uint32_t DAT_1458cd1c0;
void FUN_142b519d0();
extern const char DAT_142c49cf0;   // BGSPackageDataTypeCheck<BGSPackageDataFloat> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1c8;
extern uint32_t DAT_1458cd1d0;
void FUN_142b519e0();
extern const char DAT_142c4a2e0;   // BGSPackageDataTypeCheck<BGSPackageDataTargetSelector> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cea80;
extern uint32_t DAT_1458cea88;
void FUN_142b51ba0();
extern const char DAT_142c4b0d0;   // BGSPackageDataTypeCheck<BGSPackageDataInt> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458ceb08;
extern uint32_t DAT_1458ceb10;
void FUN_142b51d60();
extern const char DAT_142cf2de8;   // BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle> vtable  src: RTTI
extern PackageDataTypeCheck DAT_145a05130;
extern uint32_t DAT_145a05138;
void FUN_142bb9860();
extern PackageDataParam DAT_143742120[20];

int FUN_142936bcc(void (*function)());

void FUN_142a61590()
{
    if (!(DAT_145a05138 & 1))
    {
        DAT_145a05138 |= 1;
        DAT_145a05130.vtable = &DAT_142cf2de8;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_143742120[0].typeCheck = &DAT_145a05130;
    DAT_143742120[0].unk10 = false;
    DAT_143742120[1].name = "Weapon";
    if (!(DAT_1458cea88 & 1))
    {
        DAT_1458cea88 |= 1;
        DAT_1458cea80.vtable = &DAT_142c4a2e0;
        FUN_142936bcc(FUN_142b51ba0);
    }
    DAT_143742120[1].typeCheck = &DAT_1458cea80;
    DAT_143742120[1].unk10 = true;
    DAT_143742120[2].name = "Target";
    if (!(DAT_1458cd1b0 & 1))
    {
        DAT_1458cd1b0 |= 1;
        DAT_1458cd1a8.vtable = &DAT_142c49c98;
        FUN_142936bcc(FUN_142b519f0);
    }
    DAT_143742120[2].typeCheck = &DAT_1458cd1a8;
    DAT_143742120[2].unk10 = true;
    DAT_143742120[3].name = "AlwaysHit";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[3].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[3].unk10 = true;
    DAT_143742120[4].name = "DoHeadtracking";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[4].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[4].unk10 = false;
    DAT_143742120[5].name = "VolleyFire";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[5].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[5].unk10 = true;
    DAT_143742120[6].name = "CrouchReload";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[6].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[6].unk10 = true;
    DAT_143742120[7].name = "DoNoDamage";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[7].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[7].unk10 = true;
    DAT_143742120[8].name = "HoldWhenBlocked";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[8].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[8].unk10 = true;
    DAT_143742120[9].name = "VolleyWaitMin";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143742120[9].typeCheck = &DAT_1458cd1c8;
    DAT_143742120[9].unk10 = true;
    DAT_143742120[10].name = "VolleyWaitMax";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143742120[10].typeCheck = &DAT_1458cd1c8;
    DAT_143742120[10].unk10 = true;
    DAT_143742120[11].name = "VolleysToFire";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        FUN_142936bcc(FUN_142b51d60);
    }
    DAT_143742120[11].typeCheck = &DAT_1458ceb08;
    DAT_143742120[11].unk10 = true;
    DAT_143742120[12].name = "VolleyShotsMin";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        FUN_142936bcc(FUN_142b51d60);
    }
    DAT_143742120[12].typeCheck = &DAT_1458ceb08;
    DAT_143742120[12].unk10 = true;
    DAT_143742120[13].name = "VolleyShotsMax";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        FUN_142936bcc(FUN_142b51d60);
    }
    DAT_143742120[13].typeCheck = &DAT_1458ceb08;
    DAT_143742120[13].unk10 = true;
    DAT_143742120[14].name = "AllowCombatStart";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[14].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[14].unk10 = false;
    DAT_143742120[15].name = "AimWithoutFiring";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[15].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[15].unk10 = false;
    DAT_143742120[16].name = "Stationary";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742120[16].typeCheck = &DAT_1458cd1b8;
    DAT_143742120[16].unk10 = false;
    DAT_143742120[17].name = "BlockPercent";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143742120[17].typeCheck = &DAT_1458cd1c8;
    DAT_143742120[17].unk10 = false;
    DAT_143742120[18].name = "PowerAttackPercent";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143742120[18].typeCheck = &DAT_1458cd1c8;
    DAT_143742120[18].unk10 = false;
    DAT_143742120[19].name = "BodyLocation";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        FUN_142936bcc(FUN_142b51d60);
    }
    DAT_143742120[19].typeCheck = &DAT_1458ceb08;
    DAT_143742120[19].unk10 = false;
}
}   // namespace f4m_142a61590

// @f4 0x142a61b50
namespace f4m_142a61b50 {
extern float DAT_145a05a3c;
extern float DAT_145a05a70;
extern float DAT_145a05a74;
extern float DAT_145a05a78;

// Fills three global settings from one at startup.
void FUN_142a61b50()
{
    DAT_145a05a70 = DAT_145a05a3c;
    DAT_145a05a74 = DAT_145a05a3c;
    DAT_145a05a78 = DAT_145a05a3c;
}
}   // namespace f4m_142a61b50

// @f4 0x142a61b80
namespace f4m_142a61b80 {
extern float DAT_14374211c;
extern float DAT_145a05a60;
extern float DAT_145a05a64;
extern float DAT_145a05a68;

// Fills three global settings from one at startup.
void FUN_142a61b80()
{
    DAT_145a05a60 = DAT_14374211c;
    DAT_145a05a64 = DAT_14374211c;
    DAT_145a05a68 = DAT_14374211c;
}
}   // namespace f4m_142a61b80

// @f4 0x142a61bb0
namespace f4m_142a61bb0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbc3b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a61bb0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbc3b0);
}
}   // namespace f4m_142a61bb0

// @f4 0x142a61be0
namespace f4m_142a61be0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a61be0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a61be0

// @f4 0x142a61bf0
namespace f4m_142a61bf0 {
void FUN_142bbc410();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a61bf0()
{
    FUN_142936bcc(FUN_142bbc410);
}
}   // namespace f4m_142a61bf0

// @f4 0x142a61c00
namespace f4m_142a61c00 {
void FUN_142bbc420();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a61c00()
{
    FUN_142936bcc(FUN_142bbc420);
}
}   // namespace f4m_142a61c00

// @f4 0x142a61c10
namespace f4m_142a61c10 {
void FUN_142bbc430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a61c10()
{
    FUN_142936bcc(FUN_142bbc430);
}
}   // namespace f4m_142a61c10

// @f4 0x142a61c20
namespace f4m_142a61c20 {
void FUN_142bbc440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a61c20()
{
    FUN_142936bcc(FUN_142bbc440);
}
}   // namespace f4m_142a61c20

// @f4 0x142a61c30
namespace f4m_142a61c30 {
struct GlobalObject;
extern GlobalObject DAT_1458cd128;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc450();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61c30()
{
    FUN_141b41ca0(&DAT_1458cd128);
    return FUN_142936bcc(FUN_142bbc450);
}
}   // namespace f4m_142a61c30

// @f4 0x142a61c50
namespace f4m_142a61c50 {
struct GlobalObject;
extern GlobalObject DAT_145a03230;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc460();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61c50()
{
    FUN_141b41ca0(&DAT_145a03230);
    return FUN_142936bcc(FUN_142bbc460);
}
}   // namespace f4m_142a61c50

// @f4 0x142a61c70
namespace f4m_142a61c70 {
struct GlobalObject;
extern GlobalObject DAT_1458cd120;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc470();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61c70()
{
    FUN_141b41ca0(&DAT_1458cd120);
    return FUN_142936bcc(FUN_142bbc470);
}
}   // namespace f4m_142a61c70

// @f4 0x142a61c90
namespace f4m_142a61c90 {
struct GlobalObject;
extern GlobalObject DAT_1458cd130;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc480();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61c90()
{
    FUN_141b41ca0(&DAT_1458cd130);
    return FUN_142936bcc(FUN_142bbc480);
}
}   // namespace f4m_142a61c90

// @f4 0x142a61cb0
namespace f4m_142a61cb0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd168;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc490();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61cb0()
{
    FUN_141b41ca0(&DAT_1458cd168);
    return FUN_142936bcc(FUN_142bbc490);
}
}   // namespace f4m_142a61cb0

// @f4 0x142a61cd0
namespace f4m_142a61cd0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd170;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc4a0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61cd0()
{
    FUN_141b41ca0(&DAT_1458cd170);
    return FUN_142936bcc(FUN_142bbc4a0);
}
}   // namespace f4m_142a61cd0

// @f4 0x142a61cf0
namespace f4m_142a61cf0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd138;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc4b0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61cf0()
{
    FUN_141b41ca0(&DAT_1458cd138);
    return FUN_142936bcc(FUN_142bbc4b0);
}
}   // namespace f4m_142a61cf0

// @f4 0x142a61d10
namespace f4m_142a61d10 {
struct GlobalObject;
extern GlobalObject DAT_1458cd140;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc4c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61d10()
{
    FUN_141b41ca0(&DAT_1458cd140);
    return FUN_142936bcc(FUN_142bbc4c0);
}
}   // namespace f4m_142a61d10

// @f4 0x142a61d30
namespace f4m_142a61d30 {
struct GlobalObject;
extern GlobalObject DAT_1458cd158;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc4d0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61d30()
{
    FUN_141b41ca0(&DAT_1458cd158);
    return FUN_142936bcc(FUN_142bbc4d0);
}
}   // namespace f4m_142a61d30

// @f4 0x142a61d50
namespace f4m_142a61d50 {
struct GlobalObject;
extern GlobalObject DAT_1458cd160;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc4e0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61d50()
{
    FUN_141b41ca0(&DAT_1458cd160);
    return FUN_142936bcc(FUN_142bbc4e0);
}
}   // namespace f4m_142a61d50

// @f4 0x142a61d70
namespace f4m_142a61d70 {
struct GlobalObject;
extern GlobalObject DAT_1458cd148;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc4f0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61d70()
{
    FUN_141b41ca0(&DAT_1458cd148);
    return FUN_142936bcc(FUN_142bbc4f0);
}
}   // namespace f4m_142a61d70

// @f4 0x142a61d90
namespace f4m_142a61d90 {
struct GlobalObject;
extern GlobalObject DAT_1458cd150;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc500();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61d90()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(FUN_142bbc500);
}
}   // namespace f4m_142a61d90

// @f4 0x142a61db0
namespace f4m_142a61db0 {
struct GlobalObject;
extern GlobalObject DAT_145a03238;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbc510();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a61db0()
{
    FUN_141b41ca0(&DAT_145a03238);
    return FUN_142936bcc(FUN_142bbc510);
}
}   // namespace f4m_142a61db0

// @f4 0x142a61dd0
namespace f4m_142a61dd0 {
extern float DAT_145a05a94;
extern float DAT_145a05a90;

// Derives one global setting from another at startup.
void FUN_142a61dd0()
{
    DAT_145a05a90 = DAT_145a05a94 * 15.0f;
}
}   // namespace f4m_142a61dd0

// @f4 0x142a61df0
namespace f4m_142a61df0 {
extern float DAT_143742660;
extern float DAT_145a05a94;

void FUN_142a61df0()
{
    DAT_145a05a94 = DAT_143742660;
}
}   // namespace f4m_142a61df0

// @f4 0x142a61e10
namespace f4m_142a61e10 {
extern unsigned char DAT_145a05aa0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a61e10()
{
	FUN_1414a5bf0(DAT_145a05aa0, 0);
}
}   // namespace f4m_142a61e10

// @f4 0x142a61e20
namespace f4m_142a61e20 {
extern float DAT_1437426c4;
extern float DAT_145a05ab0;

// Derives one global setting from another at startup.
void FUN_142a61e20()
{
    DAT_145a05ab0 = 1.0f / DAT_1437426c4;
}
}   // namespace f4m_142a61e20

// @f4 0x142a61e40
namespace f4m_142a61e40 {
extern float DAT_145a05a90;
extern float DAT_145a05aac;

void FUN_142a61e40()
{
    DAT_145a05aac = DAT_145a05a90;
}
}   // namespace f4m_142a61e40

// @f4 0x142a61e60
namespace f4m_142a61e60 {
extern float DAT_145a05a90;
extern float DAT_145a05a98;

void FUN_142a61e60()
{
    DAT_145a05a98 = DAT_145a05a90;
}
}   // namespace f4m_142a61e60

// @f4 0x142a61e80
namespace f4m_142a61e80 {
extern float DAT_145a05a94;
extern float DAT_145a05a9c;

void FUN_142a61e80()
{
    DAT_145a05a9c = DAT_145a05a94;
}
}   // namespace f4m_142a61e80

// @f4 0x142a61ea0
namespace f4m_142a61ea0 {
extern float DAT_145a05a94;
extern float DAT_145a05aa8;

void FUN_142a61ea0()
{
    DAT_145a05aa8 = DAT_145a05a94;
}
}   // namespace f4m_142a61ea0

// @f4 0x142a61ec0
namespace f4m_142a61ec0 {
extern const char* DAT_143742680;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_143742678;
extern unsigned char DAT_143742690;
extern void* DAT_143742670;
extern void* DAT_143742688;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
void* FUN_142936bcc(void (*)());
void FUN_142b519d0();
void FUN_142b519e0();

void* FUN_142a61ec0()
{
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        DAT_1458cd1c8 = DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_143742678 = 1;
    DAT_143742670 = &DAT_1458cd1c8;
    DAT_143742680 = "StopMovement";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        DAT_1458cd1b8 = DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_143742690 = 1;
    DAT_143742688 = &DAT_1458cd1b8;
    return &DAT_1458cd1b8;
}
}   // namespace f4m_142a61ec0

// @f4 0x142a61f60
namespace f4m_142a61f60 {
extern float DAT_145a05ab0;
extern float DAT_145a05ad0;
extern float DAT_145a05ad4;
extern float DAT_145a05ad8;

// Fills three global settings from one at startup.
void FUN_142a61f60()
{
    DAT_145a05ad0 = DAT_145a05ab0;
    DAT_145a05ad4 = DAT_145a05ab0;
    DAT_145a05ad8 = DAT_145a05ab0;
}
}   // namespace f4m_142a61f60

// @f4 0x142a61f90
namespace f4m_142a61f90 {
extern float DAT_1437426c4;
extern float DAT_145a05ac0;
extern float DAT_145a05ac4;
extern float DAT_145a05ac8;

// Fills three global settings from one at startup.
void FUN_142a61f90()
{
    DAT_145a05ac0 = DAT_1437426c4;
    DAT_145a05ac4 = DAT_1437426c4;
    DAT_145a05ac8 = DAT_1437426c4;
}
}   // namespace f4m_142a61f90

// @f4 0x142a61fc0
namespace f4m_142a61fc0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbc530();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a61fc0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbc530);
}
}   // namespace f4m_142a61fc0

// @f4 0x142a61ff0
namespace f4m_142a61ff0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a61ff0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a61ff0
