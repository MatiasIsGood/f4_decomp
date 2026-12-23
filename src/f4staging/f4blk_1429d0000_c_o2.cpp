// src/f4staging/f4blk_1429d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429dc0f0
namespace f4m_1429dc0f0 {
extern unsigned char DAT_1459dbab0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b71b50();

void FUN_1429dc0f0()
{
    FUN_1402d1b70(DAT_1459dbab0, "CommandModeActivatePackage_DO", 0x52, "Package used when the player gives a companion the command to activate something.");
    FUN_142936bcc(FUN_142b71b50);
}
}   // namespace f4m_1429dc0f0

// @f4 0x1429dc130
namespace f4m_1429dc130 {
extern unsigned char DAT_1459dba78[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b71b60();

void FUN_1429dc130()
{
    FUN_1402d1b70(DAT_1459dba78, "CommandModeTravelPackage_DO", 0x52, "Package used when the player gives a companion the command to travel to somewhere.");
    FUN_142936bcc(FUN_142b71b60);
}
}   // namespace f4m_1429dc130

// @f4 0x1429dc170
namespace f4m_1429dc170 {
extern float DAT_1459dba58;
extern float DAT_1459dba64;

// Recomputes the derived value as fifteen times the base value.
void FUN_1429dc170()
{
    DAT_1459dba64 = DAT_1459dba58 * 15.0f;
}
}   // namespace f4m_1429dc170

// @f4 0x1429dc190
namespace f4m_1429dc190 {
extern float DAT_143719350;
extern float DAT_1459dba58;

void FUN_1429dc190()
{
    DAT_1459dba58 = DAT_143719350;
}
}   // namespace f4m_1429dc190

// @f4 0x1429dc1b0
namespace f4m_1429dc1b0 {
extern float DAT_1459dba58;
extern float DAT_142c4cd98;
extern float DAT_1459dba70;

void FUN_1429dc1b0()
{
	DAT_1459dba70 = DAT_142c4cd98 * DAT_1459dba58;
}
}   // namespace f4m_1429dc1b0

// @f4 0x1429dc1d0
namespace f4m_1429dc1d0 {
extern unsigned char DAT_1459dba50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429dc1d0()
{
	FUN_1414a5bf0(DAT_1459dba50, 0);
}
}   // namespace f4m_1429dc1d0

// @f4 0x1429dc1e0
namespace f4m_1429dc1e0 {
extern unsigned char DAT_1459dbae8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b71b70();

void FUN_1429dc1e0()
{
    FUN_1402d1b70(DAT_1459dbae8, "LeaveWorkstationPackage_DO", 0x52, "Package used when the player activates a crafting station or terminal that is in use.");
    FUN_142936bcc(FUN_142b71b70);
}
}   // namespace f4m_1429dc1e0

// @f4 0x1429dc220
namespace f4m_1429dc220 {
extern unsigned char DAT_1459dbb20[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b71b80();

void FUN_1429dc220()
{
    FUN_1402d1b70(DAT_1459dbb20, "LinkedRefBroadcastSpeakerKeyword", 4, "Keyword used to have a linked ref say the same line of as its linked Ref");
    FUN_142936bcc(FUN_142b71b80);
}
}   // namespace f4m_1429dc220

// @f4 0x1429dc260
namespace f4m_1429dc260 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14371c968;   // INISetting "bHealthRegenFromRacePlayerOnly:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b71b90();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHealthRegenFromRacePlayerOnly:General": registers it with the INISettingCollection.
// src: STRING "bHealthRegenFromRacePlayerOnly:General" (the key of the setting at DAT_14371c968)
void InitINISetting_bHealthRegenFromRacePlayerOnly_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14371c968);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b71b90);
}
}   // namespace f4m_1429dc260
