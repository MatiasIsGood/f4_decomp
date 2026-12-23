// src/f4staging/f4blk_1429c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c6110
namespace f4m_1429c6110 {
extern float DAT_1436e49cc;
extern float DAT_1458e3ae4;

float FUN_1429c6110()
{
    DAT_1458e3ae4 = 1.0f / DAT_1436e49cc;
    return 1.0f / DAT_1436e49cc;
}
}   // namespace f4m_1429c6110

// @f4 0x1429c6130
namespace f4m_1429c6130 {
extern float DAT_1458e3adc;
extern float DAT_1458e3ae0;

void FUN_1429c6130()
{
    DAT_1458e3ae0 = DAT_1458e3adc;
}
}   // namespace f4m_1429c6130

// @f4 0x1429c6150
namespace f4m_1429c6150 {
extern float DAT_1458e3adc;
extern float DAT_1458e3ae8;

void FUN_1429c6150()
{
    DAT_1458e3ae8 = DAT_1458e3adc;
}
}   // namespace f4m_1429c6150

// @f4 0x1429c61e0
namespace f4m_1429c61e0 {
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

extern Setting DAT_1436e4a38;
void DestroyINISetting_fNormalDoorFadeWait_General();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fNormalDoorFadeWait:General"
void InitINISetting_fNormalDoorFadeWait_General()
{
    INISettingCollection::Register(&DAT_1436e4a38, 0.01f);
    FUN_142936bcc(DestroyINISetting_fNormalDoorFadeWait_General);
}
}   // namespace f4m_1429c61e0

// @f4 0x1429c62c0
namespace f4m_1429c62c0 {
extern float DAT_1458e3ad0;
extern float DAT_1458e3ad4;

void FUN_1429c62c0()
{
    DAT_1458e3ad4 = DAT_1458e3ad0;
}
}   // namespace f4m_1429c62c0

// @f4 0x1429c62e0
namespace f4m_1429c62e0 {
extern float DAT_1458e3ad0;
extern float DAT_1458e3ad8;

void FUN_1429c62e0()
{
    DAT_1458e3ad8 = DAT_1458e3ad0;
}
}   // namespace f4m_1429c62e0

// @f4 0x1429c6300
namespace f4m_1429c6300 {
extern void* DAT_1436e4a80;
extern void* DAT_142c7de78[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b654e0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c6300()
{
	FUN_140151bd0(0x20, &DAT_1436e4a80);
	DAT_1436e4a80 = DAT_142c7de78;
	FUN_142936bcc(FUN_142b654e0);
}
}   // namespace f4m_1429c6300

// @f4 0x1429c6390
namespace f4m_1429c6390 {
extern "C" float DAT_1458e3ae4;
extern "C" float DAT_1458e3be0;
extern "C" float DAT_1458e3be4;
extern "C" float DAT_1458e3be8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c6390()
{
    float v = DAT_1458e3ae4;
    DAT_1458e3be0 = v;
    DAT_1458e3be4 = v;
    DAT_1458e3be8 = v;
}
}   // namespace f4m_1429c6390

// @f4 0x1429c63c0
namespace f4m_1429c63c0 {
extern "C" float DAT_1436e49cc;
extern "C" float DAT_1458e3bd0;
extern "C" float DAT_1458e3bd4;
extern "C" float DAT_1458e3bd8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c63c0()
{
    float v = DAT_1436e49cc;
    DAT_1458e3bd0 = v;
    DAT_1458e3bd4 = v;
    DAT_1458e3bd8 = v;
}
}   // namespace f4m_1429c63c0

// @f4 0x1429c63f0
namespace f4m_1429c63f0 {
void FUN_142b65550();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c63f0()
{
    FUN_142936bcc(FUN_142b65550);
}
}   // namespace f4m_1429c63f0

// @f4 0x1429c6400
namespace f4m_1429c6400 {
void FUN_142b65560();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c6400()
{
    FUN_142936bcc(FUN_142b65560);
}
}   // namespace f4m_1429c6400

// @f4 0x1429c6410
namespace f4m_1429c6410 {
void FUN_142b65570();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c6410()
{
    FUN_142936bcc(FUN_142b65570);
}
}   // namespace f4m_1429c6410

// @f4 0x1429c6420
namespace f4m_1429c6420 {
extern unsigned char DAT_1458e3d38[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c6420()
{
	FUN_1414a5bf0(DAT_1458e3d38, 0);
}
}   // namespace f4m_1429c6420

// @f4 0x1429c6430
namespace f4m_1429c6430 {
extern unsigned char DAT_1458e3d40[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_140344fc0();

void FUN_1429c6430()
{
    FUN_140151e10(DAT_1458e3d40, 0x23, FUN_140344fc0);
}
}   // namespace f4m_1429c6430

// @f4 0x1429c6450
namespace f4m_1429c6450 {
extern void* DAT_1436e5278;
extern void* DAT_142c7e608[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b65580();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c6450()
{
	FUN_140151bd0(0x23, &DAT_1436e5278);
	DAT_1436e5278 = DAT_142c7e608;
	FUN_142936bcc(FUN_142b65580);
}
}   // namespace f4m_1429c6450

// @f4 0x1429c64a0
namespace f4m_1429c64a0 {
extern unsigned char DAT_1458e3d48[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c64a0()
{
	FUN_1414a5bf0(DAT_1458e3d48, 0);
}
}   // namespace f4m_1429c64a0

// @f4 0x1429c64b0
namespace f4m_1429c64b0 {
extern unsigned char DAT_1458e3d50[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_140346970();

void FUN_1429c64b0()
{
    FUN_140151e10(DAT_1458e3d50, 0x24, FUN_140346970);
}
}   // namespace f4m_1429c64b0

// @f4 0x1429c64d0
namespace f4m_1429c64d0 {
extern void* DAT_1436e5360;
extern void* DAT_142c7eaf8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b655d0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c64d0()
{
	FUN_140151bd0(0x24, &DAT_1436e5360);
	DAT_1436e5360 = DAT_142c7eaf8;
	FUN_142936bcc(FUN_142b655d0);
}
}   // namespace f4m_1429c64d0

// @f4 0x1429c6520
namespace f4m_1429c6520 {
extern unsigned char DAT_1458e3d58[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c6520()
{
	FUN_1414a5bf0(DAT_1458e3d58, 0);
}
}   // namespace f4m_1429c6520

// @f4 0x1429c6530
namespace f4m_1429c6530 {
extern unsigned char DAT_1458e3d60[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_140347810();

void FUN_1429c6530()
{
    FUN_140151e10(DAT_1458e3d60, 0x28, FUN_140347810);
}
}   // namespace f4m_1429c6530

// @f4 0x1429c6550
namespace f4m_1429c6550 {
extern void* DAT_1436e5410;
extern void* DAT_142c7efd8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b65620();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c6550()
{
	FUN_140151bd0(0x28, &DAT_1436e5410);
	DAT_1436e5410 = DAT_142c7efd8;
	FUN_142936bcc(FUN_142b65620);
}
}   // namespace f4m_1429c6550

// @f4 0x1429c6650
namespace f4m_1429c6650 {
extern float DAT_1458e3d78;
extern float DAT_142c494e8;
extern float DAT_1458e3d74;

void FUN_1429c6650()
{
	DAT_1458e3d74 = DAT_142c494e8 * DAT_1458e3d78;
}
}   // namespace f4m_1429c6650

// @f4 0x1429c6670
namespace f4m_1429c6670 {
extern float DAT_1436e56d4;
extern float DAT_1458e3d78;

void FUN_1429c6670()
{
    DAT_1458e3d78 = DAT_1436e56d4;
}
}   // namespace f4m_1429c6670

// @f4 0x1429c6690
namespace f4m_1429c6690 {
extern unsigned char DAT_1458e3d88[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c6690()
{
	FUN_1414a5bf0(DAT_1458e3d88, 0);
}
}   // namespace f4m_1429c6690

// @f4 0x1429c66a0
namespace f4m_1429c66a0 {
void FUN_142b656f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c66a0()
{
    FUN_142936bcc(FUN_142b656f0);
}
}   // namespace f4m_1429c66a0

// @f4 0x1429c66b0
namespace f4m_1429c66b0 {
class BSFixedString;

extern BSFixedString DAT_1458e3e08;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b65700();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429c66b0()
{
    FUN_141b41d40(&DAT_1458e3e08, "ProjectileNode");
    FUN_142936bcc(FUN_142b65700);
}
}   // namespace f4m_1429c66b0

// @f4 0x1429c66e0
namespace f4m_1429c66e0 {
class BSFixedString;

extern BSFixedString DAT_1458e3e10;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b65710();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429c66e0()
{
    FUN_141b41d40(&DAT_1458e3e10, "##ProjectileNode");
    FUN_142936bcc(FUN_142b65710);
}
}   // namespace f4m_1429c66e0

// @f4 0x1429c6710
namespace f4m_1429c6710 {
extern unsigned char DAT_1458e3d71[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_14034a920();

void FUN_1429c6710()
{
    FUN_140151e10(DAT_1458e3d71, 0x2b, FUN_14034a920);
}
}   // namespace f4m_1429c6710

// @f4 0x1429c6730
namespace f4m_1429c6730 {
extern unsigned char DAT_1458e3d98[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b65720();

void FUN_1429c6730()
{
    FUN_1402d1b70(DAT_1458e3d98, "Weapon Equip Slot", 0x7c, "Default Equip Slot for weapons");
    FUN_142936bcc(FUN_142b65720);
}
}   // namespace f4m_1429c6730

// @f4 0x1429c6770
namespace f4m_1429c6770 {
extern void *volatile DAT_1458e3e90;
extern volatile uint32_t DAT_1458e3e94;
extern char DAT_1458e3e98;
extern char DAT_1458e3ea8;
extern char DAT_1458e3eb0;
extern char DAT_1458e3ec0;
extern char DAT_1458e3ec8;
extern char DAT_1458e3ed8;
extern bool DAT_1458e3ee0;
extern char DAT_142b65730;

void FUN_141b10fd0(void *object);
void FUN_141b10d00(void *object);
void FUN_142936bcc(void *object);

// src: reasoned name: initializes a group of global engine objects.
void FUN_1429c6770() {
  DAT_1458e3e94 = 0;
  (void)DAT_1458e3e90;
  FUN_141b10fd0(&DAT_1458e3e98);
  FUN_141b10d00(&DAT_1458e3ea8);
  FUN_141b10fd0(&DAT_1458e3eb0);
  FUN_141b10d00(&DAT_1458e3ec0);
  FUN_141b10fd0(&DAT_1458e3ec8);
  FUN_141b10d00(&DAT_1458e3ed8);
  DAT_1458e3ee0 = false;
  FUN_142936bcc(&DAT_142b65730);
}
}   // namespace f4m_1429c6770

// @f4 0x1429c67f0
namespace f4m_1429c67f0 {
extern unsigned char DAT_1458e3dd0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b65740();

void FUN_1429c67f0()
{
    FUN_1402d1b70(DAT_1458e3dd0, "Weapon Requires Mods Keyword", 4, "Indicates the weapon requires mods to be functional");
    FUN_142936bcc(FUN_142b65740);
}
}   // namespace f4m_1429c67f0

// @f4 0x1429c6a30
namespace f4m_1429c6a30 {
extern float DAT_1436e56dc;
extern float DAT_1458e3d80;

float FUN_1429c6a30()
{
    DAT_1458e3d80 = 1.0f / DAT_1436e56dc;
    return 1.0f / DAT_1436e56dc;
}
}   // namespace f4m_1429c6a30

// @f4 0x1429c6f20
namespace f4m_1429c6f20 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436e63f8;
void SettingDestructor_fCombatSneakStaffMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fCombatSneakStaffMult"
void InitGameSetting_fCombatSneakStaffMult()
{
    GameSettingCollection::Register(&DAT_1436e63f8, 1.0f);
    FUN_142936bcc(SettingDestructor_fCombatSneakStaffMult);
}
}   // namespace f4m_1429c6f20

// @f4 0x1429c6f90
namespace f4m_1429c6f90 {
extern float DAT_1458e3d74;
extern float DAT_1458e3d94;

void FUN_1429c6f90()
{
    DAT_1458e3d94 = DAT_1458e3d74;
}
}   // namespace f4m_1429c6f90

// @f4 0x1429c6fb0
namespace f4m_1429c6fb0 {
extern float DAT_1458e3d74;
extern float DAT_1458e3d7c;

void FUN_1429c6fb0()
{
    DAT_1458e3d7c = DAT_1458e3d74;
}
}   // namespace f4m_1429c6fb0
