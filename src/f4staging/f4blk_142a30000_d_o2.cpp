// src/f4staging/f4blk_142a30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a3d020
namespace f4m_142a3d020 {
extern unsigned char DAT_1459dddb8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9430();

void FUN_142a3d020()
{
    FUN_1402d1b70(DAT_1459dddb8, "IronSightsSoundWeaponFKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    FUN_142936bcc(FUN_142ba9430);
}
}   // namespace f4m_142a3d020

// @f4 0x142a3d060
namespace f4m_142a3d060 {
extern unsigned char DAT_1459ddc68[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9440();

void FUN_142a3d060()
{
    FUN_1402d1b70(DAT_1459ddc68, "IronSightsSoundWeaponFOut", 0x84, "Sound played when exiting iron sights with Weapon F");
    FUN_142936bcc(FUN_142ba9440);
}
}   // namespace f4m_142a3d060

// @f4 0x142a3d0a0
namespace f4m_142a3d0a0 {
extern unsigned char DAT_1459dc880[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9450();

void FUN_142a3d0a0()
{
    FUN_1402d1b70(DAT_1459dc880, "IsCircularTerminal_DO", 4, "Keyword used to mark a terminal as having a circular monitor.");
    FUN_142936bcc(FUN_142ba9450);
}
}   // namespace f4m_142a3d0a0

// @f4 0x142a3d0e0
namespace f4m_142a3d0e0 {
extern unsigned char DAT_1459dd028[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9460();

void FUN_142a3d0e0()
{
    FUN_1402d1b70(DAT_1459dd028, "Keyword1HMeleeWeap_DO", 4, "This keyword is used to identify any one-handed melee weapons.");
    FUN_142936bcc(FUN_142ba9460);
}
}   // namespace f4m_142a3d0e0

// @f4 0x142a3d120
namespace f4m_142a3d120 {
extern unsigned char DAT_1459dd060[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9470();

void FUN_142a3d120()
{
    FUN_1402d1b70(DAT_1459dd060, "Keyword2HMeleeWeap_DO", 4, "This keyword is used to identify any two handed melee weapons.");
    FUN_142936bcc(FUN_142ba9470);
}
}   // namespace f4m_142a3d120

// @f4 0x142a3d160
namespace f4m_142a3d160 {
extern unsigned char DAT_1459dd370[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9480();

void FUN_142a3d160()
{
    FUN_1402d1b70(DAT_1459dd370, "KeywordAlienBlaster_DO", 4, "This keyword is used to identify the Alien Blaster and variants.");
    FUN_142936bcc(FUN_142ba9480);
}
}   // namespace f4m_142a3d160

// @f4 0x142a3d1a0
namespace f4m_142a3d1a0 {
extern unsigned char DAT_1459dcf80[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9490();

void FUN_142a3d1a0()
{
    FUN_1402d1b70(DAT_1459dcf80, "KeywordAssaultRifle_DO", 4, "This keyword is used to identify any assault rifle weapons.");
    FUN_142936bcc(FUN_142ba9490);
}
}   // namespace f4m_142a3d1a0

// @f4 0x142a3d1e0
namespace f4m_142a3d1e0 {
extern unsigned char DAT_1459dce68[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba94a0();

void FUN_142a3d1e0()
{
    FUN_1402d1b70(DAT_1459dce68, "KeywordBasicPistol_DO", 4, "This keyword is used to identify any basic pistol weapons.");
    FUN_142936bcc(FUN_142ba94a0);
}
}   // namespace f4m_142a3d1e0

// @f4 0x142a3d220
namespace f4m_142a3d220 {
extern unsigned char DAT_1459dcf48[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba94b0();

void FUN_142a3d220()
{
    FUN_1402d1b70(DAT_1459dcf48, "KeywordBasicRifle_DO", 4, "This keyword is used to identify any basic rifle weapons.");
    FUN_142936bcc(FUN_142ba94b0);
}
}   // namespace f4m_142a3d220

// @f4 0x142a3d260
namespace f4m_142a3d260 {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject DAT_1459dd418;
extern const char DAT_142ce7bf0[];

void FUN_1402d1b70(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int FUN_142936bcc(void (*function)());
void DAT_142ba94c0();

// Dynamic initializer: registers the "KeywordBottlecapMine_DO" keyword slot and its release at exit.
void FUN_142a3d260()
{
    FUN_1402d1b70(&DAT_1459dd418, "KeywordBottlecapMine_DO", 4, DAT_142ce7bf0);
    FUN_142936bcc(DAT_142ba94c0);
}
}   // namespace f4m_142a3d260

// @f4 0x142a3d2a0
namespace f4m_142a3d2a0 {
extern unsigned char DAT_1459dd338[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba94d0();

void FUN_142a3d2a0()
{
    FUN_1402d1b70(DAT_1459dd338, "KeywordBroadsider_DO", 4, "This keyword is used to identify the Broadsider and variants.");
    FUN_142936bcc(FUN_142ba94d0);
}
}   // namespace f4m_142a3d2a0

// @f4 0x142a3d2e0
namespace f4m_142a3d2e0 {
extern unsigned char DAT_1459dd450[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba94e0();

void FUN_142a3d2e0()
{
    FUN_1402d1b70(DAT_1459dd450, "KeywordCryoGrenade_DO", 4, "This keyword is used to identify any cryo grenade weapons.");
    FUN_142936bcc(FUN_142ba94e0);
}
}   // namespace f4m_142a3d2e0

// @f4 0x142a3d320
namespace f4m_142a3d320 {
extern unsigned char DAT_1459dd488[]; // src: PDB 1.10.155 (KeywordCryoMine_DO)
extern const char DAT_142ce7cd8[];    // "KeywordCryoMine_DO"
extern const char DAT_142ce7ca0[];    // "This keyword is used to identify any cryo mine weapons."

void FUN_1402d1b70(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 FUN_142936bcc(__int64 func); // src: PDB 1.10.155 (atexit)
void FUN_142ba94f0(void); // src: PDB 1.10.155 (dynamic atexit destructor for KeywordCryoMine_DO)

// dynamic initializer for 'KeywordCryoMine_DO'  // src: PDB 1.10.155
__int64 FUN_142a3d320()
{
    FUN_1402d1b70(&DAT_1459dd488, DAT_142ce7cd8, 4, DAT_142ce7ca0);
    return FUN_142936bcc((__int64)FUN_142ba94f0);
}
}   // namespace f4m_142a3d320

// @f4 0x142a3d360
namespace f4m_142a3d360 {
extern unsigned char DAT_1459dd1b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9500();

void FUN_142a3d360()
{
    FUN_1402d1b70(DAT_1459dd1b0, "KeywordCryolator_DO", 4, "This keyword is used to identify the Cryolator and variants.");
    FUN_142936bcc(FUN_142ba9500);
}
}   // namespace f4m_142a3d360

// @f4 0x142a3d3a0
namespace f4m_142a3d3a0 {
extern unsigned char DAT_1459dd108[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9510();

void FUN_142a3d3a0()
{
    FUN_1402d1b70(DAT_1459dd108, "KeywordFatman_DO", 4, "This keyword is used to identify the Fatman and variants.");
    FUN_142936bcc(FUN_142ba9510);
}
}   // namespace f4m_142a3d3a0

// @f4 0x142a3d3e0
namespace f4m_142a3d3e0 {
extern unsigned char DAT_1459dd1e8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9520();

void FUN_142a3d3e0()
{
    FUN_1402d1b70(DAT_1459dd1e8, "KeywordFlamer_DO", 4, "This keyword is used to identify the Flamer and variants.");
    FUN_142936bcc(FUN_142ba9520);
}
}   // namespace f4m_142a3d3e0

// @f4 0x142a3d420
namespace f4m_142a3d420 {
extern unsigned char DAT_1459dd220[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9530();

void FUN_142a3d420()
{
    FUN_1402d1b70(DAT_1459dd220, "KeywordFlareGun_DO", 4, "This keyword is used to identify the Flare Gun and variants.");
    FUN_142936bcc(FUN_142ba9530);
}
}   // namespace f4m_142a3d420

// @f4 0x142a3d460
namespace f4m_142a3d460 {
extern unsigned char DAT_1459dd258[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9540();

void FUN_142a3d460()
{
    FUN_1402d1b70(DAT_1459dd258, "KeywordGammaGun_DO", 4, "This keyword is used to identify the Gamma Gun and variants.");
    FUN_142936bcc(FUN_142ba9540);
}
}   // namespace f4m_142a3d460

// @f4 0x142a3d4a0
namespace f4m_142a3d4a0 {
extern unsigned char DAT_1459dd178[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9550();

void FUN_142a3d4a0()
{
    FUN_1402d1b70(DAT_1459dd178, "KeywordGatlingLaser_DO", 4, "This keyword is used to identify the Gatling Laser and variants.");
    FUN_142936bcc(FUN_142ba9550);
}
}   // namespace f4m_142a3d4a0

// @f4 0x142a3d4e0
namespace f4m_142a3d4e0 {
extern unsigned char DAT_1459dcfb8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9560();

void FUN_142a3d4e0()
{
    FUN_1402d1b70(DAT_1459dcfb8, "KeywordGaussRifle_DO", 4, "This keyword is used to identify any gauss rifle weapons.");
    FUN_142936bcc(FUN_142ba9560);
}
}   // namespace f4m_142a3d4e0

// @f4 0x142a3d520
namespace f4m_142a3d520 {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject DAT_1459dd098;

void FUN_1402d1b70(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int FUN_142936bcc(void (*function)());
void DAT_142ba9570();

// Dynamic initializer: registers the "KeywordH2HWeap_DO" keyword slot and its release at exit.
void FUN_142a3d520()
{
    FUN_1402d1b70(&DAT_1459dd098, "KeywordH2HWeap_DO", 4, "This keyword is used to identify any hand-to-hand weapons.");
    FUN_142936bcc(DAT_142ba9570);
}
}   // namespace f4m_142a3d520

// @f4 0x142a3d560
namespace f4m_142a3d560 {
extern unsigned char DAT_1459dd290[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9580();

void FUN_142a3d560()
{
    FUN_1402d1b70(DAT_1459dd290, "KeywordJunkJet_DO", 4, "This keyword is used to identify the Junk Jet and variants.");
    FUN_142936bcc(FUN_142ba9580);
}
}   // namespace f4m_142a3d560

// @f4 0x142a3d5a0
namespace f4m_142a3d5a0 {
struct DefaultObjectDefinition;

extern DefaultObjectDefinition DAT_1459dcff0;
extern const char DAT_142ce7528[];

void FUN_1402d1b70(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
void FUN_142ba9590();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a3d5a0()
{
    FUN_1402d1b70(&DAT_1459dcff0, "KeywordLaserMusket_DO", 4, DAT_142ce7528);
    return FUN_142936bcc(FUN_142ba9590);
}
}   // namespace f4m_142a3d5a0

// @f4 0x142a3d5e0
namespace f4m_142a3d5e0 {
extern unsigned char DAT_1459dcea0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba95a0();

void FUN_142a3d5e0()
{
    FUN_1402d1b70(DAT_1459dcea0, "KeywordLaserType_DO", 4, "This keyword is used to identify any laser-type weapons.");
    FUN_142936bcc(FUN_142ba95a0);
}
}   // namespace f4m_142a3d5e0

// @f4 0x142a3d620
namespace f4m_142a3d620 {
extern unsigned char DAT_1459dd140[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba95b0();

void FUN_142a3d620()
{
    FUN_1402d1b70(DAT_1459dd140, "KeywordMinigun_DO", 4, "This keyword is used to identify the Minigun and variants.");
    FUN_142936bcc(FUN_142ba95b0);
}
}   // namespace f4m_142a3d620

// @f4 0x142a3d660
namespace f4m_142a3d660 {
extern unsigned char DAT_1459dd0d0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba95c0();

void FUN_142a3d660()
{
    FUN_1402d1b70(DAT_1459dd0d0, "KeywordMissileLauncher_DO", 4, "This keyword is used to identify the Missile Launcher and variants.");
    FUN_142936bcc(FUN_142ba95c0);
}
}   // namespace f4m_142a3d660

// @f4 0x142a3d6a0
namespace f4m_142a3d6a0 {
extern unsigned char DAT_1459dd5a0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba95d0();

void FUN_142a3d6a0()
{
    FUN_1402d1b70(DAT_1459dd5a0, "KeywordMolotovCocktail_DO", 4, "This keyword is used to identify any molotov cocktail weapons.");
    FUN_142936bcc(FUN_142ba95d0);
}
}   // namespace f4m_142a3d6a0

// @f4 0x142a3d6e0
namespace f4m_142a3d6e0 {
extern unsigned char DAT_1459dd5d8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba95e0();

void FUN_142a3d6e0()
{
    FUN_1402d1b70(DAT_1459dd5d8, "KeywordNukaGrenade_DO", 4, "This keyword is used to identify any nuka grenade weapons.");
    FUN_142936bcc(FUN_142ba95e0);
}
}   // namespace f4m_142a3d6e0

// @f4 0x142a3d720
namespace f4m_142a3d720 {
extern unsigned char DAT_1459dd610[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba95f0();

void FUN_142a3d720()
{
    FUN_1402d1b70(DAT_1459dd610, "KeywordNukaMine_DO", 4, "This keyword is used to identify any nuka mine weapons.");
    FUN_142936bcc(FUN_142ba95f0);
}
}   // namespace f4m_142a3d720

// @f4 0x142a3d760
namespace f4m_142a3d760 {
extern unsigned char DAT_1459dd530[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9600();

void FUN_142a3d760()
{
    FUN_1402d1b70(DAT_1459dd530, "KeywordPlasmaGrenade_DO", 4, "This keyword is used to identify any plasma grenade weapons.");
    FUN_142936bcc(FUN_142ba9600);
}
}   // namespace f4m_142a3d760

// @f4 0x142a3d7a0
namespace f4m_142a3d7a0 {
extern unsigned char DAT_1459dd568[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9610();

void FUN_142a3d7a0()
{
    FUN_1402d1b70(DAT_1459dd568, "KeywordPlasmaMine_DO", 4, "This keyword is used to identify any plasma mine weapons.");
    FUN_142936bcc(FUN_142ba9610);
}
}   // namespace f4m_142a3d7a0

// @f4 0x142a3d7e0
namespace f4m_142a3d7e0 {
extern unsigned char DAT_1459dced8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9620();

void FUN_142a3d7e0()
{
    FUN_1402d1b70(DAT_1459dced8, "KeywordPlasmaType_DO", 4, "This keyword is used to identify any plasma-type weapons.");
    FUN_142936bcc(FUN_142ba9620);
}
}   // namespace f4m_142a3d7e0

// @f4 0x142a3d820
namespace f4m_142a3d820 {
extern unsigned char DAT_1459dce30[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9630();

void FUN_142a3d820()
{
    FUN_1402d1b70(DAT_1459dce30, "KeywordPlayerCanRepairKit_DO", 4, "This identifies a robot that can receive a repairkit.");
    FUN_142936bcc(FUN_142ba9630);
}
}   // namespace f4m_142a3d820

// @f4 0x142a3d860
namespace f4m_142a3d860 {
extern unsigned char DAT_1459dd4c0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9640();

void FUN_142a3d860()
{
    FUN_1402d1b70(DAT_1459dd4c0, "KeywordPulseGrenade_DO", 4, "This keyword is used to identify any pulse grenade weapons.");
    FUN_142936bcc(FUN_142ba9640);
}
}   // namespace f4m_142a3d860

// @f4 0x142a3d8a0
namespace f4m_142a3d8a0 {
extern unsigned char DAT_1459dd4f8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9650();

void FUN_142a3d8a0()
{
    FUN_1402d1b70(DAT_1459dd4f8, "KeywordPulseMine_DO", 4, "This keyword is used to identify any pulse mine weapons.");
    FUN_142936bcc(FUN_142ba9650);
}
}   // namespace f4m_142a3d8a0

// @f4 0x142a3d8e0
namespace f4m_142a3d8e0 {
extern unsigned char DAT_1459dd2c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9660();

void FUN_142a3d8e0()
{
    FUN_1402d1b70(DAT_1459dd2c8, "KeywordRailwayRifle_DO", 4, "This keyword is used to identify the Railway Rifle and variants.");
    FUN_142936bcc(FUN_142ba9660);
}
}   // namespace f4m_142a3d8e0

// @f4 0x142a3d920
namespace f4m_142a3d920 {
extern unsigned char DAT_1459dcdf8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9670();

void FUN_142a3d920()
{
    FUN_1402d1b70(DAT_1459dcdf8, "KeywordRepairKitObject_DO", 4, "This keyword is used to identify any repairkit-like objects.");
    FUN_142936bcc(FUN_142ba9670);
}
}   // namespace f4m_142a3d920

// @f4 0x142a3d960
namespace f4m_142a3d960 {
extern unsigned char DAT_1459dd3a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9680();

void FUN_142a3d960()
{
    FUN_1402d1b70(DAT_1459dd3a8, "KeywordRipper_DO", 4, "This keyword is used to identify the Ripper and variants.");
    FUN_142936bcc(FUN_142ba9680);
}
}   // namespace f4m_142a3d960

// @f4 0x142a3d9a0
namespace f4m_142a3d9a0 {
extern unsigned char DAT_1459dd3e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9690();

void FUN_142a3d9a0()
{
    FUN_1402d1b70(DAT_1459dd3e0, "KeywordShishkebab_DO", 4, "This keyword is used to identify the Shishkebab and variants.");
    FUN_142936bcc(FUN_142ba9690);
}
}   // namespace f4m_142a3d9a0

// @f4 0x142a3d9e0
namespace f4m_142a3d9e0 {
extern unsigned char DAT_1459dcf10[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba96a0();

void FUN_142a3d9e0()
{
    FUN_1402d1b70(DAT_1459dcf10, "KeywordShotgun_DO", 4, "This keyword is used to identify any shotgun weapons.");
    FUN_142936bcc(FUN_142ba96a0);
}
}   // namespace f4m_142a3d9e0

// @f4 0x142a3da20
namespace f4m_142a3da20 {
extern unsigned char DAT_1459dcb58[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba96b0();

void FUN_142a3da20()
{
    FUN_1402d1b70(DAT_1459dcb58, "KeywordStimpakObject_DO", 4, "This keyword is used to identify any stimpak-like objects.");
    FUN_142936bcc(FUN_142ba96b0);
}
}   // namespace f4m_142a3da20

// @f4 0x142a3da60
namespace f4m_142a3da60 {
extern unsigned char DAT_1459dd300[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba96c0();

void FUN_142a3da60()
{
    FUN_1402d1b70(DAT_1459dd300, "KeywordSyringer_DO", 4, "This keyword is used to identify the Syringer and variants.");
    FUN_142936bcc(FUN_142ba96c0);
}
}   // namespace f4m_142a3da60

// @f4 0x142a3daa0
namespace f4m_142a3daa0 {
extern unsigned char DAT_1459dd840[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba96d0();

void FUN_142a3daa0()
{
    FUN_1402d1b70(DAT_1459dd840, "MapMarkerAlwaysExclude_DO", 4, "This is a map marker that should never be shown.");
    FUN_142936bcc(FUN_142ba96d0);
}
}   // namespace f4m_142a3daa0

// @f4 0x142a3dae0
namespace f4m_142a3dae0 {
extern unsigned char DAT_1459dd7d0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba96e0();

void FUN_142a3dae0()
{
    FUN_1402d1b70(DAT_1459dd7d0, "MapMarkerRaider_DO", 4, "This is a map marker for a raider settlement.");
    FUN_142936bcc(FUN_142ba96e0);
}
}   // namespace f4m_142a3dae0

// @f4 0x142a3db20
namespace f4m_142a3db20 {
extern unsigned char DAT_1459dd798[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba96f0();

void FUN_142a3db20()
{
    FUN_1402d1b70(DAT_1459dd798, "MapMarkerRefType_DO", 5, "Keyword used to mark a special ref in a given location as the map marker for that location.");
    FUN_142936bcc(FUN_142ba96f0);
}
}   // namespace f4m_142a3db20

// @f4 0x142a3db60
namespace f4m_142a3db60 {
extern unsigned char DAT_1459dd808[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9700();

void FUN_142a3db60()
{
    FUN_1402d1b70(DAT_1459dd808, "MapMarkerVassal_DO", 4, "This is a map marker for a vassal settlement.");
    FUN_142936bcc(FUN_142ba9700);
}
}   // namespace f4m_142a3db60

// @f4 0x142a3dba0
namespace f4m_142a3dba0 {
extern unsigned char DAT_1459dde60[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9710();

void FUN_142a3dba0()
{
    FUN_1402d1b70(DAT_1459dde60, "ModMenuSlotKeywordList", 0x5e, "This form list should contain keywords for all possible slots, in the order they should appear in the menu.");
    FUN_142936bcc(FUN_142ba9710);
}
}   // namespace f4m_142a3dba0

// @f4 0x142a3dbe0
namespace f4m_142a3dbe0 {
extern unsigned char DAT_1459dcb20[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9720();

void FUN_142a3dbe0()
{
    FUN_1402d1b70(DAT_1459dcb20, "ModdableBotKeyword", 4, "Keyword indicating a bot can be modded");
    FUN_142936bcc(FUN_142ba9720);
}
}   // namespace f4m_142a3dbe0

// @f4 0x142a3dc20
namespace f4m_142a3dc20 {
extern unsigned char DAT_1459dcae8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9730();

void FUN_142a3dc20()
{
    FUN_1402d1b70(DAT_1459dcae8, "NoDetachKeyword", 4, "Keyword indicating a Mod cannot be detached");
    FUN_142936bcc(FUN_142ba9730);
}
}   // namespace f4m_142a3dc20

// @f4 0x142a3dc60
namespace f4m_142a3dc60 {
extern unsigned char DAT_1459dd878[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9740();

void FUN_142a3dc60()
{
    FUN_1402d1b70(DAT_1459dd878, "NoFirstTimeLootKeyword_DO", 4, "This object will not be removed from a dead actor the first time the player loots the body.");
    FUN_142936bcc(FUN_142ba9740);
}
}   // namespace f4m_142a3dc60

// @f4 0x142a3dca0
namespace f4m_142a3dca0 {
extern unsigned char DAT_1459dd728[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9750();

void FUN_142a3dca0()
{
    FUN_1402d1b70(DAT_1459dd728, "PerkBulletPenetration_DO", 0x5f, "Perk indicating an actor's bullets penetrate geometry.");
    FUN_142936bcc(FUN_142ba9750);
}
}   // namespace f4m_142a3dca0

// @f4 0x142a3dce0
namespace f4m_142a3dce0 {
extern unsigned char DAT_1459dd680[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9760();

void FUN_142a3dce0()
{
    FUN_1402d1b70(DAT_1459dd680, "PerkImmuneCold_DO", 0x5f, "Perk indicating an actor is immune to cold.");
    FUN_142936bcc(FUN_142ba9760);
}
}   // namespace f4m_142a3dce0

// @f4 0x142a3dd20
namespace f4m_142a3dd20 {
extern unsigned char DAT_1459dd648[]; // src: PDB 1.10.155 (PerkImmuneFire_DO)
extern const char DAT_142ce7f88[];    // "PerkImmuneFire_DO"
extern const char DAT_142ce7f58[];    // "Perk indicating an actor is immune to fire."

void FUN_1402d1b70(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 FUN_142936bcc(__int64 func); // src: PDB 1.10.155 (atexit)
void FUN_142ba9770(void);            // src: PDB 1.10.155 (dynamic atexit destructor for 'PerkImmuneFire')

// dynamic initializer for 'PerkImmuneFire'  // src: PDB 1.10.155
__int64 FUN_142a3dd20()
{
    FUN_1402d1b70(&DAT_1459dd648, DAT_142ce7f88, 0x5f, DAT_142ce7f58);
    return FUN_142936bcc((__int64)FUN_142ba9770);
}
}   // namespace f4m_142a3dd20

// @f4 0x142a3dd60
namespace f4m_142a3dd60 {
extern unsigned char DAT_1459dd6f0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9780();

void FUN_142a3dd60()
{
    FUN_1402d1b70(DAT_1459dd6f0, "PerkImmunePoison_DO", 0x5f, "Perk indicating an actor is immune to poison.");
    FUN_142936bcc(FUN_142ba9780);
}
}   // namespace f4m_142a3dd60

// @f4 0x142a3dda0
namespace f4m_142a3dda0 {
extern unsigned char DAT_1459dd6b8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9790();

void FUN_142a3dda0()
{
    FUN_1402d1b70(DAT_1459dd6b8, "PerkImmuneRadiation_DO", 0x5f, "Perk indicating an actor is immune to radiation.");
    FUN_142936bcc(FUN_142ba9790);
}
}   // namespace f4m_142a3dda0

// @f4 0x142a3dde0
namespace f4m_142a3dde0 {
extern unsigned char DAT_1459dcc70[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba97a0();

void FUN_142a3dde0()
{
    FUN_1402d1b70(DAT_1459dcc70, "PipboyCleanObject_DO", 0x1d, "This is the cleaned version of the pipboy.");
    FUN_142936bcc(FUN_142ba97a0);
}
}   // namespace f4m_142a3dde0

// @f4 0x142a3de20
namespace f4m_142a3de20 {
extern unsigned char DAT_1459dcca8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba97b0();

void FUN_142a3de20()
{
    FUN_1402d1b70(DAT_1459dcca8, "PipboyDustyObject_DO", 0x1d, "This is the pipboy object that is in the player's inventory until it's cleaned.");
    FUN_142936bcc(FUN_142ba97b0);
}
}   // namespace f4m_142a3de20

// @f4 0x142a3de60
namespace f4m_142a3de60 {
extern unsigned char DAT_1459de368[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba97c0();

void FUN_142a3de60()
{
    FUN_1402d1b70(DAT_1459de368, "Pipfall_HolotapeGame_DO", 0x32, "Pipfall Holotape Game");
    FUN_142936bcc(FUN_142ba97c0);
}
}   // namespace f4m_142a3de60

// @f4 0x142a3dea0
namespace f4m_142a3dea0 {
extern unsigned char DAT_1459dcce0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba97d0();

void FUN_142a3dea0()
{
    FUN_1402d1b70(DAT_1459dcce0, "PlayAnimOnActivateKeyword_DO", 4, "When an object with this keyword is used by the player he will exit the pipboy and play an animation.");
    FUN_142936bcc(FUN_142ba97d0);
}
}   // namespace f4m_142a3dea0

// @f4 0x142a3dee0
namespace f4m_142a3dee0 {
extern unsigned char DAT_1459dc5e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba97e0();

void FUN_142a3dee0()
{
    FUN_1402d1b70(DAT_1459dc5e0, "PlayerCannotEquipKeyword_DO", 4, "Objects with this keyword cannot be equipped by the player.");
    FUN_142936bcc(FUN_142ba97e0);
}
}   // namespace f4m_142a3dee0

// @f4 0x142a3df20
namespace f4m_142a3df20 {
extern unsigned char DAT_1459dcc00[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba97f0();

void FUN_142a3df20()
{
    FUN_1402d1b70(DAT_1459dcc00, "RadAwayObject_DO", 0x30, "This is the object which is consumed when the player presses the RadAway button in the menu.");
    FUN_142936bcc(FUN_142ba97f0);
}
}   // namespace f4m_142a3df20

// @f4 0x142a3df60
namespace f4m_142a3df60 {
extern unsigned char DAT_1459dcc38[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9800();

void FUN_142a3df60()
{
    FUN_1402d1b70(DAT_1459dcc38, "RadXObject_DO", 0x30, "This is the object which is consumed when the player presses the RadX button in the menu.");
    FUN_142936bcc(FUN_142ba9800);
}
}   // namespace f4m_142a3df60

// @f4 0x142a3dfa0
namespace f4m_142a3dfa0 {
extern unsigned char DAT_1459de3a0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9810();

void FUN_142a3dfa0()
{
    FUN_1402d1b70(DAT_1459de3a0, "RedMenace_HolotapeGame_DO", 0x32, "Red Menace Holotape Game");
    FUN_142936bcc(FUN_142ba9810);
}
}   // namespace f4m_142a3dfa0

// @f4 0x142a3dfe0
namespace f4m_142a3dfe0 {
extern unsigned char DAT_1459dcdc0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9820();

void FUN_142a3dfe0()
{
    FUN_1402d1b70(DAT_1459dcdc0, "RepairKitObject_DO", 0x30, "This is the object which is consumed when the player uses a repair kit.");
    FUN_142936bcc(FUN_142ba9820);
}
}   // namespace f4m_142a3dfe0
