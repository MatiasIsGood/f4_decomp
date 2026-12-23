// src/f4staging/f4blk_142a10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a15020
namespace f4m_142a15020 {
extern unsigned char DAT_1459dbcc0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b924e0();

void FUN_142a15020()
{
    FUN_1402d1b70(DAT_1459dbcc0, "PlayerCoverSoundWeaponDefaultOut", 0x84, "Sound played when exiting cover with default weapon");
    FUN_142936bcc(FUN_142b924e0);
}
}   // namespace f4m_142a15020

// @f4 0x142a15060
namespace f4m_142a15060 {
extern unsigned char DAT_1459dbd30[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b924f0();

void FUN_142a15060()
{
    FUN_1402d1b70(DAT_1459dbd30, "PlayerGrenadeMineArmedSound_DO", 0x84, "Sound played when the player's grenade/mine is armed and ready to throw");
    FUN_142936bcc(FUN_142b924f0);
}
}   // namespace f4m_142a15060

// @f4 0x142a150a0
namespace f4m_142a150a0 {
extern unsigned char DAT_1459dbf28[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92500();

void FUN_142a150a0()
{
    FUN_1402d1b70(DAT_1459dbf28, "ActionStumbleStart_DO", 6, "Action sent when the actor should attempt to stumble after being hit.");
    FUN_142936bcc(FUN_142b92500);
}
}   // namespace f4m_142a150a0

// @f4 0x142a150e0
namespace f4m_142a150e0 {
extern unsigned char DAT_1459dbfd0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92510();

void FUN_142a150e0()
{
    FUN_1402d1b70(DAT_1459dbfd0, "SubsegmentDefaultExplosion_DO", 0x5a, "Default explosion effect used when we remove a subsegment based on limb damage.");
    FUN_142936bcc(FUN_142b92510);
}
}   // namespace f4m_142a150e0

// @f4 0x142a15120
namespace f4m_142a15120 {
extern unsigned char DAT_1459dbbe0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b92520();

void FUN_142a15120()
{
    FUN_1402d1b70(DAT_1459dbbe0, "VATSStrangerChance", 0xb, "Global variable for odds of Mysterious Stranger");
    FUN_142936bcc(FUN_142b92520);
}
}   // namespace f4m_142a15120
