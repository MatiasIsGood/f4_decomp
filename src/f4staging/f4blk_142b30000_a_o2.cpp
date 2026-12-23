// src/f4staging/f4blk_142b30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b3a010
namespace f4m_142b3a010 {
struct MovementMessageRegistration;

extern MovementMessageRegistration DAT_146594718;
extern uint32_t DAT_146594720;

void FUN_141b10470(uint32_t* type, const char* name, uint32_t seed, bool reserved);
void FUN_1424f6140(MovementMessageRegistration* registration, uint32_t type);
int FUN_142936bcc(void (*cleanup)());
void DAT_142c025a0();

void FUN_142b3a010()
{
    uint32_t type = DAT_146594720;
    if (!type)
    {
        FUN_141b10470(&DAT_146594720, "MovementMessageFreezeDirection", 0, false);
        type = DAT_146594720;
    }
    FUN_1424f6140(&DAT_146594718, type);
    FUN_142936bcc(DAT_142c025a0);
}
}   // namespace f4m_142b3a010

// @f4 0x142b3a060
namespace f4m_142b3a060 {
class BSFixedString;

extern BSFixedString DAT_146594748;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c025b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b3a060()
{
    FUN_141b41d40(&DAT_146594748, "Tweener Stage");
    FUN_142936bcc(FUN_142c025b0);
}
}   // namespace f4m_142b3a060

// @f4 0x142b3a090
namespace f4m_142b3a090 {
class BSFixedString;

extern BSFixedString DAT_146594740;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c025c0();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryTweenerFixedString()
{
    FUN_141b41d40(&DAT_146594740, "IMovementQueryTweener");
    FUN_142936bcc(FUN_142c025c0);
}
}   // namespace f4m_142b3a090

// @f4 0x142b3a0c0
namespace f4m_142b3a0c0 {
extern float DAT_146594728;
extern float DAT_142c494e8;
extern float DAT_146594734;

void FUN_142b3a0c0()
{
	DAT_146594734 = DAT_142c494e8 * DAT_146594728;
}
}   // namespace f4m_142b3a0c0

// @f4 0x142b3a0e0
namespace f4m_142b3a0e0 {
extern float DAT_1438a4d50;
extern float DAT_146594728;

void FUN_142b3a0e0()
{
    DAT_146594728 = DAT_1438a4d50;
}
}   // namespace f4m_142b3a0e0

// @f4 0x142b3a220
namespace f4m_142b3a220 {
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
extern Setting DAT_1438a4d88;   // INISetting "bUseTweenedAnimations:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c025e0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTweenedAnimations:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTweenedAnimations:Pathfinding" (the key of the setting at DAT_1438a4d88)
void InitINISetting_bUseTweenedAnimations_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a4d88);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c025e0);
}
}   // namespace f4m_142b3a220

// @f4 0x142b3a280
namespace f4m_142b3a280 {
extern float DAT_146594734;
extern float DAT_146594738;

void FUN_142b3a280()
{
    DAT_146594738 = DAT_146594734;
}
}   // namespace f4m_142b3a280

// @f4 0x142b3a2a0
namespace f4m_142b3a2a0 {
extern float DAT_146594728;
extern float DAT_14659472c;

void FUN_142b3a2a0()
{
    DAT_14659472c = DAT_146594728;
}
}   // namespace f4m_142b3a2a0

// @f4 0x142b3a2c0
namespace f4m_142b3a2c0 {
extern float DAT_146594728;
extern float DAT_146594730;

void FUN_142b3a2c0()
{
    DAT_146594730 = DAT_146594728;
}
}   // namespace f4m_142b3a2c0

// @f4 0x142b3a2e0
namespace f4m_142b3a2e0 {
class BSFixedString;

extern BSFixedString DAT_1465947a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c02640();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b3a2e0()
{
    FUN_141b41d40(&DAT_1465947a0, "Fixed Delta Query Tweener State");
    FUN_142936bcc(FUN_142c02640);
}
}   // namespace f4m_142b3a2e0

// @f4 0x142b3a310
namespace f4m_142b3a310 {
class BSFixedString;

extern BSFixedString DAT_146594798;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c02650();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b3a310()
{
    FUN_141b41d40(&DAT_146594798, "Fixed Delta Set Correction Data");
    FUN_142936bcc(FUN_142c02650);
}
}   // namespace f4m_142b3a310

// @f4 0x142b3a340
namespace f4m_142b3a340 {
extern float DAT_146594778;
extern float DAT_142c494e8;
extern float DAT_146594784;

void FUN_142b3a340()
{
	DAT_146594784 = DAT_142c494e8 * DAT_146594778;
}
}   // namespace f4m_142b3a340

// @f4 0x142b3a360
namespace f4m_142b3a360 {
extern float DAT_1438a51b0;
extern float DAT_146594778;

void FUN_142b3a360()
{
    DAT_146594778 = DAT_1438a51b0;
}
}   // namespace f4m_142b3a360

// @f4 0x142b3a4a0
namespace f4m_142b3a4a0 {
extern float DAT_146594784;
extern float DAT_146594788;

void FUN_142b3a4a0()
{
    DAT_146594788 = DAT_146594784;
}
}   // namespace f4m_142b3a4a0

// @f4 0x142b3a4c0
namespace f4m_142b3a4c0 {
extern float DAT_146594778;
extern float DAT_14659477c;

void FUN_142b3a4c0()
{
    DAT_14659477c = DAT_146594778;
}
}   // namespace f4m_142b3a4c0

// @f4 0x142b3a4e0
namespace f4m_142b3a4e0 {
extern float DAT_146594778;
extern float DAT_146594780;

void FUN_142b3a4e0()
{
    DAT_146594780 = DAT_146594778;
}
}   // namespace f4m_142b3a4e0

// @f4 0x142b3a570
namespace f4m_142b3a570 {
extern uint32_t DAT_1438a55f8;
extern uint32_t DAT_1438a5604;
extern uint8_t DAT_1465947bd;

// Stores the value at 0x1438a55f8 shifted right by the count at 0x1438a5604 into the byte at 0x1465947bd.
void FUN_142b3a570()
{
    DAT_1465947bd = static_cast<uint8_t>(DAT_1438a55f8 >> DAT_1438a5604);
}
}   // namespace f4m_142b3a570

// @f4 0x142b3a590
namespace f4m_142b3a590 {
extern uint32_t DAT_1438a55d0; // a bit index
extern uint32_t DAT_1465947c0;

// Static initialiser: the mask for the configured bit.
void FUN_142b3a590()
{
    DAT_1465947c0 = 1 << DAT_1438a55d0;
}
}   // namespace f4m_142b3a590

// @f4 0x142b3a5b0
namespace f4m_142b3a5b0 {
extern uint32_t DAT_1465947c0;
extern float DAT_142c48d60;
extern float DAT_1465947c4;

// Stores the constant at 0x142c48d60 divided by the count at 0x1465947c0.
void FUN_142b3a5b0()
{
    DAT_1465947c4 = DAT_142c48d60 / static_cast<float>(DAT_1465947c0);
}
}   // namespace f4m_142b3a5b0

// @f4 0x142b3a5e0
namespace f4m_142b3a5e0 {
extern unsigned char DAT_1438a55c8;
extern unsigned char DAT_1465947bc;

void FUN_142b3a5e0()
{
	unsigned int v0 = DAT_1438a55c8;
	DAT_1465947bc = (unsigned char)v0;
}
}   // namespace f4m_142b3a5e0

// @f4 0x142b3a5f0
namespace f4m_142b3a5f0 {
extern float DAT_1438a566c;
extern float DAT_1465947d4;

void FUN_142b3a5f0()
{
    DAT_1465947d4 = DAT_1438a566c;
}
}   // namespace f4m_142b3a5f0

// @f4 0x142b3a610
namespace f4m_142b3a610 {
extern float DAT_1465947d4;
extern float DAT_142c4b1b8;
extern float DAT_1465947d8;

void FUN_142b3a610()
{
	DAT_1465947d8 = DAT_142c4b1b8 * DAT_1465947d4;
}
}   // namespace f4m_142b3a610

// @f4 0x142b3a630
namespace f4m_142b3a630 {
extern float DAT_142c48d60;
extern float DAT_1438a5674;
extern float DAT_1465947d0;

void FUN_142b3a630()
{
	DAT_1465947d0 = DAT_142c48d60 / DAT_1438a5674;
}
}   // namespace f4m_142b3a630

// @f4 0x142b3a650
namespace f4m_142b3a650 {
extern float DAT_1465947d0;
extern float DAT_1465947f0;
extern float DAT_1465947f4;
extern float DAT_1465947f8;

void FUN_142b3a650()
{
	DAT_1465947f0 = DAT_1465947d0;
	DAT_1465947f4 = DAT_1465947d0;
	DAT_1465947f8 = DAT_1465947d0;
}
}   // namespace f4m_142b3a650

// @f4 0x142b3a680
namespace f4m_142b3a680 {
extern float DAT_1438a5674;
extern float DAT_1465947e0;
extern float DAT_1465947e4;
extern float DAT_1465947e8;

void FUN_142b3a680()
{
	DAT_1465947e0 = DAT_1438a5674;
	DAT_1465947e4 = DAT_1438a5674;
	DAT_1465947e8 = DAT_1438a5674;
}
}   // namespace f4m_142b3a680

// @f4 0x142b3a6b0
namespace f4m_142b3a6b0 {
extern float DAT_146594800;
extern float DAT_142c494e8;
extern float DAT_14659480c;

void FUN_142b3a6b0()
{
	DAT_14659480c = DAT_142c494e8 * DAT_146594800;
}
}   // namespace f4m_142b3a6b0

// @f4 0x142b3a6d0
namespace f4m_142b3a6d0 {
extern float DAT_1438a56e4;
extern float DAT_146594800;

void FUN_142b3a6d0()
{
    DAT_146594800 = DAT_1438a56e4;
}
}   // namespace f4m_142b3a6d0

// @f4 0x142b3a750
namespace f4m_142b3a750 {
extern float DAT_14659480c;
extern float DAT_146594810;

void FUN_142b3a750()
{
    DAT_146594810 = DAT_14659480c;
}
}   // namespace f4m_142b3a750

// @f4 0x142b3a7e0
namespace f4m_142b3a7e0 {
extern float DAT_146594800;
extern float DAT_146594804;

void FUN_142b3a7e0()
{
    DAT_146594804 = DAT_146594800;
}
}   // namespace f4m_142b3a7e0

// @f4 0x142b3a800
namespace f4m_142b3a800 {
extern float DAT_146594800;
extern float DAT_146594808;

void FUN_142b3a800()
{
    DAT_146594808 = DAT_146594800;
}
}   // namespace f4m_142b3a800

// @f4 0x142b3a820
namespace f4m_142b3a820 {
class BSFixedString;

extern BSFixedString DAT_146594840;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c02740();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b3a820()
{
    FUN_141b41d40(&DAT_146594840, "Path Manager Stage");
    FUN_142936bcc(FUN_142c02740);
}
}   // namespace f4m_142b3a820

// @f4 0x142b3a850
namespace f4m_142b3a850 {
class BSFixedString;

extern BSFixedString DAT_146594838;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c02750();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryPathingStateFixedString()
{
    FUN_141b41d40(&DAT_146594838, "IMovementQueryPathingState");
    FUN_142936bcc(FUN_142c02750);
}
}   // namespace f4m_142b3a850

// @f4 0x142b3a880
namespace f4m_142b3a880 {
class BSFixedString;

extern BSFixedString DAT_146594830;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c02760();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetGoalFixedString()
{
    FUN_141b41d40(&DAT_146594830, "IMovementSetGoal");
    FUN_142936bcc(FUN_142c02760);
}
}   // namespace f4m_142b3a880

// @f4 0x142b3a8b0
namespace f4m_142b3a8b0 {
extern float DAT_146594818;
extern float DAT_142c494e8;
extern float DAT_146594824;

void FUN_142b3a8b0()
{
	DAT_146594824 = DAT_142c494e8 * DAT_146594818;
}
}   // namespace f4m_142b3a8b0

// @f4 0x142b3a8d0
namespace f4m_142b3a8d0 {
extern float DAT_1438a5844;
extern float DAT_146594818;

void FUN_142b3a8d0()
{
    DAT_146594818 = DAT_1438a5844;
}
}   // namespace f4m_142b3a8d0

// @f4 0x142b3aa10
namespace f4m_142b3aa10 {
extern float DAT_146594824;
extern float DAT_146594828;

void FUN_142b3aa10()
{
    DAT_146594828 = DAT_146594824;
}
}   // namespace f4m_142b3aa10

// @f4 0x142b3aa30
namespace f4m_142b3aa30 {
extern float DAT_146594818;
extern float DAT_14659481c;

void FUN_142b3aa30()
{
    DAT_14659481c = DAT_146594818;
}
}   // namespace f4m_142b3aa30

// @f4 0x142b3aa50
namespace f4m_142b3aa50 {
extern float DAT_146594818;
extern float DAT_146594820;

void FUN_142b3aa50()
{
    DAT_146594820 = DAT_146594818;
}
}   // namespace f4m_142b3aa50

// @f4 0x142b3aa70
namespace f4m_142b3aa70 {
class BSFixedString;

extern BSFixedString DAT_146594890;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c027a0();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryStateFixedString()
{
    FUN_141b41d40(&DAT_146594890, "IMovementQueryState");
    FUN_142936bcc(FUN_142c027a0);
}
}   // namespace f4m_142b3aa70

// @f4 0x142b3aaa0
namespace f4m_142b3aaa0 {
class BSFixedString;

extern BSFixedString DAT_146594888;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c027b0();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetStateFixedString()
{
    FUN_141b41d40(&DAT_146594888, "IMovementSetState");
    FUN_142936bcc(FUN_142c027b0);
}
}   // namespace f4m_142b3aaa0

// @f4 0x142b3aad0
namespace f4m_142b3aad0 {
extern float DAT_146594870;
extern float DAT_142c494e8;
extern float DAT_14659487c;

void FUN_142b3aad0()
{
	DAT_14659487c = DAT_142c494e8 * DAT_146594870;
}
}   // namespace f4m_142b3aad0

// @f4 0x142b3aaf0
namespace f4m_142b3aaf0 {
extern float DAT_1438a5d70;
extern float DAT_146594870;

void FUN_142b3aaf0()
{
    DAT_146594870 = DAT_1438a5d70;
}
}   // namespace f4m_142b3aaf0

// @f4 0x142b3aca0
namespace f4m_142b3aca0 {
extern float DAT_14659487c;
extern float DAT_146594880;

void FUN_142b3aca0()
{
    DAT_146594880 = DAT_14659487c;
}
}   // namespace f4m_142b3aca0

// @f4 0x142b3acc0
namespace f4m_142b3acc0 {
extern float DAT_146594870;
extern float DAT_146594874;

void FUN_142b3acc0()
{
    DAT_146594874 = DAT_146594870;
}
}   // namespace f4m_142b3acc0

// @f4 0x142b3ace0
namespace f4m_142b3ace0 {
extern float DAT_146594870;
extern float DAT_146594878;

void FUN_142b3ace0()
{
    DAT_146594878 = DAT_146594870;
}
}   // namespace f4m_142b3ace0

// @f4 0x142b3ad00
namespace f4m_142b3ad00 {
class BSFixedString;

extern BSFixedString DAT_1465948e0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c02820();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryPathFollowingFixedString()
{
    FUN_141b41d40(&DAT_1465948e0, "IMovementQueryPathFollowing");
    FUN_142936bcc(FUN_142c02820);
}
}   // namespace f4m_142b3ad00

// @f4 0x142b3ad30
namespace f4m_142b3ad30 {
class BSFixedString;

extern BSFixedString DAT_1465948d8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c02830();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetPathFollowingFixedString()
{
    FUN_141b41d40(&DAT_1465948d8, "IMovementSetPathFollowing");
    FUN_142936bcc(FUN_142c02830);
}
}   // namespace f4m_142b3ad30

// @f4 0x142b3ad60
namespace f4m_142b3ad60 {
extern float DAT_1465948b4;
extern float DAT_142c5617c;
extern float DAT_1465948d0;

void FUN_142b3ad60()
{
	DAT_1465948d0 = DAT_142c5617c * DAT_1465948b4;
}
}   // namespace f4m_142b3ad60

// @f4 0x142b3ad80
namespace f4m_142b3ad80 {
extern float DAT_1465948b4;
extern float DAT_142c494e8;
extern float DAT_1465948c0;

void FUN_142b3ad80()
{
	DAT_1465948c0 = DAT_142c494e8 * DAT_1465948b4;
}
}   // namespace f4m_142b3ad80

// @f4 0x142b3ada0
namespace f4m_142b3ada0 {
extern float DAT_1438a6024;
extern float DAT_1465948b4;

void FUN_142b3ada0()
{
    DAT_1465948b4 = DAT_1438a6024;
}
}   // namespace f4m_142b3ada0

// @f4 0x142b3adc0
namespace f4m_142b3adc0 {
extern float DAT_1465948b4;
extern float DAT_142c6756c;
extern float DAT_1465948c8;

void FUN_142b3adc0()
{
	DAT_1465948c8 = DAT_142c6756c * DAT_1465948b4;
}
}   // namespace f4m_142b3adc0

// @f4 0x142b3ade0
namespace f4m_142b3ade0 {
extern float DAT_1465948b4;
extern float DAT_142c66a6c;
extern float DAT_1465948b0;

void FUN_142b3ade0()
{
	DAT_1465948b0 = DAT_142c66a6c * DAT_1465948b4;
}
}   // namespace f4m_142b3ade0

// @f4 0x142b3ae00
namespace f4m_142b3ae00 {
extern float DAT_1465948c8;
extern float DAT_1465948cc;

void FUN_142b3ae00()
{
    DAT_1465948cc = DAT_1465948c8;
}
}   // namespace f4m_142b3ae00

// @f4 0x142b3ae20
namespace f4m_142b3ae20 {
extern float DAT_1465948d0;
extern float DAT_1465948d4;

void FUN_142b3ae20()
{
    DAT_1465948d4 = DAT_1465948d0;
}
}   // namespace f4m_142b3ae20

// @f4 0x142b3af60
namespace f4m_142b3af60 {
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
extern Setting DAT_1438a6118;   // INISetting "bShouldTryPathEndIdles:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c02850();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShouldTryPathEndIdles:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bShouldTryPathEndIdles:Pathfinding" (the key of the setting at DAT_1438a6118)
void InitINISetting_bShouldTryPathEndIdles_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a6118);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c02850);
}
}   // namespace f4m_142b3af60

// @f4 0x142b3afc0
namespace f4m_142b3afc0 {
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
extern Setting DAT_1438a6100;   // INISetting "bShouldTurnBackToPathDuringFollow:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c02890();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShouldTurnBackToPathDuringFollow:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bShouldTurnBackToPathDuringFollow:Pathfinding" (the key of the setting at DAT_1438a6100)
void InitINISetting_bShouldTurnBackToPathDuringFollow_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a6100);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c02890);
}
}   // namespace f4m_142b3afc0
