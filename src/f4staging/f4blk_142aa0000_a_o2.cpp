// src/f4staging/f4blk_142aa0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aaa2a0
namespace f4m_142aaa2a0 {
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
extern Setting DAT_143796160;   // INISetting "bLowHealthIModEnabled:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be06c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLowHealthIModEnabled:Display": registers it with the INISettingCollection.
// src: STRING "bLowHealthIModEnabled:Display" (the key of the setting at DAT_143796160)
void InitINISetting_bLowHealthIModEnabled_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143796160);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be06c0);
}
}   // namespace f4m_142aaa2a0

// @f4 0x142aaa360
namespace f4m_142aaa360 {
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
extern Setting DAT_143795f00;   // INISetting "bPlayDialogueRotations:Dialogue"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be0740();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPlayDialogueRotations:Dialogue": registers it with the INISettingCollection.
// src: STRING "bPlayDialogueRotations:Dialogue" (the key of the setting at DAT_143795f00)
void InitINISetting_bPlayDialogueRotations_Dialogue()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143795f00);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be0740);
}
}   // namespace f4m_142aaa360

// @f4 0x142aaa3c0
namespace f4m_142aaa3c0 {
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
extern Setting DAT_1437960d0;   // INISetting "bPlayerGrabThrowEnable:Gameplay"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be0780();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPlayerGrabThrowEnable:Gameplay": registers it with the INISettingCollection.
// src: STRING "bPlayerGrabThrowEnable:Gameplay" (the key of the setting at DAT_1437960d0)
void InitINISetting_bPlayerGrabThrowEnable_Gameplay()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437960d0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be0780);
}
}   // namespace f4m_142aaa3c0

// @f4 0x142aaa660
namespace f4m_142aaa660 {
extern float DAT_143795a40;
extern float DAT_145ac7bec;

float FUN_142aaa660()
{
    DAT_145ac7bec = 1.0f / DAT_143795a40;
    return 1.0f / DAT_143795a40;
}
}   // namespace f4m_142aaa660

// @f4 0x142aaaae0
namespace f4m_142aaaae0 {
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

extern Setting DAT_143796178;
void DestroyINISetting_fLowHealthIModInterval_Display();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fLowHealthIModInterval:Display"
void InitINISetting_fLowHealthIModInterval_Display()
{
    INISettingCollection::Register(&DAT_143796178, 2.0f);
    FUN_142936bcc(DestroyINISetting_fLowHealthIModInterval_Display);
}
}   // namespace f4m_142aaaae0

// @f4 0x142aaaca0
namespace f4m_142aaaca0 {
extern float DAT_145ac7be4;
extern float DAT_145ac7be8;

void FUN_142aaaca0()
{
    DAT_145ac7be8 = DAT_145ac7be4;
}
}   // namespace f4m_142aaaca0

// @f4 0x142aaad30
namespace f4m_142aaad30 {
extern float DAT_145ac7be4;
extern float DAT_145ac7bf0;

void FUN_142aaad30()
{
    DAT_145ac7bf0 = DAT_145ac7be4;
}
}   // namespace f4m_142aaad30
