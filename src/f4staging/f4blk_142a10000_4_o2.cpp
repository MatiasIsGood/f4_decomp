// src/f4staging/f4blk_142a10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a14910
namespace f4m_142a14910 {
extern unsigned char DAT_1459dbf60[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92330();

void FUN_142a14910()
{
    FUN_1402d1b70(DAT_1459dbf60, "ActionAttackMissed_DO", 6, "Action sent when the actor performs an attack, but misses");
    FUN_142936bcc(FUN_142b92330);
}
}   // namespace f4m_142a14910

// @f4 0x142a14950
namespace f4m_142a14950 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition DAT_1459dbeb8;

void FUN_1402d1b70(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                   const char* description);
void FUN_142b92340();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a14950()
{
    FUN_1402d1b70(&DAT_1459dbeb8, "ActionLegsCritical_DO", 6,
                   "Action performed when an actor's legs hit critical condition");
    return FUN_142936bcc(FUN_142b92340);
}
}   // namespace f4m_142a14950

// @f4 0x142a14990
namespace f4m_142a14990 {
extern unsigned char DAT_1459dbef0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92350();

void FUN_142a14990()
{
    FUN_1402d1b70(DAT_1459dbef0, "ActionLegsHeal_DO", 6, "Action performed when an actor's legs recover from critical condition");
    FUN_142936bcc(FUN_142b92350);
}
}   // namespace f4m_142a14990

// @f4 0x142a149d0
namespace f4m_142a149d0 {
extern unsigned char DAT_1459dc040[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92360();

void FUN_142a149d0()
{
    FUN_1402d1b70(DAT_1459dc040, "ActorAllowSubsegmentDamage_DO", 4, "Actors with this keyword will take subsegment damage even if they are the player's teammate.");
    FUN_142936bcc(FUN_142b92360);
}
}   // namespace f4m_142a149d0

// @f4 0x142a14a10
namespace f4m_142a14a10 {
extern unsigned char DAT_1459dc008[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92370();

void FUN_142a14a10()
{
    FUN_1402d1b70(DAT_1459dc008, "ActorPreventSubsegmentDamage_DO", 4, "Actors with this keyword will not take subsegment damage.");
    FUN_142936bcc(FUN_142b92370);
}
}   // namespace f4m_142a14a10

// @f4 0x142a14a50
namespace f4m_142a14a50 {
struct StringSetting;
extern StringSetting DAT_1459dbdd8;
extern const char DAT_142cd8130;

void FUN_1402d1b70(StringSetting* setting, const char* key, uint8_t type, const char* defaultValue);
void FUN_142b92380();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a14a50()
{
    FUN_1402d1b70(&DAT_1459dbdd8, "AttackInjuredAlt1", 4, &DAT_142cd8130);
    return FUN_142936bcc(FUN_142b92380);
}
}   // namespace f4m_142a14a50

// @f4 0x142a14a90
namespace f4m_142a14a90 {
extern unsigned char DAT_1459dbe10[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92390();

void FUN_142a14a90()
{
    FUN_1402d1b70(DAT_1459dbe10, "AttackInjuredAlt2", 4, "Keyword applied to indicate actor's Alt2 attack condition has been injured");
    FUN_142936bcc(FUN_142b92390);
}
}   // namespace f4m_142a14a90

// @f4 0x142a14ad0
namespace f4m_142a14ad0 {
extern unsigned char DAT_1459dbda0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b923a0();

void FUN_142a14ad0()
{
    FUN_1402d1b70(DAT_1459dbda0, "AttackInjuredLeft", 4, "Keyword applied to indicate actor's left attack condition has been injured");
    FUN_142936bcc(FUN_142b923a0);
}
}   // namespace f4m_142a14ad0

// @f4 0x142a14b10
namespace f4m_142a14b10 {
extern unsigned char DAT_1459dbd68[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b923b0();

void FUN_142a14b10()
{
    FUN_1402d1b70(DAT_1459dbd68, "AttackInjuredRight", 4, "Keyword applied to indicate actor's right attack condition has been injured");
    FUN_142936bcc(FUN_142b923b0);
}
}   // namespace f4m_142a14b10

// @f4 0x142a14b50
namespace f4m_142a14b50 {
extern unsigned char DAT_1459dc270[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b923c0();

void FUN_142a14b50()
{
    FUN_1402d1b70(DAT_1459dc270, "CombatGunButtImageSpaceModifier_DO", 0x5d, "Imagespace modifier applied when a gun butt attack is used.");
    FUN_142936bcc(FUN_142b923c0);
}
}   // namespace f4m_142a14b50

// @f4 0x142a14b90
namespace f4m_142a14b90 {
extern float DAT_1459dbb88;
extern float DAT_142c494e8;
extern float DAT_1459dbb94;

void FUN_142a14b90()
{
	DAT_1459dbb94 = DAT_142c494e8 * DAT_1459dbb88;
}
}   // namespace f4m_142a14b90

// @f4 0x142a14bb0
namespace f4m_142a14bb0 {
extern float DAT_1437257f0;
extern float DAT_1459dbb88;

void FUN_142a14bb0()
{
    DAT_1459dbb88 = DAT_1437257f0;
}
}   // namespace f4m_142a14bb0

// @f4 0x142a14bd0
namespace f4m_142a14bd0 {
extern unsigned char DAT_1459dbf98[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b923d0();

void FUN_142a14bd0()
{
    FUN_1402d1b70(DAT_1459dbf98, "DeathclawAOEAttackExplosion_DO", 0x5a, "Explosion effect used by the deathclaw's area-of-effect attack");
    FUN_142936bcc(FUN_142b923d0);
}
}   // namespace f4m_142a14bd0

// @f4 0x142a14c10
namespace f4m_142a14c10 {
extern unsigned char DAT_1459dbb80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a14c10()
{
	FUN_1414a5bf0(DAT_1459dbb80, 0);
}
}   // namespace f4m_142a14c10

// @f4 0x142a14c20
namespace f4m_142a14c20 {
extern unsigned char DAT_1459dbba8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b923e0();

void FUN_142a14c20()
{
    FUN_1402d1b70(DAT_1459dbba8, "FailSafeCameraPath_DO", 0x64, "Dialogue CameraPath to use if all else fails");
    FUN_142936bcc(FUN_142b923e0);
}
}   // namespace f4m_142a14c20

// @f4 0x142a14c60
namespace f4m_142a14c60 {
extern unsigned char DAT_1459dc120[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b923f0();

void FUN_142a14c60()
{
    FUN_1402d1b70(DAT_1459dc120, "FatManExplosionsFormList_DO", 0x5e, "The list of explosions which can spawn from a fatman shell.");
    FUN_142936bcc(FUN_142b923f0);
}
}   // namespace f4m_142a14c60

// @f4 0x142a14ca0
namespace f4m_142a14ca0 {
extern unsigned char DAT_1459dc0e8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92400();

void FUN_142a14ca0()
{
    FUN_1402d1b70(DAT_1459dc0e8, "IgnoreExplosionKnockdownAV_DO", 0x62, "if not zero for an actor, the actor will never be knocked down by explosions");
    FUN_142936bcc(FUN_142b92400);
}
}   // namespace f4m_142a14ca0

// @f4 0x142a14ce0
namespace f4m_142a14ce0 {
// Initialises the global default object named "IgnoreWeapAccBonusInUI" and
// registers its destructor.  src: string in the executable

extern char DAT_1459dc238;              // storage of the global default object
extern const char DAT_142cd8940[];      // description text of that object
extern void DAT_142b92410();            // destructor thunk for the global

void* FUN_1402d1b70(void* storage, const char* name, unsigned char formType, const char* description);
int FUN_142936bcc(void (*function)());

void FUN_142a14ce0()
{
    FUN_1402d1b70(&DAT_1459dc238, "IgnoreWeapAccBonusInUI", 4, DAT_142cd8940);
    FUN_142936bcc(DAT_142b92410);
}
}   // namespace f4m_142a14ce0

// @f4 0x142a14d20
namespace f4m_142a14d20 {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject DAT_1459dc078;
extern const char DAT_142cd8610[];

void FUN_1402d1b70(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int FUN_142936bcc(void (*function)());
void DAT_142b92420();

// Dynamic initializer: registers the "KeywordCanBeThrown_DO" keyword slot and its release at exit.
void FUN_142a14d20()
{
    FUN_1402d1b70(&DAT_1459dc078, "KeywordCanBeThrown_DO", 4, DAT_142cd8610);
    FUN_142936bcc(DAT_142b92420);
}
}   // namespace f4m_142a14d20

// @f4 0x142a14d60
namespace f4m_142a14d60 {
extern unsigned char DAT_1459dc190[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92430();

void FUN_142a14d60()
{
    FUN_1402d1b70(DAT_1459dc190, "KeywordCanUnarmedBlock_DO", 4, "Keyword to indicate an unarmed weapon can be used for blocking");
    FUN_142936bcc(FUN_142b92430);
}
}   // namespace f4m_142a14d60

// @f4 0x142a14da0
namespace f4m_142a14da0 {
extern unsigned char DAT_1459dc200[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92440();

void FUN_142a14da0()
{
    FUN_1402d1b70(DAT_1459dc200, "KeywordCannotUsePowerArmor_DO", 4, "Keyword for preventing an actor from being able to use power armor");
    FUN_142936bcc(FUN_142b92440);
}
}   // namespace f4m_142a14da0

// @f4 0x142a14de0
namespace f4m_142a14de0 {
extern unsigned char DAT_1459dc158[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92450();

void FUN_142a14de0()
{
    FUN_1402d1b70(DAT_1459dc158, "KeywordDisableTunneling_DO", 4, "Keyword used to disable tunneling for an actor");
    FUN_142936bcc(FUN_142b92450);
}
}   // namespace f4m_142a14de0

// @f4 0x142a14e20
namespace f4m_142a14e20 {
extern unsigned char DAT_1459dc1c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92460();

void FUN_142a14e20()
{
    FUN_1402d1b70(DAT_1459dc1c8, "KeywordTeammateDontUseAmmo_DO", 4, "Keyword to indicate a teammate who shouldn't use ammo");
    FUN_142936bcc(FUN_142b92460);
}
}   // namespace f4m_142a14e20

// @f4 0x142a14e60
namespace f4m_142a14e60 {
extern unsigned char DAT_1459dbe80[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92470();

void FUN_142a14e60()
{
    FUN_1402d1b70(DAT_1459dbe80, "MobilityInjuredLeft", 4, "Keyword applied to indicate actor's left mobility condition has been injured");
    FUN_142936bcc(FUN_142b92470);
}
}   // namespace f4m_142a14e60

// @f4 0x142a14ea0
namespace f4m_142a14ea0 {
extern unsigned char DAT_1459dbe48[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92480();

void FUN_142a14ea0()
{
    FUN_1402d1b70(DAT_1459dbe48, "MobilityInjuredRight", 4, "Keyword applied to indicate actor's right mobility condition has been injured");
    FUN_142936bcc(FUN_142b92480);
}
}   // namespace f4m_142a14ea0

// @f4 0x142a14ee0
namespace f4m_142a14ee0 {
extern unsigned char DAT_1459dc0b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92490();

void FUN_142a14ee0()
{
    FUN_1402d1b70(DAT_1459dc0b0, "OneHandBlockEquipSlot_DO", 0x7c, "Equip slot used for blocking with one-handed weapons");
    FUN_142936bcc(FUN_142b92490);
}
}   // namespace f4m_142a14ee0

// @f4 0x142a14f20
namespace f4m_142a14f20 {
extern unsigned char DAT_1459dbc18[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b924a0();

void FUN_142a14f20()
{
    FUN_1402d1b70(DAT_1459dbc18, "PlayerCoverSoundWeaponAIn", 0x84, "Sound played when entering cover with Weapon A");
    FUN_142936bcc(FUN_142b924a0);
}
}   // namespace f4m_142a14f20

// @f4 0x142a14f60
namespace f4m_142a14f60 {
extern unsigned char DAT_1459dbcf8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b924b0();

void FUN_142a14f60()
{
    FUN_1402d1b70(DAT_1459dbcf8, "PlayerCoverSoundWeaponAKeyword", 4, "Keyword used to identify weapons that play cover sounds");
    FUN_142936bcc(FUN_142b924b0);
}
}   // namespace f4m_142a14f60

// @f4 0x142a14fa0
namespace f4m_142a14fa0 {
extern unsigned char DAT_1459dbc50[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b924c0();

void FUN_142a14fa0()
{
    FUN_1402d1b70(DAT_1459dbc50, "PlayerCoverSoundWeaponAOut", 0x84, "Sound played when exiting cover with Weapon A");
    FUN_142936bcc(FUN_142b924c0);
}
}   // namespace f4m_142a14fa0

// @f4 0x142a14fe0
namespace f4m_142a14fe0 {
extern unsigned char DAT_1459dbc88[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b924d0();

void FUN_142a14fe0()
{
    FUN_1402d1b70(DAT_1459dbc88, "PlayerCoverSoundWeaponDefaultIn", 0x84, "Sound played when entering cover with default weapon");
    FUN_142936bcc(FUN_142b924d0);
}
}   // namespace f4m_142a14fe0
