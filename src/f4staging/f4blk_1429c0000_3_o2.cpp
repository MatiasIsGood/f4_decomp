// src/f4staging/f4blk_1429c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c3000
namespace f4m_1429c3000 {
extern float DAT_1436e2c4c;
extern float DAT_1458e320c;

float FUN_1429c3000()
{
    DAT_1458e320c = 1.0f / DAT_1436e2c4c;
    return 1.0f / DAT_1436e2c4c;
}
}   // namespace f4m_1429c3000

// @f4 0x1429c3020
namespace f4m_1429c3020 {
extern float DAT_1458e3204;
extern float DAT_1458e3208;

void FUN_1429c3020()
{
    DAT_1458e3208 = DAT_1458e3204;
}
}   // namespace f4m_1429c3020

// @f4 0x1429c3040
namespace f4m_1429c3040 {
extern float DAT_1458e31f8;
extern float DAT_1458e31fc;

void FUN_1429c3040()
{
    DAT_1458e31fc = DAT_1458e31f8;
}
}   // namespace f4m_1429c3040

// @f4 0x1429c3060
namespace f4m_1429c3060 {
extern float DAT_1458e31f8;
extern float DAT_1458e3200;

void FUN_1429c3060()
{
    DAT_1458e3200 = DAT_1458e31f8;
}
}   // namespace f4m_1429c3060

// @f4 0x1429c3080
namespace f4m_1429c3080 {
extern "C" float DAT_1458e320c;
extern "C" float DAT_1458e3220;
extern "C" float DAT_1458e3224;
extern "C" float DAT_1458e3228;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c3080()
{
    float v = DAT_1458e320c;
    DAT_1458e3220 = v;
    DAT_1458e3224 = v;
    DAT_1458e3228 = v;
}
}   // namespace f4m_1429c3080

// @f4 0x1429c30b0
namespace f4m_1429c30b0 {
extern "C" float DAT_1436e2c4c;
extern "C" float DAT_1458e3210;
extern "C" float DAT_1458e3214;
extern "C" float DAT_1458e3218;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c30b0()
{
    float v = DAT_1436e2c4c;
    DAT_1458e3210 = v;
    DAT_1458e3214 = v;
    DAT_1458e3218 = v;
}
}   // namespace f4m_1429c30b0

// @f4 0x1429c30e0
namespace f4m_1429c30e0 {
extern uint8_t DAT_142b63ac0;
void* FUN_142936bcc(void*);

void* FUN_1429c30e0(void) {
    return FUN_142936bcc(&DAT_142b63ac0);
}
}   // namespace f4m_1429c30e0

// @f4 0x1429c30f0
namespace f4m_1429c30f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b63ad0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c30f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b63ad0);
}
}   // namespace f4m_1429c30f0

// @f4 0x1429c3120
namespace f4m_1429c3120 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c3120(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c3120

// @f4 0x1429c3130
namespace f4m_1429c3130 {
extern uint8_t DAT_142b63b30;
void* FUN_142936bcc(void*);

void* FUN_1429c3130(void) {
    return FUN_142936bcc(&DAT_142b63b30);
}
}   // namespace f4m_1429c3130

// @f4 0x1429c3140
namespace f4m_1429c3140 {
extern uint8_t DAT_142b63b40;
void* FUN_142936bcc(void*);

void* FUN_1429c3140(void) {
    return FUN_142936bcc(&DAT_142b63b40);
}
}   // namespace f4m_1429c3140

// @f4 0x1429c3150
namespace f4m_1429c3150 {
extern uint8_t DAT_142b63b50;
void* FUN_142936bcc(void*);

void* FUN_1429c3150(void) {
    return FUN_142936bcc(&DAT_142b63b50);
}
}   // namespace f4m_1429c3150

// @f4 0x1429c3160
namespace f4m_1429c3160 {
extern unsigned char DAT_1458e3238[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63b60();

void FUN_1429c3160()
{
    FUN_1402d1b70(DAT_1458e3238, "AmmoJunkJet_DO", 0x2c, "Ammo used by the Junk Jet");
    FUN_142936bcc(FUN_142b63b60);
}
}   // namespace f4m_1429c3160

// @f4 0x1429c31a0
namespace f4m_1429c31a0 {
extern unsigned char DAT_1458e32a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63b70();

void FUN_1429c31a0()
{
    FUN_1402d1b70(DAT_1458e32a8, "AmmoSyringer_DO", 0x2c, "Ammo used by the Syringer");
    FUN_142936bcc(FUN_142b63b70);
}
}   // namespace f4m_1429c31a0

// @f4 0x1429c31e0
namespace f4m_1429c31e0 {
extern unsigned char DAT_1458e3230[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c31e0()
{
	FUN_1414a5bf0(DAT_1458e3230, 0);
}
}   // namespace f4m_1429c31e0

// @f4 0x1429c31f0
namespace f4m_1429c31f0 {
extern unsigned char DAT_1458e3270[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63b80();

void FUN_1429c31f0()
{
    FUN_1402d1b70(DAT_1458e3270, "NotJunkJetAmmo_DO", 4, "Marks a misc item as being invalid junk jet ammo");
    FUN_142936bcc(FUN_142b63b80);
}
}   // namespace f4m_1429c31f0

// @f4 0x1429c3230
namespace f4m_1429c3230 {
extern unsigned char DAT_1458e32e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63b90();

void FUN_1429c3230()
{
    FUN_1402d1b70(DAT_1458e32e0, "ObjectTypeSyringerAmmo_DO", 4, "Marks a potion item as being valid syringer ammo");
    FUN_142936bcc(FUN_142b63b90);
}
}   // namespace f4m_1429c3230

// @f4 0x1429c32d0
namespace f4m_1429c32d0 {
extern void* DAT_1436e2c70;
extern void* DAT_142c750f8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b63be0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c32d0()
{
	FUN_140151bd0(0x2c, &DAT_1436e2c70);
	DAT_1436e2c70 = DAT_142c750f8;
	FUN_142936bcc(FUN_142b63be0);
}
}   // namespace f4m_1429c32d0

// @f4 0x1429c3320
namespace f4m_1429c3320 {
extern unsigned char DAT_1458e3318[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c3320()
{
	FUN_1414a5bf0(DAT_1458e3318, 0);
}
}   // namespace f4m_1429c3320

// @f4 0x1429c3330
namespace f4m_1429c3330 {
extern void* DAT_1436e3000;
extern void* DAT_142c758d8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b63c30();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c3330()
{
	FUN_140151bd0(0x53, &DAT_1436e3000);
	DAT_1436e3000 = DAT_142c758d8;
	FUN_142936bcc(FUN_142b63c30);
}
}   // namespace f4m_1429c3330

// @f4 0x1429c3380
namespace f4m_1429c3380 {
extern unsigned char DAT_1458e3320[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c3380()
{
	FUN_1414a5bf0(DAT_1458e3320, 0);
}
}   // namespace f4m_1429c3380

// @f4 0x1429c3400
namespace f4m_1429c3400 {
extern void* DAT_1436e3128;
extern void* DAT_142c75d08[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b63cc0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c3400()
{
	FUN_140151bd0(0x58, &DAT_1436e3128);
	DAT_1436e3128 = DAT_142c75d08;
	FUN_142936bcc(FUN_142b63cc0);
}
}   // namespace f4m_1429c3400

// @f4 0x1429c34b0
namespace f4m_1429c34b0 {
extern float DAT_1458e3348;
extern float DAT_142c494e8;
extern float DAT_1458e3354;

void FUN_1429c34b0()
{
	DAT_1458e3354 = DAT_142c494e8 * DAT_1458e3348;
}
}   // namespace f4m_1429c34b0

// @f4 0x1429c34d0
namespace f4m_1429c34d0 {
extern float DAT_1436e31e8;
extern float DAT_1458e3348;

void FUN_1429c34d0()
{
    DAT_1458e3348 = DAT_1436e31e8;
}
}   // namespace f4m_1429c34d0

// @f4 0x1429c34f0
namespace f4m_1429c34f0 {
extern unsigned char DAT_1458e3340[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c34f0()
{
	FUN_1414a5bf0(DAT_1458e3340, 0);
}
}   // namespace f4m_1429c34f0

// @f4 0x1429c3500
namespace f4m_1429c3500 {
extern unsigned char DAT_1458e3364[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_140313ab0();

void FUN_1429c3500()
{
    FUN_140151e10(DAT_1458e3364, 0x29, FUN_140313ab0);
}
}   // namespace f4m_1429c3500

// @f4 0x1429c3520
namespace f4m_1429c3520 {
extern float DAT_1436e3224;
extern float DAT_1458e335c;

float FUN_1429c3520()
{
    DAT_1458e335c = 1.0f / DAT_1436e3224;
    return 1.0f / DAT_1436e3224;
}
}   // namespace f4m_1429c3520

// @f4 0x1429c3540
namespace f4m_1429c3540 {
extern float DAT_1458e3354;
extern float DAT_1458e3358;

void FUN_1429c3540()
{
    DAT_1458e3358 = DAT_1458e3354;
}
}   // namespace f4m_1429c3540

// @f4 0x1429c3560
namespace f4m_1429c3560 {
extern float DAT_1458e3354;
extern float DAT_1458e3360;

void FUN_1429c3560()
{
    DAT_1458e3360 = DAT_1458e3354;
}
}   // namespace f4m_1429c3560

// @f4 0x1429c3580
namespace f4m_1429c3580 {
extern float DAT_1458e3348;
extern float DAT_1458e334c;

void FUN_1429c3580()
{
    DAT_1458e334c = DAT_1458e3348;
}
}   // namespace f4m_1429c3580

// @f4 0x1429c35a0
namespace f4m_1429c35a0 {
extern float DAT_1458e3348;
extern float DAT_1458e3350;

void FUN_1429c35a0()
{
    DAT_1458e3350 = DAT_1458e3348;
}
}   // namespace f4m_1429c35a0

// @f4 0x1429c35c0
namespace f4m_1429c35c0 {
extern void* DAT_1436e3228;
extern void* DAT_142c764e8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b63db0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c35c0()
{
	FUN_140151bd0(0x29, &DAT_1436e3228);
	DAT_1436e3228 = DAT_142c764e8;
	FUN_142936bcc(FUN_142b63db0);
}
}   // namespace f4m_1429c35c0

// @f4 0x1429c35f0
namespace f4m_1429c35f0 {
extern "C" float DAT_1458e335c;
extern "C" float DAT_1458e3380;
extern "C" float DAT_1458e3384;
extern "C" float DAT_1458e3388;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c35f0()
{
    float v = DAT_1458e335c;
    DAT_1458e3380 = v;
    DAT_1458e3384 = v;
    DAT_1458e3388 = v;
}
}   // namespace f4m_1429c35f0

// @f4 0x1429c3620
namespace f4m_1429c3620 {
extern "C" float DAT_1436e3224;
extern "C" float DAT_1458e3370;
extern "C" float DAT_1458e3374;
extern "C" float DAT_1458e3378;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c3620()
{
    float v = DAT_1436e3224;
    DAT_1458e3370 = v;
    DAT_1458e3374 = v;
    DAT_1458e3378 = v;
}
}   // namespace f4m_1429c3620

// @f4 0x1429c3650
namespace f4m_1429c3650 {
extern unsigned char DAT_1438cd038[];
void FUN_142b63de0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c3650() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b63de0);
}
}   // namespace f4m_1429c3650

// @f4 0x1429c3680
namespace f4m_1429c3680 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c3680(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c3680

// @f4 0x1429c3690
namespace f4m_1429c3690 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c3690()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429c3690

// @f4 0x1429c36e0
namespace f4m_1429c36e0 {
extern uint8_t DAT_142b63e40;
void* FUN_142936bcc(void*);

void* FUN_1429c36e0(void) {
    return FUN_142936bcc(&DAT_142b63e40);
}
}   // namespace f4m_1429c36e0

// @f4 0x1429c36f0
namespace f4m_1429c36f0 {
extern uint8_t DAT_142b63e50;
void* FUN_142936bcc(void*);

void* FUN_1429c36f0(void) {
    return FUN_142936bcc(&DAT_142b63e50);
}
}   // namespace f4m_1429c36f0

// @f4 0x1429c3700
namespace f4m_1429c3700 {
extern uint8_t DAT_142b63e60;
void* FUN_142936bcc(void*);

void* FUN_1429c3700(void) {
    return FUN_142936bcc(&DAT_142b63e60);
}
}   // namespace f4m_1429c3700

// @f4 0x1429c3710
namespace f4m_1429c3710 {
extern uint8_t DAT_142b63e70;
void* FUN_142936bcc(void*);

void* FUN_1429c3710(void) {
    return FUN_142936bcc(&DAT_142b63e70);
}
}   // namespace f4m_1429c3710

// @f4 0x1429c3720
namespace f4m_1429c3720 {
extern uint8_t DAT_142b63e80;
void* FUN_142936bcc(void*);

void* FUN_1429c3720(void) {
    return FUN_142936bcc(&DAT_142b63e80);
}
}   // namespace f4m_1429c3720

// @f4 0x1429c3730
namespace f4m_1429c3730 {
extern uint8_t DAT_142b63e90;
void* FUN_142936bcc(void*);

void* FUN_1429c3730(void) {
    return FUN_142936bcc(&DAT_142b63e90);
}
}   // namespace f4m_1429c3730

// @f4 0x1429c3740
namespace f4m_1429c3740 {
extern uint8_t DAT_142b63ea0;
void* FUN_142936bcc(void*);

void* FUN_1429c3740(void) {
    return FUN_142936bcc(&DAT_142b63ea0);
}
}   // namespace f4m_1429c3740

// @f4 0x1429c3750
namespace f4m_1429c3750 {
extern unsigned char DAT_1458e33f0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63eb0();

void FUN_1429c3750()
{
    FUN_1402d1b70(DAT_1458e33f0, "FurnitureCantWaitKeyword_DO", 4, "Keyword to indicate furniture in which an actor can't pass time.");
    FUN_142936bcc(FUN_142b63eb0);
}
}   // namespace f4m_1429c3750

// @f4 0x1429c3790
namespace f4m_1429c3790 {
extern float DAT_1458e33a0;
extern float DAT_142c494e8;
extern float DAT_1458e339c;

void FUN_1429c3790()
{
	DAT_1458e339c = DAT_142c494e8 * DAT_1458e33a0;
}
}   // namespace f4m_1429c3790

// @f4 0x1429c37b0
namespace f4m_1429c37b0 {
extern float DAT_1436e330c;
extern float DAT_1458e33a0;

void FUN_1429c37b0()
{
    DAT_1458e33a0 = DAT_1436e330c;
}
}   // namespace f4m_1429c37b0

// @f4 0x1429c37d0
namespace f4m_1429c37d0 {
extern unsigned char DAT_1458e33b8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63ec0();

void FUN_1429c37d0()
{
    FUN_1402d1b70(DAT_1458e33b8, "DetectWhileSleepingKeyword_DO", 4, "Keyword to indicate sleep furniture in which an actor should still do detection.");
    FUN_142936bcc(FUN_142b63ec0);
}
}   // namespace f4m_1429c37d0

// @f4 0x1429c3810
namespace f4m_1429c3810 {
extern unsigned char DAT_1458e3390[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c3810()
{
	FUN_1414a5bf0(DAT_1458e3390, 0);
}
}   // namespace f4m_1429c3810

// @f4 0x1429c3820
namespace f4m_1429c3820 {
extern unsigned char DAT_1458e33b4[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_140316e20();

void FUN_1429c3820()
{
    FUN_140151e10(DAT_1458e33b4, 0x2a, FUN_140316e20);
}
}   // namespace f4m_1429c3820

// @f4 0x1429c3840
namespace f4m_1429c3840 {
extern unsigned char DAT_1458e34d0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63ed0();

void FUN_1429c3840()
{
    FUN_1402d1b70(DAT_1458e34d0, "FurnitureAllowPerspectiveSwitchAfterSitting_DO", 4, "Furnitures with this keyword will allow perspective switching, even if the furniture is marked as 1st/3rd Only");
    FUN_142936bcc(FUN_142b63ed0);
}
}   // namespace f4m_1429c3840

// @f4 0x1429c3880
namespace f4m_1429c3880 {
extern unsigned char DAT_1458e3508[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63ee0();

void FUN_1429c3880()
{
    FUN_1402d1b70(DAT_1458e3508, "FurnitureFullAction_DO", 6, "Action sent when a piece of furniture is full and has the play anim when full flag set.");
    FUN_142936bcc(FUN_142b63ee0);
}
}   // namespace f4m_1429c3880

// @f4 0x1429c38c0
namespace f4m_1429c38c0 {
extern unsigned char DAT_1458e3540[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63ef0();

void FUN_1429c38c0()
{
    FUN_1402d1b70(DAT_1458e3540, "FurnitureNoLongerFullAction_DO", 6, "Action sent when a piece of furniture, with the play anim when full flag set, was full but one actor is exiting.");
    FUN_142936bcc(FUN_142b63ef0);
}
}   // namespace f4m_1429c38c0

// @f4 0x1429c3900
namespace f4m_1429c3900 {
extern unsigned char DAT_1458e3658[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63f00();

void FUN_1429c3900()
{
    FUN_1402d1b70(DAT_1458e3658, "IgnoreWorkbenchDataKeyword_DO", 4, "Keyword to make the game ignore the workbench data on a furniture.");
    FUN_142936bcc(FUN_142b63f00);
}
}   // namespace f4m_1429c3900

// @f4 0x1429c3940
namespace f4m_1429c3940 {
extern unsigned char DAT_1458e3578[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63f10();

void FUN_1429c3940()
{
    FUN_1402d1b70(DAT_1458e3578, "IsSleepFurniture_DO", 4, "Keyword applied to furniture to determine it's a sleep furniture.");
    FUN_142936bcc(FUN_142b63f10);
}
}   // namespace f4m_1429c3940

// @f4 0x1429c3980
namespace f4m_1429c3980 {
extern unsigned char DAT_1458e35e8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63f20();

void FUN_1429c3980()
{
    FUN_1402d1b70(DAT_1458e35e8, "CanUseThisFurnitureForCombat_DO", 4, "The keyword to add to furniture to allow people to use it while in combat.");
    FUN_142936bcc(FUN_142b63f20);
}
}   // namespace f4m_1429c3980

// @f4 0x1429c39c0
namespace f4m_1429c39c0 {
extern unsigned char DAT_1458e3620[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63f30();

void FUN_1429c39c0()
{
    FUN_1402d1b70(DAT_1458e3620, "FurnitureThirdPersonOnly_DO", 4, "The keyword to add to furniture to force it to be 3rd person only.");
    FUN_142936bcc(FUN_142b63f30);
}
}   // namespace f4m_1429c39c0

// @f4 0x1429c3a00
namespace f4m_1429c3a00 {
extern unsigned char DAT_1458e35b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63f40();

void FUN_1429c3a00()
{
    FUN_1402d1b70(DAT_1458e35b0, "PlayerShouldPathToFurniture_DO", 4, "The keyword to add to furniture to have the player path to it rather than pop instantly.");
    FUN_142936bcc(FUN_142b63f40);
}
}   // namespace f4m_1429c3a00

// @f4 0x1429c3a40
namespace f4m_1429c3a40 {
extern unsigned char DAT_1458e3498[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63f50();

void FUN_1429c3a40()
{
    FUN_1402d1b70(DAT_1458e3498, "LinkedWorkbenchContainer_DO", 4, "The container we should use in addition to this workbench's container as an item source.");
    FUN_142936bcc(FUN_142b63f50);
}
}   // namespace f4m_1429c3a40

// @f4 0x1429c3a80
namespace f4m_1429c3a80 {
struct DefaultObject1429c3a80;
// The global BGSDefaultObject and its at-exit destructor.
extern DefaultObject1429c3a80 DAT_1458e3460;
void DAT_142b63f60();
// BGSDefaultObject constructor (name, form type, description).
void FUN_1402d1b70(DefaultObject1429c3a80* object, const char* name, uint8_t formType, const char* description);
int FUN_142936bcc(void (*function)());

// src: string "WorkbenchChemlabKeyword_DO" - static initializer of that default object.
void FUN_1429c3a80()
{
    FUN_1402d1b70(&DAT_1458e3460, "WorkbenchChemlabKeyword_DO", 4, "Keyword indicating a workbench used for making chems.");
    FUN_142936bcc(DAT_142b63f60);
}
}   // namespace f4m_1429c3a80

// @f4 0x1429c3ac0
namespace f4m_1429c3ac0 {
extern unsigned char DAT_1458e3428[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b63f70();

void FUN_1429c3ac0()
{
    FUN_1402d1b70(DAT_1458e3428, "WorkbenchCookingKeyword_DO", 4, "Keyword indicating a workbench used for cooking food.");
    FUN_142936bcc(FUN_142b63f70);
}
}   // namespace f4m_1429c3ac0

// @f4 0x1429c3c20
namespace f4m_1429c3c20 {
extern float DAT_1436e331c;
extern float DAT_1458e3398;

float FUN_1429c3c20()
{
    DAT_1458e3398 = 1.0f / DAT_1436e331c;
    return 1.0f / DAT_1436e331c;
}
}   // namespace f4m_1429c3c20

// @f4 0x1429c3c40
namespace f4m_1429c3c40 {
extern float DAT_1458e339c;
extern float DAT_1458e33b0;

void FUN_1429c3c40()
{
    DAT_1458e33b0 = DAT_1458e339c;
}
}   // namespace f4m_1429c3c40

// @f4 0x1429c3c60
namespace f4m_1429c3c60 {
extern float DAT_1458e339c;
extern float DAT_1458e33a4;

void FUN_1429c3c60()
{
    DAT_1458e33a4 = DAT_1458e339c;
}
}   // namespace f4m_1429c3c60

// @f4 0x1429c3c80
namespace f4m_1429c3c80 {
extern float DAT_1458e33a0;
extern float DAT_1458e33a8;

void FUN_1429c3c80()
{
    DAT_1458e33a8 = DAT_1458e33a0;
}
}   // namespace f4m_1429c3c80

// @f4 0x1429c3ca0
namespace f4m_1429c3ca0 {
extern float DAT_1458e33a0;
extern float DAT_1458e33ac;

void FUN_1429c3ca0()
{
    DAT_1458e33ac = DAT_1458e33a0;
}
}   // namespace f4m_1429c3ca0

// @f4 0x1429c3cc0
namespace f4m_1429c3cc0 {
extern unsigned char DAT_142c770a8[];
extern unsigned char DAT_1436e3398[];
extern void* DAT_1436e33a0;
extern void* DAT_1436e33b0;
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b64040();

void FUN_1429c3cc0()
{
    FUN_140151bd0(0x2a, &DAT_1436e33a0);
    DAT_1436e33a0 = DAT_142c770a8;
    DAT_1436e33b0 = DAT_1436e3398;
    FUN_142936bcc(FUN_142b64040);
}
}   // namespace f4m_1429c3cc0

// @f4 0x1429c3d00
namespace f4m_1429c3d00 {
extern "C" float DAT_1458e3398;
extern "C" float DAT_1458e36a0;
extern "C" float DAT_1458e36a4;
extern "C" float DAT_1458e36a8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c3d00()
{
    float v = DAT_1458e3398;
    DAT_1458e36a0 = v;
    DAT_1458e36a4 = v;
    DAT_1458e36a8 = v;
}
}   // namespace f4m_1429c3d00

// @f4 0x1429c3d30
namespace f4m_1429c3d30 {
extern "C" float DAT_1436e331c;
extern "C" float DAT_1458e3690;
extern "C" float DAT_1458e3694;
extern "C" float DAT_1458e3698;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c3d30()
{
    float v = DAT_1436e331c;
    DAT_1458e3690 = v;
    DAT_1458e3694 = v;
    DAT_1458e3698 = v;
}
}   // namespace f4m_1429c3d30

// @f4 0x1429c3d60
namespace f4m_1429c3d60 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436e35e0;
void DestroyINISetting_fWaveOffsetRange_Grass();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWaveOffsetRange:Grass"
void InitINISetting_fWaveOffsetRange_Grass()
{
    INISettingCollection::Register(&DAT_1436e35e0, 1.75f);
    FUN_142936bcc(DestroyINISetting_fWaveOffsetRange_Grass);
}
}   // namespace f4m_1429c3d60

// @f4 0x1429c3dd0
namespace f4m_1429c3dd0 {
extern void* DAT_1436e35f8;
extern void* DAT_142c77958[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b640b0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c3dd0()
{
	FUN_140151bd0(0x27, &DAT_1436e35f8);
	DAT_1436e35f8 = DAT_142c77958;
	FUN_142936bcc(FUN_142b640b0);
}
}   // namespace f4m_1429c3dd0

// @f4 0x1429c3e00
namespace f4m_1429c3e00 {
extern void* DAT_1436e36c0;
extern void* DAT_142c78048[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b640e0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c3e00()
{
	FUN_140151bd0(0x2f, &DAT_1436e36c0);
	DAT_1436e36c0 = DAT_142c78048;
	FUN_142936bcc(FUN_142b640e0);
}
}   // namespace f4m_1429c3e00

// @f4 0x1429c3e80
namespace f4m_1429c3e80 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e3768[];
void FUN_1400240b0();
void FUN_142b64160();
int FUN_142936bcc(void (*callback)());

// src: string iLevCharLevelDifferenceMax; registers the game setting and its exit handler.
int RegisterILevCharLevelDifferenceMax() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e3768);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b64160);
}
}   // namespace f4m_1429c3e80

// @f4 0x1429c3ee0
namespace f4m_1429c3ee0 {
extern float DAT_1458e36b8;
extern float DAT_142c494e8;
extern float DAT_1458e36c4;

void FUN_1429c3ee0()
{
	DAT_1458e36c4 = DAT_142c494e8 * DAT_1458e36b8;
}
}   // namespace f4m_1429c3ee0

// @f4 0x1429c3f00
namespace f4m_1429c3f00 {
extern float DAT_1436e3760;
extern float DAT_1458e36b8;

void FUN_1429c3f00()
{
    DAT_1458e36b8 = DAT_1436e3760;
}
}   // namespace f4m_1429c3f00

// @f4 0x1429c3f20
namespace f4m_1429c3f20 {
extern unsigned char DAT_1458e36d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c3f20()
{
	FUN_1414a5bf0(DAT_1458e36d0, 0);
}
}   // namespace f4m_1429c3f20

// @f4 0x1429c3f30
namespace f4m_1429c3f30 {
extern float DAT_1458e36c4;
extern float DAT_1458e36c8;

void FUN_1429c3f30()
{
    DAT_1458e36c8 = DAT_1458e36c4;
}
}   // namespace f4m_1429c3f30

// @f4 0x1429c3f50
namespace f4m_1429c3f50 {
extern float DAT_1458e36b8;
extern float DAT_1458e36bc;

void FUN_1429c3f50()
{
    DAT_1458e36bc = DAT_1458e36b8;
}
}   // namespace f4m_1429c3f50

// @f4 0x1429c3f70
namespace f4m_1429c3f70 {
extern float DAT_1458e36b8;
extern float DAT_1458e36c0;

void FUN_1429c3f70()
{
    DAT_1458e36c0 = DAT_1458e36b8;
}
}   // namespace f4m_1429c3f70

// @f4 0x1429c3f90
namespace f4m_1429c3f90 {
extern void* DAT_1436e37b0;
extern void* DAT_142c78508[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b641a0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c3f90()
{
	FUN_140151bd0(0x2e, &DAT_1436e37b0);
	DAT_1436e37b0 = DAT_142c78508;
	FUN_142936bcc(FUN_142b641a0);
}
}   // namespace f4m_1429c3f90

// @f4 0x1429c3fc0
namespace f4m_1429c3fc0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e3898[];
void FUN_1400240b0();
void FUN_142b641d0();
int FUN_142936bcc(void (*callback)());

// src: string iLevItemLevelDifferenceMax; registers the game setting and its exit handler.
int RegisterILevItemLevelDifferenceMax() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e3898);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b641d0);
}
}   // namespace f4m_1429c3fc0
