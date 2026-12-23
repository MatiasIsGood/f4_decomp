// src/f4staging/f4blk_142a30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a3c680
namespace f4m_142a3c680 {
extern float DAT_1459dc34c;
extern float DAT_1459dc3a0;
extern float DAT_1459dc3a4;
extern float DAT_1459dc3a8;

void FUN_142a3c680()
{
	DAT_1459dc3a0 = DAT_1459dc34c;
	DAT_1459dc3a4 = DAT_1459dc34c;
	DAT_1459dc3a8 = DAT_1459dc34c;
}
}   // namespace f4m_142a3c680

// @f4 0x142a3c6b0
namespace f4m_142a3c6b0 {
extern float DAT_14372d31c;
extern float DAT_1459dc390;
extern float DAT_1459dc394;
extern float DAT_1459dc398;

void FUN_142a3c6b0()
{
	DAT_1459dc390 = DAT_14372d31c;
	DAT_1459dc394 = DAT_14372d31c;
	DAT_1459dc398 = DAT_14372d31c;
}
}   // namespace f4m_142a3c6b0

// @f4 0x142a3c6e0
namespace f4m_142a3c6e0 {
extern unsigned char DAT_1459de2f8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba91e0();

void FUN_142a3c6e0()
{
    FUN_1402d1b70(DAT_1459de2f8, "AtomicCommand_HolotapeGame_DO", 0x32, "Atomic Command Holotape Game");
    FUN_142936bcc(FUN_142ba91e0);
}
}   // namespace f4m_142a3c6e0

// @f4 0x142a3c720
namespace f4m_142a3c720 {
extern unsigned char DAT_1459dc618[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba91f0();

void FUN_142a3c720()
{
    FUN_1402d1b70(DAT_1459dc618, "AutoLoadHolotape_DO", 4, "Keyword used on terminals to autoload a holotape");
    FUN_142936bcc(FUN_142ba91f0);
}
}   // namespace f4m_142a3c720

// @f4 0x142a3c760
namespace f4m_142a3c760 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition DAT_1459de410;

void FUN_1402d1b70(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                    const char* description);
void FUN_142ba9200();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a3c760()
{
    FUN_1402d1b70(&DAT_1459de410, "DLC_HolotapeGame1_DO", 0x32, "Future Use Holotape Game");
    return FUN_142936bcc(FUN_142ba9200);
}
}   // namespace f4m_142a3c760

// @f4 0x142a3c7a0
namespace f4m_142a3c7a0 {
extern unsigned char DAT_1459dd920[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9210();

void FUN_142a3c7a0()
{
    FUN_1402d1b70(DAT_1459dd920, "FastTravelSkipEncumberanceTest_DO", 0x62, "When this actor value is not 0 the over encumbered test will be ignored for fast travel.");
    FUN_142936bcc(FUN_142ba9210);
}
}   // namespace f4m_142a3c7a0

// @f4 0x142a3c7e0
namespace f4m_142a3c7e0 {
extern unsigned char DAT_1459de3d8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9220();

void FUN_142a3c7e0()
{
    FUN_1402d1b70(DAT_1459de3d8, "Grognak_HolotapeGame_DO", 0x32, "Grognak Holotape Game");
    FUN_142936bcc(FUN_142ba9220);
}
}   // namespace f4m_142a3c7e0

// @f4 0x142a3c820
namespace f4m_142a3c820 {
extern unsigned char DAT_1459dde28[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9230();

void FUN_142a3c820()
{
    FUN_1402d1b70(DAT_1459dde28, "HC_ActorValueCausesAlchemyItemRepopulateList", 0x5e, "Form list for actor values that update pipboy alchemy stats display");
    FUN_142936bcc(FUN_142ba9230);
}
}   // namespace f4m_142a3c820

// @f4 0x142a3c860
namespace f4m_142a3c860 {
extern unsigned char DAT_1459dca08[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9240();

void FUN_142a3c860()
{
    FUN_1402d1b70(DAT_1459dca08, "HardcoreAdrenalineEffectKeyword_DO", 4, "Keyword that marks a potion that gives adrenaline effects.");
    FUN_142936bcc(FUN_142ba9240);
}
}   // namespace f4m_142a3c860

// @f4 0x142a3c8a0
namespace f4m_142a3c8a0 {
extern unsigned char DAT_1459dc8f0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9250();

void FUN_142a3c8a0()
{
    FUN_1402d1b70(DAT_1459dc8f0, "HardcoreAllowFastTravelGlobal_DO", 0xb, "Global variable that overrides disabled Hardcore fast-travel.");
    FUN_142936bcc(FUN_142ba9250);
}
}   // namespace f4m_142a3c8a0

// @f4 0x142a3c8e0
namespace f4m_142a3c8e0 {
extern unsigned char DAT_1459dc8b8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9260();

void FUN_142a3c8e0()
{
    FUN_1402d1b70(DAT_1459dc8b8, "HardcoreAllowFastTravelList_DO", 0x5e, "List of map markers that we are allowed to fast-travel to while in Hardcore mode.");
    FUN_142936bcc(FUN_142ba9260);
}
}   // namespace f4m_142a3c8e0

// @f4 0x142a3c920
namespace f4m_142a3c920 {
extern unsigned char DAT_1459dc9d0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9270();

void FUN_142a3c920()
{
    FUN_1402d1b70(DAT_1459dc9d0, "HardcoreDiseaseEffectKeyword_DO", 4, "Keyword that marks a potion that gives disease effects.");
    FUN_142936bcc(FUN_142ba9270);
}
}   // namespace f4m_142a3c920

// @f4 0x142a3c960
namespace f4m_142a3c960 {
extern unsigned char DAT_1459dc960[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9280();

void FUN_142a3c960()
{
    FUN_1402d1b70(DAT_1459dc960, "HardcoreHungerEffectKeyword_DO", 4, "Keyword that marks a potion that gives hunger effects.");
    FUN_142936bcc(FUN_142ba9280);
}
}   // namespace f4m_142a3c960

// @f4 0x142a3c9a0
namespace f4m_142a3c9a0 {
extern unsigned char DAT_1459dca78[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9290();

void FUN_142a3c9a0()
{
    FUN_1402d1b70(DAT_1459dca78, "HardcoreIconColorKeywordOrange_DO", 4, "Keyword that marks the active effect icon on the hud should be orange.");
    FUN_142936bcc(FUN_142ba9290);
}
}   // namespace f4m_142a3c9a0

// @f4 0x142a3c9e0
namespace f4m_142a3c9e0 {
extern unsigned char DAT_1459dca40[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba92a0();

void FUN_142a3c9e0()
{
    FUN_1402d1b70(DAT_1459dca40, "HardcoreIconColorKeywordRed_DO", 4, "Keyword that marks the active effect icon on the hud should be red.");
    FUN_142936bcc(FUN_142ba92a0);
}
}   // namespace f4m_142a3c9e0

// @f4 0x142a3ca20
namespace f4m_142a3ca20 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition DAT_1459dcab0;
extern const char DAT_142ce5c00[];
extern void DAT_142ba92b0();

void FUN_1402d1b70(DefaultObjectDefinition* definition, const char* key, uint8_t formType, const char* description);
int FUN_142936bcc(void (*cleanup)());

int FUN_142a3ca20()
{
    FUN_1402d1b70(&DAT_1459dcab0, "HardcoreIconColorKeywordYellow_DO", 4, DAT_142ce5c00);
    return FUN_142936bcc(DAT_142ba92b0);
}
}   // namespace f4m_142a3ca20

// @f4 0x142a3ca60
namespace f4m_142a3ca60 {
extern unsigned char DAT_1459dddf0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba92c0();

void FUN_142a3ca60()
{
    FUN_1402d1b70(DAT_1459dddf0, "HardcoreModeSettingsFormList", 0x5e, "Form list for hard core settings");
    FUN_142936bcc(FUN_142ba92c0);
}
}   // namespace f4m_142a3ca60

// @f4 0x142a3caa0
namespace f4m_142a3caa0 {
extern unsigned char DAT_1459dc928[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba92d0();

void FUN_142a3caa0()
{
    FUN_1402d1b70(DAT_1459dc928, "HardcoreSleepEffectKeyword_DO", 4, "Keyword that marks a potion that gives sleep effects.");
    FUN_142936bcc(FUN_142ba92d0);
}
}   // namespace f4m_142a3caa0

// @f4 0x142a3cae0
namespace f4m_142a3cae0 {
extern unsigned char DAT_1459dc998[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba92e0();

void FUN_142a3cae0()
{
    FUN_1402d1b70(DAT_1459dc998, "HardcoreThirstEffectKeyword_DO", 4, "Keyword that marks a potion that gives thirst effects.");
    FUN_142936bcc(FUN_142ba92e0);
}
}   // namespace f4m_142a3cae0

// @f4 0x142a3cb20
namespace f4m_142a3cb20 {
extern unsigned char DAT_1459dd8e8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba92f0();

void FUN_142a3cb20()
{
    FUN_1402d1b70(DAT_1459dd8e8, "HoloTapeFXSound_DO", 0x84, "Sound played when holo tape starts playing.");
    FUN_142936bcc(FUN_142ba92f0);
}
}   // namespace f4m_142a3cb20

// @f4 0x142a3cb60
namespace f4m_142a3cb60 {
extern unsigned char DAT_1459dd958[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9300();

void FUN_142a3cb60()
{
    FUN_1402d1b70(DAT_1459dd958, "ImmortalModeKillSound_DO", 0x84, "Sound played when the player would have been killed while in Immortal Mode.");
    FUN_142936bcc(FUN_142ba9300);
}
}   // namespace f4m_142a3cb60

// @f4 0x142a3cba0
namespace f4m_142a3cba0 {
extern unsigned char DAT_1459dd990[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9310();

void FUN_142a3cba0()
{
    FUN_1402d1b70(DAT_1459dd990, "IronSightsSoundDefaultIn", 0x84, "Default sound played when entering iron sights");
    FUN_142936bcc(FUN_142ba9310);
}
}   // namespace f4m_142a3cba0

// @f4 0x142a3cbe0
namespace f4m_142a3cbe0 {
extern unsigned char DAT_1459dd9c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9320();

void FUN_142a3cbe0()
{
    FUN_1402d1b70(DAT_1459dd9c8, "IronSightsSoundDefaultOut", 0x84, "Default sound played when exiting iron sights");
    FUN_142936bcc(FUN_142ba9320);
}
}   // namespace f4m_142a3cbe0

// @f4 0x142a3cc20
namespace f4m_142a3cc20 {
extern unsigned char DAT_1459dda00[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9330();

void FUN_142a3cc20()
{
    FUN_1402d1b70(DAT_1459dda00, "IronSightsSoundWeaponAIn", 0x84, "Sound played when entering iron sights with Weapon A");
    FUN_142936bcc(FUN_142ba9330);
}
}   // namespace f4m_142a3cc20

// @f4 0x142a3cc60
namespace f4m_142a3cc60 {
extern unsigned char DAT_1459ddca0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9340();

void FUN_142a3cc60()
{
    FUN_1402d1b70(DAT_1459ddca0, "IronSightsSoundWeaponAKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    FUN_142936bcc(FUN_142ba9340);
}
}   // namespace f4m_142a3cc60

// @f4 0x142a3cca0
namespace f4m_142a3cca0 {
extern unsigned char DAT_1459dda38[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9350();

void FUN_142a3cca0()
{
    FUN_1402d1b70(DAT_1459dda38, "IronSightsSoundWeaponAOut", 0x84, "Sound played when exiting iron sights with Weapon A");
    FUN_142936bcc(FUN_142ba9350);
}
}   // namespace f4m_142a3cca0

// @f4 0x142a3cce0
namespace f4m_142a3cce0 {
extern unsigned char DAT_1459dda70[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9360();

void FUN_142a3cce0()
{
    FUN_1402d1b70(DAT_1459dda70, "IronSightsSoundWeaponBIn", 0x84, "Sound played when entering iron sights with Weapon B");
    FUN_142936bcc(FUN_142ba9360);
}
}   // namespace f4m_142a3cce0

// @f4 0x142a3cd20
namespace f4m_142a3cd20 {
extern unsigned char DAT_1459ddcd8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9370();

void FUN_142a3cd20()
{
    FUN_1402d1b70(DAT_1459ddcd8, "IronSightsSoundWeaponBKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    FUN_142936bcc(FUN_142ba9370);
}
}   // namespace f4m_142a3cd20

// @f4 0x142a3cd60
namespace f4m_142a3cd60 {
extern unsigned char DAT_1459ddaa8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9380();

void FUN_142a3cd60()
{
    FUN_1402d1b70(DAT_1459ddaa8, "IronSightsSoundWeaponBOut", 0x84, "Sound played when exiting iron sights with Weapon B");
    FUN_142936bcc(FUN_142ba9380);
}
}   // namespace f4m_142a3cd60

// @f4 0x142a3cda0
namespace f4m_142a3cda0 {
extern unsigned char DAT_1459ddae0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9390();

void FUN_142a3cda0()
{
    FUN_1402d1b70(DAT_1459ddae0, "IronSightsSoundWeaponCIn", 0x84, "Sound played when entering iron sights with Weapon C");
    FUN_142936bcc(FUN_142ba9390);
}
}   // namespace f4m_142a3cda0

// @f4 0x142a3cde0
namespace f4m_142a3cde0 {
extern unsigned char DAT_1459ddd10[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba93a0();

void FUN_142a3cde0()
{
    FUN_1402d1b70(DAT_1459ddd10, "IronSightsSoundWeaponCKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    FUN_142936bcc(FUN_142ba93a0);
}
}   // namespace f4m_142a3cde0

// @f4 0x142a3ce20
namespace f4m_142a3ce20 {
extern unsigned char DAT_1459ddb18[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba93b0();

void FUN_142a3ce20()
{
    FUN_1402d1b70(DAT_1459ddb18, "IronSightsSoundWeaponCOut", 0x84, "Sound played when exiting iron sights with Weapon C");
    FUN_142936bcc(FUN_142ba93b0);
}
}   // namespace f4m_142a3ce20

// @f4 0x142a3ce60
namespace f4m_142a3ce60 {
extern unsigned char DAT_1459ddb50[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba93c0();

void FUN_142a3ce60()
{
    FUN_1402d1b70(DAT_1459ddb50, "IronSightsSoundWeaponDIn", 0x84, "Sound played when entering iron sights with Weapon D");
    FUN_142936bcc(FUN_142ba93c0);
}
}   // namespace f4m_142a3ce60

// @f4 0x142a3cea0
namespace f4m_142a3cea0 {
extern unsigned char DAT_1459ddd48[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba93d0();

void FUN_142a3cea0()
{
    FUN_1402d1b70(DAT_1459ddd48, "IronSightsSoundWeaponDKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    FUN_142936bcc(FUN_142ba93d0);
}
}   // namespace f4m_142a3cea0

// @f4 0x142a3cee0
namespace f4m_142a3cee0 {
extern unsigned char DAT_1459ddb88[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba93e0();

void FUN_142a3cee0()
{
    FUN_1402d1b70(DAT_1459ddb88, "IronSightsSoundWeaponDOut", 0x84, "Sound played when exiting iron sights with Weapon D");
    FUN_142936bcc(FUN_142ba93e0);
}
}   // namespace f4m_142a3cee0

// @f4 0x142a3cf20
namespace f4m_142a3cf20 {
extern unsigned char DAT_1459ddbc0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba93f0();

void FUN_142a3cf20()
{
    FUN_1402d1b70(DAT_1459ddbc0, "IronSightsSoundWeaponEIn", 0x84, "Sound played when entering iron sights with Weapon E");
    FUN_142936bcc(FUN_142ba93f0);
}
}   // namespace f4m_142a3cf20

// @f4 0x142a3cf60
namespace f4m_142a3cf60 {
extern unsigned char DAT_1459ddd80[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9400();

void FUN_142a3cf60()
{
    FUN_1402d1b70(DAT_1459ddd80, "IronSightsSoundWeaponEKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    FUN_142936bcc(FUN_142ba9400);
}
}   // namespace f4m_142a3cf60

// @f4 0x142a3cfa0
namespace f4m_142a3cfa0 {
extern unsigned char DAT_1459ddbf8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9410();

void FUN_142a3cfa0()
{
    FUN_1402d1b70(DAT_1459ddbf8, "IronSightsSoundWeaponEOut", 0x84, "Sound played when exiting iron sights with Weapon E");
    FUN_142936bcc(FUN_142ba9410);
}
}   // namespace f4m_142a3cfa0

// @f4 0x142a3cfe0
namespace f4m_142a3cfe0 {
extern unsigned char DAT_1459ddc30[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9420();

void FUN_142a3cfe0()
{
    FUN_1402d1b70(DAT_1459ddc30, "IronSightsSoundWeaponFIn", 0x84, "Sound played when entering iron sights with Weapon F");
    FUN_142936bcc(FUN_142ba9420);
}
}   // namespace f4m_142a3cfe0
