// src/f4staging/f4blk_142a50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a55310
namespace f4m_142a55310 {
extern float DAT_143734554;
extern float DAT_145a0133c;

float FUN_142a55310()
{
    DAT_145a0133c = 1.0f / DAT_143734554;
    return 1.0f / DAT_143734554;
}
}   // namespace f4m_142a55310

// @f4 0x142a55330
namespace f4m_142a55330 {
extern float DAT_145a01334;
extern float DAT_145a01338;

void FUN_142a55330()
{
    DAT_145a01338 = DAT_145a01334;
}
}   // namespace f4m_142a55330

// @f4 0x142a55350
namespace f4m_142a55350 {
extern float DAT_145a01328;
extern float DAT_145a0132c;

void FUN_142a55350()
{
    DAT_145a0132c = DAT_145a01328;
}
}   // namespace f4m_142a55350

// @f4 0x142a55370
namespace f4m_142a55370 {
extern float DAT_145a01328;
extern float DAT_145a01330;

void FUN_142a55370()
{
    DAT_145a01330 = DAT_145a01328;
}
}   // namespace f4m_142a55370

// @f4 0x142a55390
namespace f4m_142a55390 {
extern float DAT_145a0133c;
extern float DAT_145a01350;
extern float DAT_145a01354;
extern float DAT_145a01358;

void FUN_142a55390()
{
	DAT_145a01350 = DAT_145a0133c;
	DAT_145a01354 = DAT_145a0133c;
	DAT_145a01358 = DAT_145a0133c;
}
}   // namespace f4m_142a55390

// @f4 0x142a553c0
namespace f4m_142a553c0 {
extern float DAT_143734554;
extern float DAT_145a01340;
extern float DAT_145a01344;
extern float DAT_145a01348;

void FUN_142a553c0()
{
	DAT_145a01340 = DAT_143734554;
	DAT_145a01344 = DAT_143734554;
	DAT_145a01348 = DAT_143734554;
}
}   // namespace f4m_142a553c0

// @f4 0x142a553f0
namespace f4m_142a553f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb7ee0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a553f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb7ee0);
}
}   // namespace f4m_142a553f0

// @f4 0x142a55420
namespace f4m_142a55420 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a55420(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a55420

// @f4 0x142a55430
namespace f4m_142a55430 {
extern uint8_t DAT_142bb7f40;
void* FUN_142936bcc(void*);

void* FUN_142a55430(void) {
    return FUN_142936bcc(&DAT_142bb7f40);
}
}   // namespace f4m_142a55430

// @f4 0x142a55440
namespace f4m_142a55440 {
extern uint8_t DAT_142bb7f50;
void* FUN_142936bcc(void*);

void* FUN_142a55440(void) {
    return FUN_142936bcc(&DAT_142bb7f50);
}
}   // namespace f4m_142a55440

// @f4 0x142a55450
namespace f4m_142a55450 {
extern uint8_t DAT_142bb7f60;
void* FUN_142936bcc(void*);

void* FUN_142a55450(void) {
    return FUN_142936bcc(&DAT_142bb7f60);
}
}   // namespace f4m_142a55450

// @f4 0x142a55460
namespace f4m_142a55460 {
extern float DAT_145a01364;
extern float DAT_142c494e8;
extern float DAT_145a01378;

void FUN_142a55460()
{
	DAT_145a01378 = DAT_142c494e8 * DAT_145a01364;
}
}   // namespace f4m_142a55460

// @f4 0x142a55480
namespace f4m_142a55480 {
extern float DAT_143734690;
extern float DAT_145a01364;

void FUN_142a55480()
{
    DAT_145a01364 = DAT_143734690;
}
}   // namespace f4m_142a55480

// @f4 0x142a554a0
namespace f4m_142a554a0 {
extern unsigned char DAT_145a01368[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a554a0()
{
	FUN_1414a5bf0(DAT_145a01368, 0);
}
}   // namespace f4m_142a554a0

// @f4 0x142a554b0
namespace f4m_142a554b0 {
extern float DAT_1437346c4;
extern float DAT_145a01380;

float FUN_142a554b0()
{
    DAT_145a01380 = 1.0f / DAT_1437346c4;
    return 1.0f / DAT_1437346c4;
}
}   // namespace f4m_142a554b0

// @f4 0x142a554d0
namespace f4m_142a554d0 {
extern float DAT_145a01378;
extern float DAT_145a0137c;

void FUN_142a554d0()
{
    DAT_145a0137c = DAT_145a01378;
}
}   // namespace f4m_142a554d0

// @f4 0x142a554f0
namespace f4m_142a554f0 {
extern float DAT_145a01364;
extern float DAT_145a01370;

void FUN_142a554f0()
{
    DAT_145a01370 = DAT_145a01364;
}
}   // namespace f4m_142a554f0

// @f4 0x142a55510
namespace f4m_142a55510 {
extern float DAT_145a01364;
extern float DAT_145a01374;

void FUN_142a55510()
{
    DAT_145a01374 = DAT_145a01364;
}
}   // namespace f4m_142a55510

// @f4 0x142a55530
namespace f4m_142a55530 {
extern unsigned char DAT_145a01388[];
extern unsigned char DAT_145a01398[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb7f70();

void FUN_142a55530()
{
    FUN_141b10fd0(DAT_145a01388);
    FUN_141b10d00(DAT_145a01398);
    FUN_142936bcc(FUN_142bb7f70);
}
}   // namespace f4m_142a55530

// @f4 0x142a55560
namespace f4m_142a55560 {
extern uint8_t DAT_142bb7fd0;
void* FUN_142936bcc(void*);

void* FUN_142a55560(void) {
    return FUN_142936bcc(&DAT_142bb7fd0);
}
}   // namespace f4m_142a55560

// @f4 0x142a55570
namespace f4m_142a55570 {
extern float DAT_145a01380;
extern float DAT_145a013b0;
extern float DAT_145a013b4;
extern float DAT_145a013b8;

void FUN_142a55570()
{
	DAT_145a013b0 = DAT_145a01380;
	DAT_145a013b4 = DAT_145a01380;
	DAT_145a013b8 = DAT_145a01380;
}
}   // namespace f4m_142a55570

// @f4 0x142a555a0
namespace f4m_142a555a0 {
extern float DAT_1437346c4;
extern float DAT_145a013a0;
extern float DAT_145a013a4;
extern float DAT_145a013a8;

void FUN_142a555a0()
{
	DAT_145a013a0 = DAT_1437346c4;
	DAT_145a013a4 = DAT_1437346c4;
	DAT_145a013a8 = DAT_1437346c4;
}
}   // namespace f4m_142a555a0

// @f4 0x142a555d0
namespace f4m_142a555d0 {
extern unsigned char DAT_145a014d8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb7fe0();

void FUN_142a555d0()
{
    FUN_1402d1b70(DAT_145a014d8, "ActionGunChange_DO", 6, "The action sent when the player is switching weapons.");
    FUN_142936bcc(FUN_142bb7fe0);
}
}   // namespace f4m_142a555d0

// @f4 0x142a55610
namespace f4m_142a55610 {
extern unsigned char DAT_145a01468[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb7ff0();

void FUN_142a55610()
{
    FUN_1402d1b70(DAT_145a01468, "ActionSwimStart_DO", 6, "The action sent when an actor should start swimming.");
    FUN_142936bcc(FUN_142bb7ff0);
}
}   // namespace f4m_142a55610

// @f4 0x142a55650
namespace f4m_142a55650 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition DAT_145a014a0;

void FUN_1402d1b70(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                   const char* description);
void FUN_142bb8000();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a55650()
{
    FUN_1402d1b70(&DAT_145a014a0, "ActionSwimStop_DO", 6,
                   "The action sent when an actor should stop swimming.");
    return FUN_142936bcc(FUN_142bb8000);
}
}   // namespace f4m_142a55650

// @f4 0x142a55690
namespace f4m_142a55690 {
extern unsigned char DAT_145a01510[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb8010();

void FUN_142a55690()
{
    FUN_1402d1b70(DAT_145a01510, "Chargen3rdPersonCamera_DO", 4, "This keyword is used to ignore user input data for the 3rd person camera. (0=normal, any other value=skip user data)");
    FUN_142936bcc(FUN_142bb8010);
}
}   // namespace f4m_142a55690

// @f4 0x142a556d0
namespace f4m_142a556d0 {
extern unsigned char DAT_145a015f0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb8020();

void FUN_142a556d0()
{
    FUN_1402d1b70(DAT_145a015f0, "JumpHeighModifyingActorValueDO", 0x62, "Multiplies the actor's jump height");
    FUN_142936bcc(FUN_142bb8020);
}
}   // namespace f4m_142a556d0

// @f4 0x142a55710
namespace f4m_142a55710 {
extern unsigned char DAT_145a013c0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb8030();

void FUN_142a55710()
{
    FUN_1402d1b70(DAT_145a013c0, "KeywordActorTypeDog_DO", 4, "This identifies an actor that is a dog.");
    FUN_142936bcc(FUN_142bb8030);
}
}   // namespace f4m_142a55710

// @f4 0x142a55750
namespace f4m_142a55750 {
extern unsigned char DAT_145a01430[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb8040();

void FUN_142a55750()
{
    FUN_1402d1b70(DAT_145a01430, "KeywordPlayerCanStimpak", 4, "This identifies an actor that can get a stimpak from the player when in bleedout.");
    FUN_142936bcc(FUN_142bb8040);
}
}   // namespace f4m_142a55750

// @f4 0x142a55790
namespace f4m_142a55790 {
extern unsigned char DAT_145a015b8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb8050();

void FUN_142a55790()
{
    FUN_1402d1b70(DAT_145a015b8, "KeywordRoboticsExpertCommandMode_DO", 4, "This actor is in Robotics Expert Command Mode.");
    FUN_142936bcc(FUN_142bb8050);
}
}   // namespace f4m_142a55790

// @f4 0x142a557d0
namespace f4m_142a557d0 {
extern unsigned char DAT_145a013f8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb8060();

void FUN_142a557d0()
{
    FUN_1402d1b70(DAT_145a013f8, "NoPathFailureWarping_DO", 4, "This disables path failure warping.");
    FUN_142936bcc(FUN_142bb8060);
}
}   // namespace f4m_142a557d0

// @f4 0x142a55810
namespace f4m_142a55810 {
extern unsigned char DAT_145a01548[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb8070();

void FUN_142a55810()
{
    FUN_1402d1b70(DAT_145a01548, "PerkGrenadeTrajectoryObject_DO", 0x24, "The object used for the grenade trajectory perk");
    FUN_142936bcc(FUN_142bb8070);
}
}   // namespace f4m_142a55810

// @f4 0x142a55850
namespace f4m_142a55850 {
extern unsigned char DAT_145a01580[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb8080();

void FUN_142a55850()
{
    FUN_1402d1b70(DAT_145a01580, "PerkGrenadeTrajectoryShader_DO", 0x58, "The effect shader used for the grenade trajectory perk");
    FUN_142936bcc(FUN_142bb8080);
}
}   // namespace f4m_142a55850

// @f4 0x142a55900
namespace f4m_142a55900 {
extern float DAT_145a0163c;
extern float DAT_142c494e8;
extern float DAT_145a01650;

void FUN_142a55900()
{
	DAT_145a01650 = DAT_142c494e8 * DAT_145a0163c;
}
}   // namespace f4m_142a55900

// @f4 0x142a55920
namespace f4m_142a55920 {
extern float DAT_143734840;
extern float DAT_145a0163c;

void FUN_142a55920()
{
    DAT_145a0163c = DAT_143734840;
}
}   // namespace f4m_142a55920

// @f4 0x142a55940
namespace f4m_142a55940 {
extern unsigned char DAT_145a01640[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a55940()
{
	FUN_1414a5bf0(DAT_145a01640, 0);
}
}   // namespace f4m_142a55940

// @f4 0x142a55950
namespace f4m_142a55950 {
extern float DAT_143734874;
extern float DAT_145a01658;

float FUN_142a55950()
{
    DAT_145a01658 = 1.0f / DAT_143734874;
    return 1.0f / DAT_143734874;
}
}   // namespace f4m_142a55950

// @f4 0x142a55970
namespace f4m_142a55970 {
extern float DAT_145a01650;
extern float DAT_145a01654;

void FUN_142a55970()
{
    DAT_145a01654 = DAT_145a01650;
}
}   // namespace f4m_142a55970

// @f4 0x142a55990
namespace f4m_142a55990 {
extern float DAT_145a0163c;
extern float DAT_145a01648;

void FUN_142a55990()
{
    DAT_145a01648 = DAT_145a0163c;
}
}   // namespace f4m_142a55990

// @f4 0x142a559b0
namespace f4m_142a559b0 {
extern float DAT_145a0163c;
extern float DAT_145a0164c;

void FUN_142a559b0()
{
    DAT_145a0164c = DAT_145a0163c;
}
}   // namespace f4m_142a559b0

// @f4 0x142a559d0
namespace f4m_142a559d0 {
extern void* DAT_143734878;
extern void* DAT_142cecd28[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142bb8120();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a559d0()
{
	FUN_140151bd0(0x62, &DAT_143734878);
	DAT_143734878 = DAT_142cecd28;
	FUN_142936bcc(FUN_142bb8120);
}
}   // namespace f4m_142a559d0

// @f4 0x142a55a00
namespace f4m_142a55a00 {
extern float DAT_145a01658;
extern float DAT_145a01670;
extern float DAT_145a01674;
extern float DAT_145a01678;

void FUN_142a55a00()
{
	DAT_145a01670 = DAT_145a01658;
	DAT_145a01674 = DAT_145a01658;
	DAT_145a01678 = DAT_145a01658;
}
}   // namespace f4m_142a55a00

// @f4 0x142a55a30
namespace f4m_142a55a30 {
extern float DAT_143734874;
extern float DAT_145a01660;
extern float DAT_145a01664;
extern float DAT_145a01668;

void FUN_142a55a30()
{
	DAT_145a01660 = DAT_143734874;
	DAT_145a01664 = DAT_143734874;
	DAT_145a01668 = DAT_143734874;
}
}   // namespace f4m_142a55a30

// @f4 0x142a55a60
namespace f4m_142a55a60 {
extern uint8_t DAT_142bb8150;
void* FUN_142936bcc(void*);

void* FUN_142a55a60(void) {
    return FUN_142936bcc(&DAT_142bb8150);
}
}   // namespace f4m_142a55a60

// @f4 0x142a55a70
namespace f4m_142a55a70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb8160();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a55a70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb8160);
}
}   // namespace f4m_142a55a70

// @f4 0x142a55aa0
namespace f4m_142a55aa0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a55aa0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a55aa0

// @f4 0x142a55ab0
namespace f4m_142a55ab0 {
extern uint8_t DAT_142bb81c0;
void* FUN_142936bcc(void*);

void* FUN_142a55ab0(void) {
    return FUN_142936bcc(&DAT_142bb81c0);
}
}   // namespace f4m_142a55ab0

// @f4 0x142a55ac0
namespace f4m_142a55ac0 {
extern uint8_t DAT_142bb81d0;
void* FUN_142936bcc(void*);

void* FUN_142a55ac0(void) {
    return FUN_142936bcc(&DAT_142bb81d0);
}
}   // namespace f4m_142a55ac0

// @f4 0x142a55ad0
namespace f4m_142a55ad0 {
extern uint8_t DAT_142bb81e0;
void* FUN_142936bcc(void*);

void* FUN_142a55ad0(void) {
    return FUN_142936bcc(&DAT_142bb81e0);
}
}   // namespace f4m_142a55ad0

// @f4 0x142a55ae0
namespace f4m_142a55ae0 {
extern uint8_t DAT_142bb81f0;
void* FUN_142936bcc(void*);

void* FUN_142a55ae0(void) {
    return FUN_142936bcc(&DAT_142bb81f0);
}
}   // namespace f4m_142a55ae0

// @f4 0x142a55af0
namespace f4m_142a55af0 {
extern float DAT_145a01684;
extern float DAT_142c494e8;
extern float DAT_145a01680;

void FUN_142a55af0()
{
	DAT_145a01680 = DAT_142c494e8 * DAT_145a01684;
}
}   // namespace f4m_142a55af0

// @f4 0x142a55b10
namespace f4m_142a55b10 {
extern float DAT_143734cc0;
extern float DAT_145a01684;

void FUN_142a55b10()
{
    DAT_145a01684 = DAT_143734cc0;
}
}   // namespace f4m_142a55b10

// @f4 0x142a55b30
namespace f4m_142a55b30 {
extern unsigned char DAT_145a01690[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a55b30()
{
	FUN_1414a5bf0(DAT_145a01690, 0);
}
}   // namespace f4m_142a55b30

// @f4 0x142a55b40
namespace f4m_142a55b40 {
extern float DAT_143734cf4;
extern float DAT_145a016a0;

// Start-up initialiser: stores the reciprocal of a tuning value.
void FUN_142a55b40()
{
    DAT_145a016a0 = 1.0f / DAT_143734cf4;
}
}   // namespace f4m_142a55b40

// @f4 0x142a55b60
namespace f4m_142a55b60 {
extern float DAT_145a01680;
extern float DAT_145a0169c;

void FUN_142a55b60()
{
    DAT_145a0169c = DAT_145a01680;
}
}   // namespace f4m_142a55b60

// @f4 0x142a55b80
namespace f4m_142a55b80 {
extern float DAT_145a01680;
extern float DAT_145a01688;

void FUN_142a55b80()
{
    DAT_145a01688 = DAT_145a01680;
}
}   // namespace f4m_142a55b80

// @f4 0x142a55ba0
namespace f4m_142a55ba0 {
extern float DAT_145a01684;
extern float DAT_145a0168c;

void FUN_142a55ba0()
{
    DAT_145a0168c = DAT_145a01684;
}
}   // namespace f4m_142a55ba0

// @f4 0x142a55bc0
namespace f4m_142a55bc0 {
extern float DAT_145a01684;
extern float DAT_145a01698;

void FUN_142a55bc0()
{
    DAT_145a01698 = DAT_145a01684;
}
}   // namespace f4m_142a55bc0

// @f4 0x142a55be0
namespace f4m_142a55be0 {
extern float DAT_145a016a0;
extern float DAT_145a016c0;
extern float DAT_145a016c4;
extern float DAT_145a016c8;

void FUN_142a55be0()
{
	DAT_145a016c0 = DAT_145a016a0;
	DAT_145a016c4 = DAT_145a016a0;
	DAT_145a016c8 = DAT_145a016a0;
}
}   // namespace f4m_142a55be0

// @f4 0x142a55c10
namespace f4m_142a55c10 {
extern float DAT_143734cf4;
extern float DAT_145a016b0;
extern float DAT_145a016b4;
extern float DAT_145a016b8;

void FUN_142a55c10()
{
	DAT_145a016b0 = DAT_143734cf4;
	DAT_145a016b4 = DAT_143734cf4;
	DAT_145a016b8 = DAT_143734cf4;
}
}   // namespace f4m_142a55c10

// @f4 0x142a55c40
namespace f4m_142a55c40 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb8200();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a55c40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb8200);
}
}   // namespace f4m_142a55c40

// @f4 0x142a55c70
namespace f4m_142a55c70 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a55c70(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a55c70

// @f4 0x142a55c80
namespace f4m_142a55c80 {
extern uint8_t DAT_142bb8260;
void* FUN_142936bcc(void*);

void* FUN_142a55c80(void) {
    return FUN_142936bcc(&DAT_142bb8260);
}
}   // namespace f4m_142a55c80

// @f4 0x142a55c90
namespace f4m_142a55c90 {
extern uint8_t DAT_142bb8270;
void* FUN_142936bcc(void*);

void* FUN_142a55c90(void) {
    return FUN_142936bcc(&DAT_142bb8270);
}
}   // namespace f4m_142a55c90

// @f4 0x142a55ca0
namespace f4m_142a55ca0 {
extern uint8_t DAT_142bb8280;
void* FUN_142936bcc(void*);

void* FUN_142a55ca0(void) {
    return FUN_142936bcc(&DAT_142bb8280);
}
}   // namespace f4m_142a55ca0

// @f4 0x142a55cb0
namespace f4m_142a55cb0 {
extern float DAT_145a016d8;
extern float DAT_142c494e8;
extern float DAT_145a016e4;

void FUN_142a55cb0()
{
	DAT_145a016e4 = DAT_142c494e8 * DAT_145a016d8;
}
}   // namespace f4m_142a55cb0

// @f4 0x142a55cd0
namespace f4m_142a55cd0 {
extern float DAT_143734cf8;
extern float DAT_145a016d8;

void FUN_142a55cd0()
{
    DAT_145a016d8 = DAT_143734cf8;
}
}   // namespace f4m_142a55cd0

// @f4 0x142a55cf0
namespace f4m_142a55cf0 {
extern unsigned char DAT_145a016d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a55cf0()
{
	FUN_1414a5bf0(DAT_145a016d0, 0);
}
}   // namespace f4m_142a55cf0

// @f4 0x142a55d00
namespace f4m_142a55d00 {
extern float DAT_143734d2c;
extern float DAT_145a016ec;

float FUN_142a55d00()
{
    DAT_145a016ec = 1.0f / DAT_143734d2c;
    return 1.0f / DAT_143734d2c;
}
}   // namespace f4m_142a55d00

// @f4 0x142a55d20
namespace f4m_142a55d20 {
extern float DAT_145a016e4;
extern float DAT_145a016e8;

void FUN_142a55d20()
{
    DAT_145a016e8 = DAT_145a016e4;
}
}   // namespace f4m_142a55d20

// @f4 0x142a55d40
namespace f4m_142a55d40 {
extern float DAT_145a016d8;
extern float DAT_145a016dc;

void FUN_142a55d40()
{
    DAT_145a016dc = DAT_145a016d8;
}
}   // namespace f4m_142a55d40

// @f4 0x142a55d60
namespace f4m_142a55d60 {
extern float DAT_145a016d8;
extern float DAT_145a016e0;

void FUN_142a55d60()
{
    DAT_145a016e0 = DAT_145a016d8;
}
}   // namespace f4m_142a55d60

// @f4 0x142a55f00
namespace f4m_142a55f00 {
extern float DAT_145a016ec;
extern float DAT_145a01700;
extern float DAT_145a01704;
extern float DAT_145a01708;

void FUN_142a55f00()
{
	DAT_145a01700 = DAT_145a016ec;
	DAT_145a01704 = DAT_145a016ec;
	DAT_145a01708 = DAT_145a016ec;
}
}   // namespace f4m_142a55f00

// @f4 0x142a55f30
namespace f4m_142a55f30 {
extern float DAT_143734d2c;
extern float DAT_145a016f0;
extern float DAT_145a016f4;
extern float DAT_145a016f8;

void FUN_142a55f30()
{
	DAT_145a016f0 = DAT_143734d2c;
	DAT_145a016f4 = DAT_143734d2c;
	DAT_145a016f8 = DAT_143734d2c;
}
}   // namespace f4m_142a55f30

// @f4 0x142a55f60
namespace f4m_142a55f60 {
extern uint8_t DAT_142bb8390;
void* FUN_142936bcc(void*);

void* FUN_142a55f60(void) {
    return FUN_142936bcc(&DAT_142bb8390);
}
}   // namespace f4m_142a55f60

// @f4 0x142a55f70
namespace f4m_142a55f70 {
extern uint8_t DAT_142bb83a0;
void* FUN_142936bcc(void*);

void* FUN_142a55f70(void) {
    return FUN_142936bcc(&DAT_142bb83a0);
}
}   // namespace f4m_142a55f70

// @f4 0x142a55f80
namespace f4m_142a55f80 {
extern uint8_t DAT_142bb83b0;
void* FUN_142936bcc(void*);

void* FUN_142a55f80(void) {
    return FUN_142936bcc(&DAT_142bb83b0);
}
}   // namespace f4m_142a55f80

// @f4 0x142a55f90
namespace f4m_142a55f90 {
extern uint8_t DAT_142bb83c0;
void* FUN_142936bcc(void*);

void* FUN_142a55f90(void) {
    return FUN_142936bcc(&DAT_142bb83c0);
}
}   // namespace f4m_142a55f90

// @f4 0x142a55fa0
namespace f4m_142a55fa0 {
extern unsigned char DAT_145a01718[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a55fa0()
{
	FUN_1414a5bf0(DAT_145a01718, 0);
}
}   // namespace f4m_142a55fa0

// @f4 0x142a55fb0
namespace f4m_142a55fb0 {
extern uint8_t DAT_142bb83d0;
void* FUN_142936bcc(void*);

void* FUN_142a55fb0(void) {
    return FUN_142936bcc(&DAT_142bb83d0);
}
}   // namespace f4m_142a55fb0

// @f4 0x142a55fc0
namespace f4m_142a55fc0 {
extern uint8_t DAT_142bb83e0;
void* FUN_142936bcc(void*);

void* FUN_142a55fc0(void) {
    return FUN_142936bcc(&DAT_142bb83e0);
}
}   // namespace f4m_142a55fc0

// @f4 0x142a55fd0
namespace f4m_142a55fd0 {
extern uint8_t DAT_142bb83f0;
void* FUN_142936bcc(void*);

void* FUN_142a55fd0(void) {
    return FUN_142936bcc(&DAT_142bb83f0);
}
}   // namespace f4m_142a55fd0

// @f4 0x142a55fe0
namespace f4m_142a55fe0 {
extern uint8_t DAT_142bb8400;
void* FUN_142936bcc(void*);

void* FUN_142a55fe0(void) {
    return FUN_142936bcc(&DAT_142bb8400);
}
}   // namespace f4m_142a55fe0

// @f4 0x142a55ff0
namespace f4m_142a55ff0 {
extern float DAT_145a01728;
extern float DAT_142c494e8;
extern float DAT_145a01734;

void FUN_142a55ff0()
{
	DAT_145a01734 = DAT_142c494e8 * DAT_145a01728;
}
}   // namespace f4m_142a55ff0
