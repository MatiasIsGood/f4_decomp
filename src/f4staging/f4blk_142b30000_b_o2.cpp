// src/f4staging/f4blk_142b30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b3b090
namespace f4m_142b3b090 {
extern float DAT_1465948c0;
extern float DAT_1465948c4;

void FUN_142b3b090()
{
    DAT_1465948c4 = DAT_1465948c0;
}
}   // namespace f4m_142b3b090

// @f4 0x142b3b270
namespace f4m_142b3b270 {
extern float DAT_1465948b4;
extern float DAT_1465948b8;

void FUN_142b3b270()
{
    DAT_1465948b8 = DAT_1465948b4;
}
}   // namespace f4m_142b3b270

// @f4 0x142b3b290
namespace f4m_142b3b290 {
extern float DAT_1465948b4;
extern float DAT_1465948bc;

void FUN_142b3b290()
{
    DAT_1465948bc = DAT_1465948b4;
}
}   // namespace f4m_142b3b290

// @f4 0x142b3b380
namespace f4m_142b3b380 {
class BSFixedString;

extern BSFixedString DAT_146594918;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c02aa0();

// src: The initializer's string literal supplies the name.
void InitializeCurrentMovementStateFixedString()
{
    FUN_141b41d40(&DAT_146594918, "CurrentMovementState");
    FUN_142936bcc(FUN_142c02aa0);
}
}   // namespace f4m_142b3b380

// @f4 0x142b3b3b0
namespace f4m_142b3b3b0 {
extern float DAT_146594900;
extern float DAT_142c494e8;
extern float DAT_14659490c;

void FUN_142b3b3b0()
{
	DAT_14659490c = DAT_142c494e8 * DAT_146594900;
}
}   // namespace f4m_142b3b3b0

// @f4 0x142b3b3d0
namespace f4m_142b3b3d0 {
extern float DAT_1438a66d0;
extern float DAT_146594900;

void FUN_142b3b3d0()
{
    DAT_146594900 = DAT_1438a66d0;
}
}   // namespace f4m_142b3b3d0

// @f4 0x142b3b3f0
namespace f4m_142b3b3f0 {
extern float DAT_14659490c;
extern float DAT_146594910;

void FUN_142b3b3f0()
{
    DAT_146594910 = DAT_14659490c;
}
}   // namespace f4m_142b3b3f0

// @f4 0x142b3b410
namespace f4m_142b3b410 {
extern float DAT_146594900;
extern float DAT_146594904;

void FUN_142b3b410()
{
    DAT_146594904 = DAT_146594900;
}
}   // namespace f4m_142b3b410

// @f4 0x142b3b430
namespace f4m_142b3b430 {
extern float DAT_146594900;
extern float DAT_146594908;

void FUN_142b3b430()
{
    DAT_146594908 = DAT_146594900;
}
}   // namespace f4m_142b3b430

// @f4 0x142b3b7d0
namespace f4m_142b3b7d0 {
extern float DAT_146594920;
extern float DAT_142c494e8;
extern float DAT_14659492c;

void FUN_142b3b7d0()
{
	DAT_14659492c = DAT_142c494e8 * DAT_146594920;
}
}   // namespace f4m_142b3b7d0

// @f4 0x142b3b7f0
namespace f4m_142b3b7f0 {
extern float DAT_1438a6ae4;
extern float DAT_146594920;

void FUN_142b3b7f0()
{
    DAT_146594920 = DAT_1438a6ae4;
}
}   // namespace f4m_142b3b7f0

// @f4 0x142b3b810
namespace f4m_142b3b810 {
extern float DAT_14659492c;
extern float DAT_146594930;

void FUN_142b3b810()
{
    DAT_146594930 = DAT_14659492c;
}
}   // namespace f4m_142b3b810

// @f4 0x142b3b8a0
namespace f4m_142b3b8a0 {
extern float DAT_146594920;
extern float DAT_146594924;

void FUN_142b3b8a0()
{
    DAT_146594924 = DAT_146594920;
}
}   // namespace f4m_142b3b8a0

// @f4 0x142b3b8c0
namespace f4m_142b3b8c0 {
extern float DAT_146594920;
extern float DAT_146594928;

void FUN_142b3b8c0()
{
    DAT_146594928 = DAT_146594920;
}
}   // namespace f4m_142b3b8c0

// @f4 0x142b3b8e0
namespace f4m_142b3b8e0 {
extern float DAT_14659493c;
extern float DAT_142c494e8;
extern float DAT_146594948;

void FUN_142b3b8e0()
{
	DAT_146594948 = DAT_142c494e8 * DAT_14659493c;
}
}   // namespace f4m_142b3b8e0

// @f4 0x142b3b900
namespace f4m_142b3b900 {
extern float DAT_1438a6bdc;
extern float DAT_14659493c;

void FUN_142b3b900()
{
    DAT_14659493c = DAT_1438a6bdc;
}
}   // namespace f4m_142b3b900

// @f4 0x142b3b920
namespace f4m_142b3b920 {
extern char DAT_146594950;
int FUN_1424c2270();
void FUN_1425283c0(void* apThis, int aiValue);
void FUN_142c02cf0();
int FUN_142936bcc(void (*apFunc)());

void FUN_142b3b920()
{
	FUN_1425283c0(&DAT_146594950, FUN_1424c2270());
	FUN_142936bcc(FUN_142c02cf0);
}
}   // namespace f4m_142b3b920

// @f4 0x142b3b950
namespace f4m_142b3b950 {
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
extern Setting DAT_1438a6c30;   // INISetting "bCreateDebugInfo:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c02d00();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCreateDebugInfo:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bCreateDebugInfo:Pathfinding" (the key of the setting at DAT_1438a6c30)
void InitINISetting_bCreateDebugInfo_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a6c30);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c02d00);
}
}   // namespace f4m_142b3b950

// @f4 0x142b3b9b0
namespace f4m_142b3b9b0 {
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
extern Setting DAT_1438a6c48;   // INISetting "bUseRayCasts:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c02d40();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseRayCasts:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseRayCasts:Pathfinding" (the key of the setting at DAT_1438a6c48)
void InitINISetting_bUseRayCasts_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a6c48);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c02d40);
}
}   // namespace f4m_142b3b9b0

// @f4 0x142b3ba10
namespace f4m_142b3ba10 {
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
extern Setting DAT_1438a6c18;   // INISetting "bUseStraightLineCheckFirst:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c02d80();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseStraightLineCheckFirst:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseStraightLineCheckFirst:Pathfinding" (the key of the setting at DAT_1438a6c18)
void InitINISetting_bUseStraightLineCheckFirst_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a6c18);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c02d80);
}
}   // namespace f4m_142b3ba10

// @f4 0x142b3ba70
namespace f4m_142b3ba70 {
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
extern Setting DAT_1438a6c60;   // INISetting "bUseTangentSmoothing:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c02dc0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTangentSmoothing:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTangentSmoothing:Pathfinding" (the key of the setting at DAT_1438a6c60)
void InitINISetting_bUseTangentSmoothing_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a6c60);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c02dc0);
}
}   // namespace f4m_142b3ba70

// @f4 0x142b3bad0
namespace f4m_142b3bad0 {
extern float DAT_146594948;
extern float DAT_14659494c;

void FUN_142b3bad0()
{
    DAT_14659494c = DAT_146594948;
}
}   // namespace f4m_142b3bad0

// @f4 0x142b3baf0
namespace f4m_142b3baf0 {
extern float DAT_14659493c;
extern float DAT_146594940;

void FUN_142b3baf0()
{
    DAT_146594940 = DAT_14659493c;
}
}   // namespace f4m_142b3baf0

// @f4 0x142b3bb10
namespace f4m_142b3bb10 {
extern float DAT_14659493c;
extern float DAT_146594944;

void FUN_142b3bb10()
{
    DAT_146594944 = DAT_14659493c;
}
}   // namespace f4m_142b3bb10

// @f4 0x142b3bb30
namespace f4m_142b3bb30 {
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
extern Setting DAT_1438a6c78;   // INISetting "uiSmallNavmeshInfoPathSC:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c02e00();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiSmallNavmeshInfoPathSC:Pathfinding": registers it with the INISettingCollection.
// src: STRING "uiSmallNavmeshInfoPathSC:Pathfinding" (the key of the setting at DAT_1438a6c78)
void InitINISetting_uiSmallNavmeshInfoPathSC_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a6c78);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c02e00);
}
}   // namespace f4m_142b3bb30

// @f4 0x142b3bb90
namespace f4m_142b3bb90 {
extern float DAT_1438a6dd4;
extern float DAT_146594958;

void FUN_142b3bb90()
{
    DAT_146594958 = DAT_1438a6dd4;
}
}   // namespace f4m_142b3bb90

// @f4 0x142b3bbb0
namespace f4m_142b3bbb0 {
extern float DAT_146594958;
extern float DAT_142c494e8;
extern float DAT_14659495c;

void FUN_142b3bbb0()
{
	DAT_14659495c = DAT_142c494e8 * DAT_146594958;
}
}   // namespace f4m_142b3bbb0

// @f4 0x142b3bbd0
namespace f4m_142b3bbd0 {
extern float DAT_1438a6dd0;
extern float DAT_14659495c;
extern unsigned int DAT_146594960;

void FUN_142b3bbd0()
{
	unsigned __int64 v0 = (__int64)(DAT_1438a6dd0 / DAT_14659495c);
	float v1 = DAT_1438a6dd0 / DAT_14659495c;
	DAT_146594960 = (unsigned int)(v0);
}
}   // namespace f4m_142b3bbd0

// @f4 0x142b3bbf0
namespace f4m_142b3bbf0 {
class BSFixedString;

extern BSFixedString DAT_146594990;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c02e40();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryStaticAvoiderFixedString()
{
    FUN_141b41d40(&DAT_146594990, "IMovementQueryStaticAvoider");
    FUN_142936bcc(FUN_142c02e40);
}
}   // namespace f4m_142b3bbf0

// @f4 0x142b3bc20
namespace f4m_142b3bc20 {
class BSFixedString;

extern BSFixedString DAT_146594988;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c02e50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b3bc20()
{
    FUN_141b41d40(&DAT_146594988, "IMovementSetStaticAvoider");
    FUN_142936bcc(FUN_142c02e50);
}
}   // namespace f4m_142b3bc20

// @f4 0x142b3bc50
namespace f4m_142b3bc50 {
extern float DAT_146594968;
extern float DAT_142c494e8;
extern float DAT_146594974;

void FUN_142b3bc50()
{
	DAT_146594974 = DAT_142c494e8 * DAT_146594968;
}
}   // namespace f4m_142b3bc50

// @f4 0x142b3bc70
namespace f4m_142b3bc70 {
extern float DAT_1438a6e68;
extern float DAT_146594968;

void FUN_142b3bc70()
{
    DAT_146594968 = DAT_1438a6e68;
}
}   // namespace f4m_142b3bc70

// @f4 0x142b3bc90
namespace f4m_142b3bc90 {
extern float DAT_146594968;
extern float DAT_142c66a6c;
extern float DAT_14659497c;

void FUN_142b3bc90()
{
	DAT_14659497c = DAT_142c66a6c * DAT_146594968;
}
}   // namespace f4m_142b3bc90

// @f4 0x142b3bdd0
namespace f4m_142b3bdd0 {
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
extern Setting DAT_1438a6ea0;   // INISetting "bStaticAvoidanceTriggerMovementBlocked:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c02e70();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bStaticAvoidanceTriggerMovementBlocked:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bStaticAvoidanceTriggerMovementBlocked:Pathfinding" (the key of the setting at DAT_1438a6ea0)
void InitINISetting_bStaticAvoidanceTriggerMovementBlocked_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a6ea0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c02e70);
}
}   // namespace f4m_142b3bdd0

// @f4 0x142b3bf80
namespace f4m_142b3bf80 {
extern float DAT_146594974;
extern float DAT_146594978;

void FUN_142b3bf80()
{
    DAT_146594978 = DAT_146594974;
}
}   // namespace f4m_142b3bf80

// @f4 0x142b3bfa0
namespace f4m_142b3bfa0 {
extern float DAT_146594968;
extern float DAT_14659496c;

void FUN_142b3bfa0()
{
    DAT_14659496c = DAT_146594968;
}
}   // namespace f4m_142b3bfa0

// @f4 0x142b3bfc0
namespace f4m_142b3bfc0 {
extern float DAT_146594968;
extern float DAT_146594970;

void FUN_142b3bfc0()
{
    DAT_146594970 = DAT_146594968;
}
}   // namespace f4m_142b3bfc0
