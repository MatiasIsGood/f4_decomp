// src/f4staging/f4blk_142a30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a3e020
namespace f4m_142a3e020 {
extern unsigned char DAT_1459dde98[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9830();

void FUN_142a3e020()
{
    FUN_1402d1b70(DAT_1459dde98, "RobotModMenuBaseBot", 0x2d, "This is the robot used for the robot mod menu if the player has no follower.");
    FUN_142936bcc(FUN_142ba9830);
}
}   // namespace f4m_142a3e020

// @f4 0x142a3e060
namespace f4m_142a3e060 {
extern unsigned char DAT_1459dded0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9840();

void FUN_142a3e060()
{
    FUN_1402d1b70(DAT_1459dded0, "RobotWorkBench_Codsworth", 0x2d, "A form Robot Workbench utilizes to check for replacing mods upon entering the build a bot menu");
    FUN_142936bcc(FUN_142ba9840);
}
}   // namespace f4m_142a3e060

// @f4 0x142a3e0a0
namespace f4m_142a3e0a0 {
extern unsigned char DAT_1459ddf08[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9850();

void FUN_142a3e0a0()
{
    FUN_1402d1b70(DAT_1459ddf08, "RobotWorkBench_CodsworthOriginalModList", 0x5e, "Mods attached to the original Codsworth reference.");
    FUN_142936bcc(FUN_142ba9850);
}
}   // namespace f4m_142a3e0a0

// @f4 0x142a3e0e0
namespace f4m_142a3e0e0 {
extern unsigned char DAT_1459ddf40[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9860();

void FUN_142a3e0e0()
{
    FUN_1402d1b70(DAT_1459ddf40, "RobotWorkBench_CodsworthReplacementModList", 0x5e, "DLC01 mods which should replace the mods contained in the CodsworthOriginalModList default object.  Order of mods should match between the two lists.");
    FUN_142936bcc(FUN_142ba9860);
}
}   // namespace f4m_142a3e0e0

// @f4 0x142a3e120
namespace f4m_142a3e120 {
extern unsigned char DAT_1459ddf78[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9870();

void FUN_142a3e120()
{
    FUN_1402d1b70(DAT_1459ddf78, "RobotWorkBench_Curie", 0x2d, "A form Robot Workbench utilizes to check for replacing mods upon entering the build a bot menu");
    FUN_142936bcc(FUN_142ba9870);
}
}   // namespace f4m_142a3e120

// @f4 0x142a3e160
namespace f4m_142a3e160 {
extern unsigned char DAT_1459ddfb0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9880();

void FUN_142a3e160()
{
    FUN_1402d1b70(DAT_1459ddfb0, "RobotWorkBench_CurieOriginalModList", 0x5e, "Mods attached to the original Curie reference.");
    FUN_142936bcc(FUN_142ba9880);
}
}   // namespace f4m_142a3e160

// @f4 0x142a3e1a0
namespace f4m_142a3e1a0 {
extern unsigned char DAT_1459ddfe8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9890();

void FUN_142a3e1a0()
{
    FUN_1402d1b70(DAT_1459ddfe8, "RobotWorkBench_CurieReplacementModList", 0x5e, "DLC01 mods which should replace the mods contained in the RobotWorkBench_CurieOriginalModList default object.  Order of mods should match between the two lists.");
    FUN_142936bcc(FUN_142ba9890);
}
}   // namespace f4m_142a3e1a0

// @f4 0x142a3e1e0
namespace f4m_142a3e1e0 {
extern unsigned char DAT_1459de2c0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba98a0();

void FUN_142a3e1e0()
{
    FUN_1402d1b70(DAT_1459de2c0, "RobotWorkBench_DefaultBotRecipe", 0x8f, "Recipe to build the default bot.");
    FUN_142936bcc(FUN_142ba98a0);
}
}   // namespace f4m_142a3e1e0

// @f4 0x142a3e220
namespace f4m_142a3e220 {
extern unsigned char DAT_1459de250[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba98b0();

void FUN_142a3e220()
{
    FUN_1402d1b70(DAT_1459de250, "RobotWorkBench_EquipWeapFirstKeywordList", 0x5e, "List of keywords used to equipped weapons first in the Robot Workbench.");
    FUN_142936bcc(FUN_142ba98b0);
}
}   // namespace f4m_142a3e220

// @f4 0x142a3e260
namespace f4m_142a3e260 {
extern unsigned char DAT_1459de218[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba98c0();

void FUN_142a3e260()
{
    FUN_1402d1b70(DAT_1459de218, "RobotWorkBench_LegsKeyword", 4, "Keyword used to build list of leg mods for the Robot Workbench.");
    FUN_142936bcc(FUN_142ba98c0);
}
}   // namespace f4m_142a3e260

// @f4 0x142a3e2a0
namespace f4m_142a3e2a0 {
extern unsigned char DAT_1459de090[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba98d0();

void FUN_142a3e2a0()
{
    FUN_1402d1b70(DAT_1459de090, "RobotWorkBench_ModExclusionList", 0x5e, "A list of mods which when added to a bot cause the removal of the corresponding entry in RobotWorkBench_ModExclusionRemovalList.");
    FUN_142936bcc(FUN_142ba98d0);
}
}   // namespace f4m_142a3e2a0

// @f4 0x142a3e2e0
namespace f4m_142a3e2e0 {
extern unsigned char DAT_1459de0c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba98e0();

void FUN_142a3e2e0()
{
    FUN_1402d1b70(DAT_1459de0c8, "RobotWorkBench_ModExclusionRemovalList", 0x5e, "A list of mods which are removed when the corresponding mod from  RobotWorkBench_ModExclusionList is added to the bot.");
    FUN_142936bcc(FUN_142ba98e0);
}
}   // namespace f4m_142a3e2e0

// @f4 0x142a3e320
namespace f4m_142a3e320 {
extern unsigned char DAT_1459de288[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba98f0();

void FUN_142a3e320()
{
    FUN_1402d1b70(DAT_1459de288, "RobotWorkBench_ModIndexAssignmentList", 0x5e, "A list of form lists used to specify mods which can only be placed at certain indices.");
    FUN_142936bcc(FUN_142ba98f0);
}
}   // namespace f4m_142a3e320

// @f4 0x142a3e360
namespace f4m_142a3e360 {
extern unsigned char DAT_1459de170[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9900();

void FUN_142a3e360()
{
    FUN_1402d1b70(DAT_1459de170, "RobotWorkBench_ModIndexPrefixLists", 0x5e, "A list of form lists used to define the prefixes for a mod at a particular index in the mod list menu.");
    FUN_142936bcc(FUN_142ba9900);
}
}   // namespace f4m_142a3e360

// @f4 0x142a3e3a0
namespace f4m_142a3e3a0 {
extern unsigned char DAT_1459de1a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9910();

void FUN_142a3e3a0()
{
    FUN_1402d1b70(DAT_1459de1a8, "RobotWorkBench_ModIndexPrefix_ModSlotOnly", 4, "Keyword that can be added to the entries of RobotWorkBench_ModIndexPrefixLists to indicate the prefix should only be shown for mods without entries selected.");
    FUN_142936bcc(FUN_142ba9910);
}
}   // namespace f4m_142a3e3a0

// @f4 0x142a3e3e0
namespace f4m_142a3e3e0 {
// The parser helper, its output target, and the registration target; they live in other units.
void FUN_1402d1b70(void* self, const char* name, unsigned char delimiter, void* out);
void FUN_142936bcc(void* target);

extern unsigned char DAT_1459de058;
extern unsigned char DAT_142ce92b0;
extern unsigned char DAT_142ba9920;

// Registers the RobotWorkBench_ModRaceChangeList handler: parses the entry name with the
// caret delimiter into the parse result, then initializes the registration target.
void FUN_142a3e3e0() {
    FUN_1402d1b70(&DAT_1459de058, "RobotWorkBench_ModRaceChangeList", '^', &DAT_142ce92b0);
    FUN_142936bcc(&DAT_142ba9920);
}
}   // namespace f4m_142a3e3e0

// @f4 0x142a3e420
namespace f4m_142a3e420 {
extern unsigned char DAT_1459de020[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9930();

void FUN_142a3e420()
{
    FUN_1402d1b70(DAT_1459de020, "RobotWorkBench_RaceChangeList", 0x5e, "A list of races which are changed to when a mod is selected from the RobotWorkBench_ModRaceChangeList form list.");
    FUN_142936bcc(FUN_142ba9930);
}
}   // namespace f4m_142a3e420

// @f4 0x142a3e460
namespace f4m_142a3e460 {
extern unsigned char DAT_1459de138[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9940();

void FUN_142a3e460()
{
    FUN_1402d1b70(DAT_1459de138, "RobotWorkBench_SlotSubLists", 0x5e, "A list of form lists used to fill the second level of slots.");
    FUN_142936bcc(FUN_142ba9940);
}
}   // namespace f4m_142a3e460

// @f4 0x142a3e4a0
namespace f4m_142a3e4a0 {
extern unsigned char DAT_1459de100[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9950();

void FUN_142a3e4a0()
{
    FUN_1402d1b70(DAT_1459de100, "RobotWorkBench_TopSlotList", 0x5e, "A list of attach points used to fill the top level slots.");
    FUN_142936bcc(FUN_142ba9950);
}
}   // namespace f4m_142a3e4a0

// @f4 0x142a3e4e0
namespace f4m_142a3e4e0 {
extern unsigned char DAT_1459de1e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9960();

void FUN_142a3e4e0()
{
    FUN_1402d1b70(DAT_1459de1e0, "RobotWorkBench_TorsoKeyword", 4, "Keyword used to build list of torso mods for the Robot Workbench.");
    FUN_142936bcc(FUN_142ba9960);
}
}   // namespace f4m_142a3e4e0

// @f4 0x142a3e520
namespace f4m_142a3e520 {
extern unsigned char DAT_1459dcd88[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9970();

void FUN_142a3e520()
{
    FUN_1402d1b70(DAT_1459dcd88, "ShowWornItemsKeyword_DO", 4, "This keyword will allow the teammate container menu to show worn items.");
    FUN_142936bcc(FUN_142ba9970);
}
}   // namespace f4m_142a3e520

// @f4 0x142a3e560
namespace f4m_142a3e560 {
extern unsigned char DAT_1459dcd18[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9980();

void FUN_142a3e560()
{
    FUN_1402d1b70(DAT_1459dcd18, "StealthBoyObject_DO", 0x30, "This is the object which is consumed when the player presses the StealthBoy button in the menu.");
    FUN_142936bcc(FUN_142ba9980);
}
}   // namespace f4m_142a3e560

// @f4 0x142a3e5a0
namespace f4m_142a3e5a0 {
extern unsigned char DAT_1459dcb90[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9990();

void FUN_142a3e5a0()
{
    FUN_1402d1b70(DAT_1459dcb90, "StimpackObject_DO", 0x30, "This is the object which is consumed when the player presses the Stimpak button in the menu.");
    FUN_142936bcc(FUN_142ba9990);
}
}   // namespace f4m_142a3e5a0

// @f4 0x142a3e5e0
namespace f4m_142a3e5e0 {
extern unsigned char DAT_1459dcbc8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba99a0();

void FUN_142a3e5e0()
{
    FUN_1402d1b70(DAT_1459dcbc8, "SuperStimpackObject_DO", 0x30, "This is the object which is consumed when the player presses the Super Stimpak button in the menu.");
    FUN_142936bcc(FUN_142ba99a0);
}
}   // namespace f4m_142a3e5e0

// @f4 0x142a3e620
namespace f4m_142a3e620 {
extern unsigned char DAT_1459dc810[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba99b0();

void FUN_142a3e620()
{
    FUN_1402d1b70(DAT_1459dc810, "UltraLegendaryObject_DO", 4, "Ultra-legendary object");
    FUN_142936bcc(FUN_142ba99b0);
}
}   // namespace f4m_142a3e620

// @f4 0x142a3e660
namespace f4m_142a3e660 {
extern unsigned char DAT_1459dcd50[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba99c0();

void FUN_142a3e660()
{
    FUN_1402d1b70(DAT_1459dcd50, "UnarmedPlayerWeapon_DO", 0x2b, "The unarmed weapon used to calculate the player's displayed attack stats when no weapon is equipped.");
    FUN_142936bcc(FUN_142ba99c0);
}
}   // namespace f4m_142a3e660

// @f4 0x142a3e6a0
namespace f4m_142a3e6a0 {
extern unsigned char DAT_1459dc7d8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba99d0();

void FUN_142a3e6a0()
{
    FUN_1402d1b70(DAT_1459dc7d8, "UnscrappableObject_DO", 4, "Unscrappable object");
    FUN_142936bcc(FUN_142ba99d0);
}
}   // namespace f4m_142a3e6a0

// @f4 0x142a3e6e0
namespace f4m_142a3e6e0 {
extern unsigned char DAT_1459dc3e8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba99e0();

void FUN_142a3e6e0()
{
    FUN_1402d1b70(DAT_1459dc3e8, "VATSApplyCriticalImageSpaceModifier", 0x5d, "Imagespace modifier applied when critical attack is used.");
    FUN_142936bcc(FUN_142ba99e0);
}
}   // namespace f4m_142a3e6e0

// @f4 0x142a3e720
namespace f4m_142a3e720 {
extern unsigned char DAT_1459dc3b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba99f0();

void FUN_142a3e720()
{
    FUN_1402d1b70(DAT_1459dc3b0, "VATSCriticalButtonImageSpaceModifier", 0x5d, "Imagespace modifier applied when critical attack button is pressed.");
    FUN_142936bcc(FUN_142ba99f0);
}
}   // namespace f4m_142a3e720

// @f4 0x142a3e760
namespace f4m_142a3e760 {
extern unsigned char DAT_1459dc5a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a00();

void FUN_142a3e760()
{
    FUN_1402d1b70(DAT_1459dc5a8, "VATSGlassOccludeMaterial", 0x66, "Glass material which will occlude targets from VATS targeting.");
    FUN_142936bcc(FUN_142ba9a00);
}
}   // namespace f4m_142a3e760

// @f4 0x142a3e7a0
namespace f4m_142a3e7a0 {
extern unsigned char DAT_1459dc458[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a10();

void FUN_142a3e7a0()
{
    FUN_1402d1b70(DAT_1459dc458, "VATSLongBurstKeyword", 4, "Keyword used on weapons that fire extra rounds during a VATS attack action (minigun)");
    FUN_142936bcc(FUN_142ba9a10);
}
}   // namespace f4m_142a3e7a0

// @f4 0x142a3e7e0
namespace f4m_142a3e7e0 {
extern unsigned char DAT_1459dc420[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a20();

void FUN_142a3e7e0()
{
    FUN_1402d1b70(DAT_1459dc420, "VATSMenuImageSpaceModifier", 0x5d, "Imagespace modifier applied when in VATS menu.");
    FUN_142936bcc(FUN_142ba9a20);
}
}   // namespace f4m_142a3e7e0

// @f4 0x142a3e820
namespace f4m_142a3e820 {
extern unsigned char DAT_1459dc500[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a30();

void FUN_142a3e820()
{
    FUN_1402d1b70(DAT_1459dc500, "VATSMysteriousStranger", 0x2d, "Actor used as the Mysterious Stranger.");
    FUN_142936bcc(FUN_142ba9a30);
}
}   // namespace f4m_142a3e820

// @f4 0x142a3e860
namespace f4m_142a3e860 {
extern unsigned char DAT_1459dc538[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a40();

void FUN_142a3e860()
{
    FUN_1402d1b70(DAT_1459dc538, "VATSMysteriousStrangerPerk", 0x5f, "Perk which allows Mysterious Stranger to appear.");
    FUN_142936bcc(FUN_142ba9a40);
}
}   // namespace f4m_142a3e860

// @f4 0x142a3e8a0
namespace f4m_142a3e8a0 {
extern char DAT_1459dc570;
extern char DAT_142ce1eb0;
extern char DAT_142ba9a50;
void FUN_1402d1b70(void *, const char *, unsigned char, void *);
void FUN_142936bcc(void *);

void FUN_142a3e8a0()
{
    FUN_1402d1b70(&DAT_1459dc570, "VATSMysteriousStrangerSoundCategorySnapshot", 0x98, &DAT_142ce1eb0);
    FUN_142936bcc(&DAT_142ba9a50);
}
}   // namespace f4m_142a3e8a0

// @f4 0x142a3e8e0
namespace f4m_142a3e8e0 {
extern unsigned char DAT_1459dc490[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a60();

void FUN_142a3e8e0()
{
    FUN_1402d1b70(DAT_1459dc490, "VATSRestrictedTarget_DO", 4, "Specifies a VATS target that will only display a full body highlight and cannot be attacked.");
    FUN_142936bcc(FUN_142ba9a60);
}
}   // namespace f4m_142a3e8e0

// @f4 0x142a3e920
namespace f4m_142a3e920 {
extern unsigned char DAT_1459dc4c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a70();

void FUN_142a3e920()
{
    FUN_1402d1b70(DAT_1459dc4c8, "VATSWeakSpotPerk", 0x5f, "Perk that enables VATS to show a target's resistances.");
    FUN_142936bcc(FUN_142ba9a70);
}
}   // namespace f4m_142a3e920

// @f4 0x142a3e960
namespace f4m_142a3e960 {
extern unsigned char DAT_1459dd8b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a80();

void FUN_142a3e960()
{
    FUN_1402d1b70(DAT_1459dd8b0, "VaultSuit_DO", 4, "This piece of armor is a vault suit.");
    FUN_142936bcc(FUN_142ba9a80);
}
}   // namespace f4m_142a3e960

// @f4 0x142a3e9a0
namespace f4m_142a3e9a0 {
extern unsigned char DAT_1459dc848[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9a90();

void FUN_142a3e9a0()
{
    FUN_1402d1b70(DAT_1459dc848, "WorkbenchScrappableKeyword", 4, "Keyword indicating a constructible object represents a workbench scrap list.");
    FUN_142936bcc(FUN_142ba9a90);
}
}   // namespace f4m_142a3e9a0

// @f4 0x142a3e9e0
namespace f4m_142a3e9e0 {
extern unsigned char DAT_1459dc6f8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9aa0();

void FUN_142a3e9e0()
{
    FUN_1402d1b70(DAT_1459dc6f8, "WorkshopBonusHappiness_DO", 0x62, "Workshop bonushappiness av");
    FUN_142936bcc(FUN_142ba9aa0);
}
}   // namespace f4m_142a3e9e0

// @f4 0x142a3ea20
namespace f4m_142a3ea20 {
extern unsigned char DAT_1459dc6c0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9ab0();

void FUN_142a3ea20()
{
    FUN_1402d1b70(DAT_1459dc6c0, "WorkshopHappiness_DO", 0x62, "Workshop happiness av");
    FUN_142936bcc(FUN_142ba9ab0);
}
}   // namespace f4m_142a3ea20

// @f4 0x142a3ea60
namespace f4m_142a3ea60 {
extern unsigned char DAT_1459dd760[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9ac0();

void FUN_142a3ea60()
{
    FUN_1402d1b70(DAT_1459dd760, "WorkshopLocRefType_DO", 5, "Keyword used to mark a special ref in a given location as the workshop container for that location.");
    FUN_142936bcc(FUN_142ba9ac0);
}
}   // namespace f4m_142a3ea60

// @f4 0x142a3eaa0
namespace f4m_142a3eaa0 {
extern unsigned char DAT_1459dc688[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9ad0();

void FUN_142a3eaa0()
{
    FUN_1402d1b70(DAT_1459dc688, "WorkshopPopulationNoBed_DO", 0x62, "The number of NPCs assigned to a workshop that do not require beds.");
    FUN_142936bcc(FUN_142ba9ad0);
}
}   // namespace f4m_142a3eaa0

// @f4 0x142a3eae0
namespace f4m_142a3eae0 {
extern unsigned char DAT_1459dc650[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9ae0();

void FUN_142a3eae0()
{
    FUN_1402d1b70(DAT_1459dc650, "WorkshopPopulation_DO", 0x62, "Number of NPCs assigned to a workshop.");
    FUN_142936bcc(FUN_142ba9ae0);
}
}   // namespace f4m_142a3eae0

// @f4 0x142a3eb20
namespace f4m_142a3eb20 {
extern unsigned char DAT_1459dc730[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9af0();

void FUN_142a3eb20()
{
    FUN_1402d1b70(DAT_1459dc730, "WorkshopRatingHappinessTarget_DO", 0x62, "Workshop happiness Target av");
    FUN_142936bcc(FUN_142ba9af0);
}
}   // namespace f4m_142a3eb20

// @f4 0x142a3eb60
namespace f4m_142a3eb60 {
extern unsigned char DAT_1459dc768[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9b00();

void FUN_142a3eb60()
{
    FUN_1402d1b70(DAT_1459dc768, "WorkshopRatingMissingFood_DO", 0x62, "Workshop Missing Food av");
    FUN_142936bcc(FUN_142ba9b00);
}
}   // namespace f4m_142a3eb60

// @f4 0x142a3eba0
namespace f4m_142a3eba0 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition DAT_1459dc7a0;

void FUN_1402d1b70(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
void DAT_142ba9b10();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a3eba0()
{
    FUN_1402d1b70(&DAT_1459dc7a0, "WorkshopRatingMissingWater_DO", 0x62,
                  "Workshop Missing Water av");
    return FUN_142936bcc(DAT_142ba9b10);
}
}   // namespace f4m_142a3eba0

// @f4 0x142a3ebe0
namespace f4m_142a3ebe0 {
extern unsigned char DAT_1459de330[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142ba9b20();

void FUN_142a3ebe0()
{
    FUN_1402d1b70(DAT_1459de330, "ZetaInvaders_HolotapeGame_DO", 0x32, "Zeta Invaders Holotape Game");
    FUN_142936bcc(FUN_142ba9b20);
}
}   // namespace f4m_142a3ebe0
