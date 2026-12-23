// src/f4staging/f4blk_1429b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429b3010
namespace f4m_1429b3010 {
extern unsigned char DAT_1458dec48[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b080();

void FUN_1429b3010()
{
    FUN_1402d1b70(DAT_1458dec48, "PowerArmorBatteryLevelDepleted_DO", 0x84, "Sound played when the battery charge is completely depleted");
    FUN_142936bcc(FUN_142b5b080);
}
}   // namespace f4m_1429b3010

// @f4 0x1429b3050
namespace f4m_1429b3050 {
extern unsigned char DAT_1458debd8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b090();

void FUN_1429b3050()
{
    FUN_1402d1b70(DAT_1458debd8, "PowerArmorBatteryDrainSound_DO", 0x84, "Sound played when the battery charge begins to drain");
    FUN_142936bcc(FUN_142b5b090);
}
}   // namespace f4m_1429b3050

// @f4 0x1429b3090
namespace f4m_1429b3090 {
extern unsigned char DAT_1458de8c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b0a0();

void FUN_1429b3090()
{
    FUN_1402d1b70(DAT_1458de8c8, "PowerArmorBatteryKeyword_DO", 4, "Keyword used to identify power armor battery misc objects");
    FUN_142936bcc(FUN_142b5b0a0);
}
}   // namespace f4m_1429b3090

// @f4 0x1429b30d0
namespace f4m_1429b30d0 {
extern unsigned char DAT_1458dec10[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b0b0();

void FUN_1429b30d0()
{
    FUN_1402d1b70(DAT_1458dec10, "PowerArmorBatteryLevelMaximumSound_DO", 0x84, "Sound played when the battery charge reaches its maximum");
    FUN_142936bcc(FUN_142b5b0b0);
}
}   // namespace f4m_1429b30d0

// @f4 0x1429b3110
namespace f4m_1429b3110 {
extern unsigned char DAT_1458deba0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b0c0();

void FUN_1429b3110()
{
    FUN_1402d1b70(DAT_1458deba0, "PowerArmorBatteryRechargeSound_DO", 0x84, "Sound played when the battery charge begins to recharge");
    FUN_142936bcc(FUN_142b5b0c0);
}
}   // namespace f4m_1429b3110

// @f4 0x1429b3150
namespace f4m_1429b3150 {
extern unsigned char DAT_1458dee08[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b0d0();

void FUN_1429b3150()
{
    FUN_1402d1b70(DAT_1458dee08, "PowerArmorCombatStyle_DO", 0x53, "Combat style used by all actors while they are inside power armor");
    FUN_142936bcc(FUN_142b5b0d0);
}
}   // namespace f4m_1429b3150

// @f4 0x1429b3190
namespace f4m_1429b3190 {
extern unsigned char DAT_1458deac0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b0e0();

void FUN_1429b3190()
{
    FUN_1402d1b70(DAT_1458deac0, "PowerArmorCoreCountdownSound_DO", 0x84, "Sound played with each passing second of the core ejection sequence countdown");
    FUN_142936bcc(FUN_142b5b0e0);
}
}   // namespace f4m_1429b3190

// @f4 0x1429b31d0
namespace f4m_1429b31d0 {
extern unsigned char DAT_1458dea88[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b0f0();

void FUN_1429b31d0()
{
    FUN_1402d1b70(DAT_1458dea88, "PowerArmorCoreEjectCountdownStartSound_DO", 0x84, "Sound played when battery health has reached zero and the core ejection sequence has started");
    FUN_142936bcc(FUN_142b5b0f0);
}
}   // namespace f4m_1429b31d0

// @f4 0x1429b3210
namespace f4m_1429b3210 {
extern unsigned char DAT_1458deaf8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b100();

void FUN_1429b3210()
{
    FUN_1402d1b70(DAT_1458deaf8, "PowerArmorCoreEjectSound_DO", 0x84, "Sound played when fusion core is actually ejected");
    FUN_142936bcc(FUN_142b5b100);
}
}   // namespace f4m_1429b3210

// @f4 0x1429b3250
namespace f4m_1429b3250 {
extern float DAT_1458de870;
extern float DAT_142c494e8;
extern float DAT_1458de87c;

void FUN_1429b3250()
{
	DAT_1458de87c = DAT_142c494e8 * DAT_1458de870;
}
}   // namespace f4m_1429b3250

// @f4 0x1429b3270
namespace f4m_1429b3270 {
extern float DAT_1436da6e0;
extern float DAT_1458de870;

void FUN_1429b3270()
{
    DAT_1458de870 = DAT_1436da6e0;
}
}   // namespace f4m_1429b3270

// @f4 0x1429b3290
namespace f4m_1429b3290 {
extern unsigned char DAT_1458dee40[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b110();

void FUN_1429b3290()
{
    FUN_1402d1b70(DAT_1458dee40, "PowerArmorDefaultBatteryObject_DO", 0x2c, "Default power armor battery object");
    FUN_142936bcc(FUN_142b5b110);
}
}   // namespace f4m_1429b3290

// @f4 0x1429b32d0
namespace f4m_1429b32d0 {
extern unsigned char DAT_1458ded28[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b120();

void FUN_1429b32d0()
{
    FUN_1402d1b70(DAT_1458ded28, "PowerArmorDefaultFrameArmor_DO", 0x1d, "Default power armor frame armor object");
    FUN_142936bcc(FUN_142b5b120);
}
}   // namespace f4m_1429b32d0

// @f4 0x1429b3310
namespace f4m_1429b3310 {
extern unsigned char DAT_1458ded60[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b130();

void FUN_1429b3310()
{
    FUN_1402d1b70(DAT_1458ded60, "PowerArmorDefaultFrameFurniture_DO", 0x2a, "default empty frame furniture");
    FUN_142936bcc(FUN_142b5b130);
}
}   // namespace f4m_1429b3310

// @f4 0x1429b3350
namespace f4m_1429b3350 {
extern unsigned char DAT_1458de888[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429b3350()
{
	FUN_1414a5bf0(DAT_1458de888, 0);
}
}   // namespace f4m_1429b3350

// @f4 0x1429b3360
namespace f4m_1429b3360 {
extern unsigned char DAT_1458de9a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b140();

void FUN_1429b3360()
{
    FUN_1402d1b70(DAT_1458de9a8, "PowerArmorFrameKeyword_DO", 4, "Keyword necessary on base power armor frame armor objects");
    FUN_142936bcc(FUN_142b5b140);
}
}   // namespace f4m_1429b3360

// @f4 0x1429b33a0
namespace f4m_1429b33a0 {
extern unsigned char DAT_1458de900[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b150();

void FUN_1429b33a0()
{
    FUN_1402d1b70(DAT_1458de900, "PowerArmorKeyword_DO", 4, "Keyword present on furniture that when activated causes a special race swap to occur on the activator");
    FUN_142936bcc(FUN_142b5b150);
}
}   // namespace f4m_1429b33a0

// @f4 0x1429b33e0
namespace f4m_1429b33e0 {
extern unsigned char DAT_1458deeb0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b160();

void FUN_1429b33e0()
{
    FUN_1402d1b70(DAT_1458deeb0, "PowerArmorFusionCoreLaunchPerk_DO", 0x5f, "Perk that allows the player to fire the fusion core out the back of his power armor like a weapon");
    FUN_142936bcc(FUN_142b5b160);
}
}   // namespace f4m_1429b33e0

// @f4 0x1429b3420
namespace f4m_1429b3420 {
extern unsigned char DAT_1458deee8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b170();

void FUN_1429b3420()
{
    FUN_1402d1b70(DAT_1458deee8, "PowerArmorFusionCoreLaunchWeapon_DO", 0x2b, "Weapon used to fire the fusion core out of the back of the power armor");
    FUN_142936bcc(FUN_142b5b170);
}
}   // namespace f4m_1429b3420

// @f4 0x1429b3460
namespace f4m_1429b3460 {
extern unsigned char DAT_1458dec80[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b180();

void FUN_1429b3460()
{
    FUN_1402d1b70(DAT_1458dec80, "PowerArmorInteriorHumSound_DO", 0x84, "Looping sound played while in 1st person in power armor");
    FUN_142936bcc(FUN_142b5b180);
}
}   // namespace f4m_1429b3460

// @f4 0x1429b34a0
namespace f4m_1429b34a0 {
extern unsigned char DAT_1458dee78[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b190();

void FUN_1429b34a0()
{
    FUN_1402d1b70(DAT_1458dee78, "PowerArmorInteriorSoundCategorySnapshot_DO", 0x98, "Sound category snapshot applied when in 1st person in power armor");
    FUN_142936bcc(FUN_142b5b190);
}
}   // namespace f4m_1429b34a0

// @f4 0x1429b34e0
namespace f4m_1429b34e0 {
extern unsigned char DAT_1458dedd0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b1a0();

void FUN_1429b34e0()
{
    FUN_1402d1b70(DAT_1458dedd0, "PipboyLightOverride_DO", 0x22, "Light used instead of the pipboy light if the PipboyLightOverrideKeyword is present. Used for power armor helmet light");
    FUN_142936bcc(FUN_142b5b1a0);
}
}   // namespace f4m_1429b34e0

// @f4 0x1429b3520
namespace f4m_1429b3520 {
extern unsigned char DAT_1458de938[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b1b0();

void FUN_1429b3520()
{
    FUN_1402d1b70(DAT_1458de938, "PipboyLightOverrideKeyword_DO", 4, "Keyword that if present on an actor specifies the actor uses the pipboy override light");
    FUN_142936bcc(FUN_142b5b1b0);
}
}   // namespace f4m_1429b3520

// @f4 0x1429b3560
namespace f4m_1429b3560 {
extern unsigned char DAT_1458de890[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b1c0();

void FUN_1429b3560()
{
    FUN_1402d1b70(DAT_1458de890, "PowerArmorLinkedFurnitureKeyword_DO", 4, "Keyword that marks the link from an actor to the power armor furniture they are using or will use");
    FUN_142936bcc(FUN_142b5b1c0);
}
}   // namespace f4m_1429b3560

// @f4 0x1429b35a0
namespace f4m_1429b35a0 {
extern unsigned char DAT_1458decf0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b1d0();

void FUN_1429b35a0()
{
    FUN_1402d1b70(DAT_1458decf0, "PowerArmorRace_DO", 0x11, "Race used for visuals for actors when they are in power armor");
    FUN_142936bcc(FUN_142b5b1d0);
}
}   // namespace f4m_1429b35a0

// @f4 0x1429b35e0
namespace f4m_1429b35e0 {
extern unsigned char DAT_1458deb30[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b1e0();

void FUN_1429b35e0()
{
    FUN_1402d1b70(DAT_1458deb30, "PowerArmorPowerDownSound_DO", 0x84, "Sound played after the core has ejected as the armor begins to grind to a halt");
    FUN_142936bcc(FUN_142b5b1e0);
}
}   // namespace f4m_1429b35e0

// @f4 0x1429b3620
namespace f4m_1429b3620 {
extern unsigned char DAT_1458dea18[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b1f0();

void FUN_1429b3620()
{
    FUN_1402d1b70(DAT_1458dea18, "PowerArmorPreventArmorDamageKeyword_DO", 4, "If this keyword is present on an actor, power armor they wear will never take damage");
    FUN_142936bcc(FUN_142b5b1f0);
}
}   // namespace f4m_1429b3620

// @f4 0x1429b3660
namespace f4m_1429b3660 {
extern unsigned char DAT_1458de9e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b200();

void FUN_1429b3660()
{
    FUN_1402d1b70(DAT_1458de9e0, "PowerArmorPreventCoreStealingKeyword_DO", 4, "If this keyword is present on an actor's armor the player will be unable to steal their fusion core");
    FUN_142936bcc(FUN_142b5b200);
}
}   // namespace f4m_1429b3660

// @f4 0x1429b36a0
namespace f4m_1429b36a0 {
extern unsigned char DAT_1458dea50[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b210();

void FUN_1429b36a0()
{
    FUN_1402d1b70(DAT_1458dea50, "PowerArmorPreventExitTriggerKeyword_DO", 4, "If this keyword is present on a trigger, nobody will be able to exit power armor inside the trigger");
    FUN_142936bcc(FUN_142b5b210);
}
}   // namespace f4m_1429b36a0

// @f4 0x1429b36e0
namespace f4m_1429b36e0 {
extern float DAT_1458de87c;
extern float DAT_1458de880;

void FUN_1429b36e0()
{
    DAT_1458de880 = DAT_1458de87c;
}
}   // namespace f4m_1429b36e0

// @f4 0x1429b3700
namespace f4m_1429b3700 {
extern float DAT_1458de870;
extern float DAT_1458de874;

void FUN_1429b3700()
{
    DAT_1458de874 = DAT_1458de870;
}
}   // namespace f4m_1429b3700

// @f4 0x1429b3720
namespace f4m_1429b3720 {
extern float DAT_1458de870;
extern float DAT_1458de878;

void FUN_1429b3720()
{
    DAT_1458de878 = DAT_1458de870;
}
}   // namespace f4m_1429b3720

// @f4 0x1429b37f0
namespace f4m_1429b37f0 {
extern unsigned char DAT_1458def28[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429b37f0()
{
	FUN_1414a5bf0(DAT_1458def28, 0);
}
}   // namespace f4m_1429b37f0

// @f4 0x1429b3800
namespace f4m_1429b3800 {
extern float DAT_1436da734;
extern float DAT_1458def20;

float FUN_1429b3800()
{
    DAT_1458def20 = 1.0f / DAT_1436da734;
    return 1.0f / DAT_1436da734;
}
}   // namespace f4m_1429b3800

// @f4 0x1429b3820
namespace f4m_1429b3820 {
extern "C" float DAT_1458def20;
extern "C" float DAT_1458def40;
extern "C" float DAT_1458def44;
extern "C" float DAT_1458def48;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b3820()
{
    float v = DAT_1458def20;
    DAT_1458def40 = v;
    DAT_1458def44 = v;
    DAT_1458def48 = v;
}
}   // namespace f4m_1429b3820

// @f4 0x1429b3850
namespace f4m_1429b3850 {
extern "C" float DAT_1436da734;
extern "C" float DAT_1458def30;
extern "C" float DAT_1458def34;
extern "C" float DAT_1458def38;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429b3850()
{
    float v = DAT_1436da734;
    DAT_1458def30 = v;
    DAT_1458def34 = v;
    DAT_1458def38 = v;
}
}   // namespace f4m_1429b3850

// @f4 0x1429b3880
namespace f4m_1429b3880 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_1458def58;
extern uint8_t DAT_145c08e90;
}

// src: string BSSplatterExtraData; registers this Gamebryo type.
void RegisterType_BSSplatterExtraData()
{
    FUN_141ba6400(&DAT_1458def58, "BSSplatterExtraData", &DAT_145c08e90);
}
}   // namespace f4m_1429b3880

// @f4 0x1429b38a0
namespace f4m_1429b38a0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b5b2a0();
extern uint64_t DAT_1458def68;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429b38a0() {
    FUN_141b41ca0(&DAT_1458def68);
    FUN_142936bcc(DAT_142b5b2a0);
}
}   // namespace f4m_1429b38a0

// @f4 0x1429b38c0
namespace f4m_1429b38c0 {
extern uint8_t DAT_142b5b2b0;
void* FUN_142936bcc(void*);

void* FUN_1429b38c0(void) {
    return FUN_142936bcc(&DAT_142b5b2b0);
}
}   // namespace f4m_1429b38c0

// @f4 0x1429b38d0
namespace f4m_1429b38d0 {
extern uint8_t DAT_142b5b2d0;
void* FUN_142936bcc(void*);

void* FUN_1429b38d0(void) {
    return FUN_142936bcc(&DAT_142b5b2d0);
}
}   // namespace f4m_1429b38d0

// @f4 0x1429b38e0
namespace f4m_1429b38e0 {
extern void* DAT_1458def70;
extern void* DAT_1458def78;
extern void* DAT_1458def80;
void FUN_142936bcc(void (*)());
void FUN_142b5b2f0();

void FUN_1429b38e0()
{
    DAT_1458def70 = 0;
    DAT_1458def78 = 0;
    DAT_1458def80 = 0;
    FUN_142936bcc(FUN_142b5b2f0);
}
}   // namespace f4m_1429b38e0

// @f4 0x1429b39a0
namespace f4m_1429b39a0 {
extern unsigned char DAT_1458defe8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b430();

void FUN_1429b39a0()
{
    FUN_1402d1b70(DAT_1458defe8, "CompanionDisableMenuAll_DO", 4, "Disables all companion-based menu use.");
    FUN_142936bcc(FUN_142b5b430);
}
}   // namespace f4m_1429b39a0

// @f4 0x1429b39e0
namespace f4m_1429b39e0 {
extern unsigned char DAT_1458df020[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b440();

void FUN_1429b39e0()
{
    FUN_1402d1b70(DAT_1458df020, "CompanionDisableMenuCommand_DO", 4, "Disables the ability to command a companion.");
    FUN_142936bcc(FUN_142b5b440);
}
}   // namespace f4m_1429b39e0

// @f4 0x1429b3a20
namespace f4m_1429b3a20 {
extern unsigned char DAT_1458df058[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b450();

void FUN_1429b3a20()
{
    FUN_1402d1b70(DAT_1458df058, "CompanionDisableMenuDialogue_DO", 4, "Disables the ability to enter dialogue with a companion.");
    FUN_142936bcc(FUN_142b5b450);
}
}   // namespace f4m_1429b3a20

// @f4 0x1429b3a60
namespace f4m_1429b3a60 {
extern unsigned char DAT_1458df090[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b460();

void FUN_1429b3a60()
{
    FUN_1402d1b70(DAT_1458df090, "CompanionDisableMenuDismiss_DO", 4, "Disables the ability to dismiss a companion.");
    FUN_142936bcc(FUN_142b5b460);
}
}   // namespace f4m_1429b3a60

// @f4 0x1429b3aa0
namespace f4m_1429b3aa0 {
extern unsigned char DAT_1458df0c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b470();

void FUN_1429b3aa0()
{
    FUN_1402d1b70(DAT_1458df0c8, "CompanionDisableMenuTrade_DO", 4, "Disables the ability to trade with a companion.");
    FUN_142936bcc(FUN_142b5b470);
}
}   // namespace f4m_1429b3aa0

// @f4 0x1429b3ae0
namespace f4m_1429b3ae0 {
extern float DAT_1458defc8;
extern float DAT_142c494e8;
extern float DAT_1458defd4;

void FUN_1429b3ae0()
{
	DAT_1458defd4 = DAT_142c494e8 * DAT_1458defc8;
}
}   // namespace f4m_1429b3ae0

// @f4 0x1429b3b00
namespace f4m_1429b3b00 {
extern float DAT_1436da790;
extern float DAT_1458defc8;

void FUN_1429b3b00()
{
    DAT_1458defc8 = DAT_1436da790;
}
}   // namespace f4m_1429b3b00

// @f4 0x1429b3b20
namespace f4m_1429b3b20 {
extern unsigned char DAT_1458defe0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429b3b20()
{
	FUN_1414a5bf0(DAT_1458defe0, 0);
}
}   // namespace f4m_1429b3b20

// @f4 0x1429b3b30
namespace f4m_1429b3b30 {
extern unsigned char DAT_1458df100[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b480();

void FUN_1429b3b30()
{
    FUN_1402d1b70(DAT_1458df100, "FastTravelFlightLandingLinkedRefKeyword_DO", 4, "Used to point flying creatures to a perch reference so they don't land right on a map marker.");
    FUN_142936bcc(FUN_142b5b480);
}
}   // namespace f4m_1429b3b30

// @f4 0x1429b3b70
namespace f4m_1429b3b70 {
extern unsigned char DAT_1458df138[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5b490();

void FUN_1429b3b70()
{
    FUN_1402d1b70(DAT_1458df138, "PassengerMountCanFastTravel_DO", 4, "Used to identify whether a passenger mount is capable of doing fast travel.");
    FUN_142936bcc(FUN_142b5b490);
}
}   // namespace f4m_1429b3b70

// @f4 0x1429b3bb0
namespace f4m_1429b3bb0 {
extern float DAT_1458defd4;
extern float DAT_1458defd8;

void FUN_1429b3bb0()
{
    DAT_1458defd8 = DAT_1458defd4;
}
}   // namespace f4m_1429b3bb0

// @f4 0x1429b3bd0
namespace f4m_1429b3bd0 {
extern float DAT_1458defc8;
extern float DAT_1458defcc;

void FUN_1429b3bd0()
{
    DAT_1458defcc = DAT_1458defc8;
}
}   // namespace f4m_1429b3bd0

// @f4 0x1429b3bf0
namespace f4m_1429b3bf0 {
extern float DAT_1458defc8;
extern float DAT_1458defd0;

void FUN_1429b3bf0()
{
    DAT_1458defd0 = DAT_1458defc8;
}
}   // namespace f4m_1429b3bf0
