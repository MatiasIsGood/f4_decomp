// src/f4staging/f4blk_142b30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b3c050
namespace f4m_142b3c050 {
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

extern Setting DAT_1438a6ed0;
void DestroyINISetting_fTotalTimePadding_Pathfinding();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fTotalTimePadding:Pathfinding"
void InitINISetting_fTotalTimePadding_Pathfinding()
{
    INISettingCollection::Register(&DAT_1438a6ed0, 0.5f);
    FUN_142936bcc(DestroyINISetting_fTotalTimePadding_Pathfinding);
}
}   // namespace f4m_142b3c050

// @f4 0x142b3c130
namespace f4m_142b3c130 {
extern float DAT_1438a7af4;
extern float DAT_146594a08;

void FUN_142b3c130()
{
    DAT_146594a08 = DAT_1438a7af4;
}
}   // namespace f4m_142b3c130

// @f4 0x142b3c150
namespace f4m_142b3c150 {
extern float DAT_146594a08;
extern float DAT_142c9737c;
extern float DAT_146594a04;

void FUN_142b3c150()
{
	DAT_146594a04 = DAT_142c9737c * DAT_146594a08;
}
}   // namespace f4m_142b3c150

// @f4 0x142b3c170
namespace f4m_142b3c170 {
extern float DAT_142c48d60;
extern float DAT_1438a7afc;
extern float DAT_146594a00;

void FUN_142b3c170()
{
	DAT_146594a00 = DAT_142c48d60 / DAT_1438a7afc;
}
}   // namespace f4m_142b3c170

// @f4 0x142b3c190
namespace f4m_142b3c190 {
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
extern Setting DAT_1438a7b08;   // INISetting "iMaxAvoidBoxCheckPerFrame:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c030a0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxAvoidBoxCheckPerFrame:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iMaxAvoidBoxCheckPerFrame:Pathfinding" (the key of the setting at DAT_1438a7b08)
void InitINISetting_iMaxAvoidBoxCheckPerFrame_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a7b08);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c030a0);
}
}   // namespace f4m_142b3c190

// @f4 0x142b3c1f0
namespace f4m_142b3c1f0 {
extern float DAT_146594a00;
extern float DAT_146594a20;
extern float DAT_146594a24;
extern float DAT_146594a28;

void FUN_142b3c1f0()
{
	DAT_146594a20 = DAT_146594a00;
	DAT_146594a24 = DAT_146594a00;
	DAT_146594a28 = DAT_146594a00;
}
}   // namespace f4m_142b3c1f0

// @f4 0x142b3c220
namespace f4m_142b3c220 {
extern float DAT_1438a7afc;
extern float DAT_146594a10;
extern float DAT_146594a14;
extern float DAT_146594a18;

void FUN_142b3c220()
{
	DAT_146594a10 = DAT_1438a7afc;
	DAT_146594a14 = DAT_1438a7afc;
	DAT_146594a18 = DAT_1438a7afc;
}
}   // namespace f4m_142b3c220

// @f4 0x142b3c250
namespace f4m_142b3c250 {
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
extern Setting DAT_1438a7b20;   // INISetting "iMaxObstacleBuildPerFrame:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c030e0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxObstacleBuildPerFrame:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iMaxObstacleBuildPerFrame:Pathfinding" (the key of the setting at DAT_1438a7b20)
void InitINISetting_iMaxObstacleBuildPerFrame_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438a7b20);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c030e0);
}
}   // namespace f4m_142b3c250

// @f4 0x142b3c2b0
namespace f4m_142b3c2b0 {
extern float DAT_146594a30;
extern float DAT_142c494e8;
extern float DAT_146594a3c;

void FUN_142b3c2b0()
{
	DAT_146594a3c = DAT_142c494e8 * DAT_146594a30;
}
}   // namespace f4m_142b3c2b0

// @f4 0x142b3c2d0
namespace f4m_142b3c2d0 {
extern float DAT_1438a7d68;
extern float DAT_146594a30;

void FUN_142b3c2d0()
{
    DAT_146594a30 = DAT_1438a7d68;
}
}   // namespace f4m_142b3c2d0

// @f4 0x142b3c2f0
namespace f4m_142b3c2f0 {
extern float DAT_146594a3c;
extern float DAT_146594a40;

void FUN_142b3c2f0()
{
    DAT_146594a40 = DAT_146594a3c;
}
}   // namespace f4m_142b3c2f0

// @f4 0x142b3c380
namespace f4m_142b3c380 {
extern float DAT_146594a30;
extern float DAT_146594a34;

void FUN_142b3c380()
{
    DAT_146594a34 = DAT_146594a30;
}
}   // namespace f4m_142b3c380

// @f4 0x142b3c3a0
namespace f4m_142b3c3a0 {
extern float DAT_146594a30;
extern float DAT_146594a38;

void FUN_142b3c3a0()
{
    DAT_146594a38 = DAT_146594a30;
}
}   // namespace f4m_142b3c3a0

// @f4 0x142b3c3c0
namespace f4m_142b3c3c0 {
extern float DAT_146594a48;
extern float DAT_142c494e8;
extern float DAT_146594a54;

void FUN_142b3c3c0()
{
	DAT_146594a54 = DAT_142c494e8 * DAT_146594a48;
}
}   // namespace f4m_142b3c3c0

// @f4 0x142b3c3e0
namespace f4m_142b3c3e0 {
extern float DAT_1438a7db8;
extern float DAT_146594a48;

void FUN_142b3c3e0()
{
    DAT_146594a48 = DAT_1438a7db8;
}
}   // namespace f4m_142b3c3e0

// @f4 0x142b3c400
namespace f4m_142b3c400 {
extern int DAT_146594a6c;
extern unsigned char DAT_146594a60[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_142535210(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c03160();

void FUN_142b3c400()
{
    if (DAT_146594a6c == 0)
    {
        FUN_141b10470(&DAT_146594a6c, "MovementMessageActivateDoor", 0, 0);
    }
    FUN_142535210(DAT_146594a60, DAT_146594a6c);
    FUN_142936bcc(FUN_142c03160);
}
}   // namespace f4m_142b3c400

// @f4 0x142b3c450
namespace f4m_142b3c450 {
extern float DAT_146594a54;
extern float DAT_146594a58;

void FUN_142b3c450()
{
    DAT_146594a58 = DAT_146594a54;
}
}   // namespace f4m_142b3c450

// @f4 0x142b3c470
namespace f4m_142b3c470 {
extern float DAT_146594a48;
extern float DAT_146594a4c;

void FUN_142b3c470()
{
    DAT_146594a4c = DAT_146594a48;
}
}   // namespace f4m_142b3c470

// @f4 0x142b3c490
namespace f4m_142b3c490 {
extern float DAT_146594a48;
extern float DAT_146594a50;

void FUN_142b3c490()
{
    DAT_146594a50 = DAT_146594a48;
}
}   // namespace f4m_142b3c490

// @f4 0x142b3c4b0
namespace f4m_142b3c4b0 {
extern int DAT_146594a78;
extern unsigned char DAT_146594a70[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_1425359f0(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c03170();

void FUN_142b3c4b0()
{
    if (DAT_146594a78 == 0)
    {
        FUN_141b10470(&DAT_146594a78, "MovementMessageWarpToLocation", 0, 0);
    }
    FUN_1425359f0(DAT_146594a70, DAT_146594a78);
    FUN_142936bcc(FUN_142c03170);
}
}   // namespace f4m_142b3c4b0

// @f4 0x142b3c500
namespace f4m_142b3c500 {
extern int DAT_146594a88;
extern unsigned char DAT_146594a80[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_142536120(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c03180();

void FUN_142b3c500()
{
    if (DAT_146594a88 == 0)
    {
        FUN_141b10470(&DAT_146594a88, "MovementMessageWarpToMultiple", 0, 0);
    }
    FUN_142536120(DAT_146594a80, DAT_146594a88);
    FUN_142936bcc(FUN_142c03180);
}
}   // namespace f4m_142b3c500

// @f4 0x142b3c550
namespace f4m_142b3c550 {
extern int DAT_146594a98;
extern unsigned char DAT_146594a90[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_1425369f0(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c03190();

void FUN_142b3c550()
{
    if (DAT_146594a98 == 0)
    {
        FUN_141b10470(&DAT_146594a98, "MovementMessageBlocked", 0, 0);
    }
    FUN_1425369f0(DAT_146594a90, DAT_146594a98);
    FUN_142936bcc(FUN_142c03190);
}
}   // namespace f4m_142b3c550

// @f4 0x142b3c5a0
namespace f4m_142b3c5a0 {
extern float DAT_146594a9c;
extern float DAT_142c494e8;
extern float DAT_146594aa8;

void FUN_142b3c5a0()
{
	DAT_146594aa8 = DAT_142c494e8 * DAT_146594a9c;
}
}   // namespace f4m_142b3c5a0

// @f4 0x142b3c5c0
namespace f4m_142b3c5c0 {
extern float DAT_1438a8828;
extern float DAT_146594a9c;

void FUN_142b3c5c0()
{
    DAT_146594a9c = DAT_1438a8828;
}
}   // namespace f4m_142b3c5c0

// @f4 0x142b3c5e0
namespace f4m_142b3c5e0 {
extern float DAT_146594aa8;
extern float DAT_146594aac;

void FUN_142b3c5e0()
{
    DAT_146594aac = DAT_146594aa8;
}
}   // namespace f4m_142b3c5e0

// @f4 0x142b3c600
namespace f4m_142b3c600 {
extern float DAT_146594a9c;
extern float DAT_146594aa0;

void FUN_142b3c600()
{
    DAT_146594aa0 = DAT_146594a9c;
}
}   // namespace f4m_142b3c600

// @f4 0x142b3c620
namespace f4m_142b3c620 {
extern float DAT_146594a9c;
extern float DAT_146594aa4;

void FUN_142b3c620()
{
    DAT_146594aa4 = DAT_146594a9c;
}
}   // namespace f4m_142b3c620

// @f4 0x142b3c6b0
namespace f4m_142b3c6b0 {
// Registration record for one movement message type.
struct MessageRegistration
{
    uint64_t data;
};

extern uint32_t DAT_146594ab8;
extern MessageRegistration DAT_146594ab0;

void FUN_141b10470(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);
void FUN_142538150(MessageRegistration* registration, uint32_t typeId);
int FUN_142936bcc(void (*function)());
void DAT_142c031e0();

// Static initialiser: hashes the message name once, registers the message type and schedules its teardown.
void FUN_142b3c6b0()
{
    if (!DAT_146594ab8)
        FUN_141b10470(&DAT_146594ab8, "MovementMessagePlayIdle", 0, 0);
    FUN_142538150(&DAT_146594ab0, DAT_146594ab8);
    FUN_142936bcc(DAT_142c031e0);
}
}   // namespace f4m_142b3c6b0

// @f4 0x142b3c700
namespace f4m_142b3c700 {
extern int DAT_146594ac8;
extern unsigned char DAT_146594ac0[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_1425386c0(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c031f0();

void FUN_142b3c700()
{
    if (DAT_146594ac8 == 0)
    {
        FUN_141b10470(&DAT_146594ac8, "MovementMessageSetStaticPath", 0, 0);
    }
    FUN_1425386c0(DAT_146594ac0, DAT_146594ac8);
    FUN_142936bcc(FUN_142c031f0);
}
}   // namespace f4m_142b3c700

// @f4 0x142b3c750
namespace f4m_142b3c750 {
extern float DAT_146594ad0;
extern float DAT_142c494e8;
extern float DAT_146594adc;

void FUN_142b3c750()
{
	DAT_146594adc = DAT_142c494e8 * DAT_146594ad0;
}
}   // namespace f4m_142b3c750

// @f4 0x142b3c770
namespace f4m_142b3c770 {
extern float DAT_1438a8d60;
extern float DAT_146594ad0;

void FUN_142b3c770()
{
    DAT_146594ad0 = DAT_1438a8d60;
}
}   // namespace f4m_142b3c770

// @f4 0x142b3c790
namespace f4m_142b3c790 {
extern unsigned char DAT_146594ae8[];
extern uint32_t DAT_146594af0;
extern uint32_t DAT_146594af4;

void FUN_142538e60(void*, uint32_t);
uint32_t FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142c03200();

void FUN_142b3c790()
{
    if ((DAT_146594af4 & 1) == 0) {
        DAT_146594af4 |= 1;
        DAT_146594af0 = FUN_141b10470(&DAT_146594af0, "MovementMessageJump", 0, 0);
    }
    FUN_142538e60(DAT_146594ae8, DAT_146594af0);
    FUN_142936bcc(FUN_142c03200);
}
}   // namespace f4m_142b3c790

// @f4 0x142b3c860
namespace f4m_142b3c860 {
extern float DAT_146594adc;
extern float DAT_146594ae0;

void FUN_142b3c860()
{
    DAT_146594ae0 = DAT_146594adc;
}
}   // namespace f4m_142b3c860

// @f4 0x142b3c880
namespace f4m_142b3c880 {
extern float DAT_146594ad0;
extern float DAT_146594ad4;

void FUN_142b3c880()
{
    DAT_146594ad4 = DAT_146594ad0;
}
}   // namespace f4m_142b3c880

// @f4 0x142b3c8a0
namespace f4m_142b3c8a0 {
extern float DAT_146594ad0;
extern float DAT_146594ad8;

void FUN_142b3c8a0()
{
    DAT_146594ad8 = DAT_146594ad0;
}
}   // namespace f4m_142b3c8a0

// @f4 0x142b3c8c0
namespace f4m_142b3c8c0 {
class BSFixedString;

extern BSFixedString DAT_146594b20;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c03250();

// src: The initializer's string literal supplies the name.
void InitializeIMovementDeltaStoreFixedString()
{
    FUN_141b41d40(&DAT_146594b20, "IMovementDeltaStore");
    FUN_142936bcc(FUN_142c03250);
}
}   // namespace f4m_142b3c8c0

// @f4 0x142b3c8f0
namespace f4m_142b3c8f0 {
class BSFixedString;

extern BSFixedString DAT_146594b18;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c03260();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b3c8f0()
{
    FUN_141b41d40(&DAT_146594b18, "IMovementQueryDeltas");
    FUN_142936bcc(FUN_142c03260);
}
}   // namespace f4m_142b3c8f0

// @f4 0x142b3c920
namespace f4m_142b3c920 {
extern float DAT_146594af8;
extern float DAT_142c494e8;
extern float DAT_146594b04;

void FUN_142b3c920()
{
	DAT_146594b04 = DAT_142c494e8 * DAT_146594af8;
}
}   // namespace f4m_142b3c920

// @f4 0x142b3c940
namespace f4m_142b3c940 {
extern float DAT_1438a9008;
extern float DAT_146594af8;

void FUN_142b3c940()
{
    DAT_146594af8 = DAT_1438a9008;
}
}   // namespace f4m_142b3c940

// @f4 0x142b3ca80
namespace f4m_142b3ca80 {
extern float DAT_146594b04;
extern float DAT_146594b08;

void FUN_142b3ca80()
{
    DAT_146594b08 = DAT_146594b04;
}
}   // namespace f4m_142b3ca80

// @f4 0x142b3caa0
namespace f4m_142b3caa0 {
extern float DAT_146594af8;
extern float DAT_146594afc;

void FUN_142b3caa0()
{
    DAT_146594afc = DAT_146594af8;
}
}   // namespace f4m_142b3caa0

// @f4 0x142b3cac0
namespace f4m_142b3cac0 {
extern float DAT_146594af8;
extern float DAT_146594b00;

void FUN_142b3cac0()
{
    DAT_146594b00 = DAT_146594af8;
}
}   // namespace f4m_142b3cac0

// @f4 0x142b3cae0
namespace f4m_142b3cae0 {
void FUN_142c03290();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b3cae0()
{
    FUN_142936bcc(FUN_142c03290);
}
}   // namespace f4m_142b3cae0

// @f4 0x142b3caf0
namespace f4m_142b3caf0 {
void FUN_142c032a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b3caf0()
{
    FUN_142936bcc(FUN_142c032a0);
}
}   // namespace f4m_142b3caf0

// @f4 0x142b3cb00
namespace f4m_142b3cb00 {
void FUN_142c032b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b3cb00()
{
    FUN_142936bcc(FUN_142c032b0);
}
}   // namespace f4m_142b3cb00

// @f4 0x142b3cb10
namespace f4m_142b3cb10 {
class BSFixedString;

extern BSFixedString DAT_146594c50;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c032d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b3cb10()
{
    FUN_141b41d40(&DAT_146594c50, "Planner Stage");
    FUN_142936bcc(FUN_142c032d0);
}
}   // namespace f4m_142b3cb10

// @f4 0x142b3cb40
namespace f4m_142b3cb40 {
class BSFixedString;

extern BSFixedString DAT_146594c48;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c032e0();

// src: The initializer's string literal supplies the name.
void InitializeIMovementPlannerSetArbitrationFixedString()
{
    FUN_141b41d40(&DAT_146594c48, "IMovementPlannerSetArbitration");
    FUN_142936bcc(FUN_142c032e0);
}
}   // namespace f4m_142b3cb40

// @f4 0x142b3cb70
namespace f4m_142b3cb70 {
extern float DAT_146594c30;
extern float DAT_142c494e8;
extern float DAT_146594c3c;

void FUN_142b3cb70()
{
	DAT_146594c3c = DAT_142c494e8 * DAT_146594c30;
}
}   // namespace f4m_142b3cb70

// @f4 0x142b3cb90
namespace f4m_142b3cb90 {
extern float DAT_1438a92f8;
extern float DAT_146594c30;

void FUN_142b3cb90()
{
    DAT_146594c30 = DAT_1438a92f8;
}
}   // namespace f4m_142b3cb90

// @f4 0x142b3cbb0
namespace f4m_142b3cbb0 {
extern float DAT_146594c30;
extern float DAT_142c66a6c;
extern float DAT_146594c44;

void FUN_142b3cbb0()
{
	DAT_146594c44 = DAT_142c66a6c * DAT_146594c30;
}
}   // namespace f4m_142b3cbb0

// @f4 0x142b3cbd0
namespace f4m_142b3cbd0 {
extern float DAT_146594c30;
extern float DAT_142c9737c;
extern float DAT_146594c60;

void FUN_142b3cbd0()
{
	DAT_146594c60 = DAT_142c9737c * DAT_146594c30;
}
}   // namespace f4m_142b3cbd0

// @f4 0x142b3cbf0
namespace f4m_142b3cbf0 {
extern float DAT_146594c30;
extern float DAT_142c4cd98;
extern float DAT_146594c64;

void FUN_142b3cbf0()
{
	DAT_146594c64 = DAT_142c4cd98 * DAT_146594c30;
}
}   // namespace f4m_142b3cbf0

// @f4 0x142b3cd90
namespace f4m_142b3cd90 {
extern float DAT_146594c3c;
extern float DAT_146594c40;

void FUN_142b3cd90()
{
    DAT_146594c40 = DAT_146594c3c;
}
}   // namespace f4m_142b3cd90

// @f4 0x142b3cf00
namespace f4m_142b3cf00 {
extern float DAT_146594c30;
extern float DAT_146594c34;

void FUN_142b3cf00()
{
    DAT_146594c34 = DAT_146594c30;
}
}   // namespace f4m_142b3cf00

// @f4 0x142b3cf20
namespace f4m_142b3cf20 {
extern float DAT_146594c30;
extern float DAT_146594c38;

void FUN_142b3cf20()
{
    DAT_146594c38 = DAT_146594c30;
}
}   // namespace f4m_142b3cf20

// @f4 0x142b3cf40
namespace f4m_142b3cf40 {
extern float DAT_146594c88;
extern float DAT_142c494e8;
extern float DAT_146594c94;

void FUN_142b3cf40()
{
	DAT_146594c94 = DAT_142c494e8 * DAT_146594c88;
}
}   // namespace f4m_142b3cf40

// @f4 0x142b3cf60
namespace f4m_142b3cf60 {
extern float DAT_1438a9a38;
extern float DAT_146594c88;

void FUN_142b3cf60()
{
    DAT_146594c88 = DAT_1438a9a38;
}
}   // namespace f4m_142b3cf60
