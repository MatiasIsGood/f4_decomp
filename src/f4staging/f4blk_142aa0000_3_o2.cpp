// src/f4staging/f4blk_142aa0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x142aa30a0
namespace f4m_142aa30a0 {
struct FixedString
{
    const void* entry;
};

extern FixedString DAT_145aa42e0;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());
void DAT_142bdbf50();

int FUN_142aa30a0()
{
    FUN_141b41d40(&DAT_145aa42e0, "");
    return FUN_142936bcc(DAT_142bdbf50);
}
}   // namespace f4m_142aa30a0

// @f4 0x142aa30d0
namespace f4m_142aa30d0 {
void DAT_142bdbf60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378f2d8 is statically initialised with the PlayerSleepWaitMovementControllerAdapter vtable)
// Registers the exit-time destructor of that PlayerSleepWaitMovementControllerAdapter object.
int RegisterExitDestructor_PlayerSleepWaitMovementControllerAdapter()
{
    return FUN_142936bcc(DAT_142bdbf60);
}
}   // namespace f4m_142aa30d0

// @f4 0x142aa30e0
namespace f4m_142aa30e0 {
void FUN_142bdbfe0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa30e0()
{
    FUN_142936bcc(FUN_142bdbfe0);
}
}   // namespace f4m_142aa30e0

// @f4 0x142aa3330
namespace f4m_142aa3330 {
extern float DAT_145aa42b8;
extern float DAT_145aa43d0;
extern float DAT_145aa43d4;
extern float DAT_145aa43d8;

void FUN_142aa3330()
{
	DAT_145aa43d0 = DAT_145aa42b8;
	DAT_145aa43d4 = DAT_145aa42b8;
	DAT_145aa43d8 = DAT_145aa42b8;
}
}   // namespace f4m_142aa3330

// @f4 0x142aa3360
namespace f4m_142aa3360 {
extern float DAT_14378e438;
extern float DAT_145aa43c0;
extern float DAT_145aa43c4;
extern float DAT_145aa43c8;

void FUN_142aa3360()
{
	DAT_145aa43c0 = DAT_14378e438;
	DAT_145aa43c4 = DAT_14378e438;
	DAT_145aa43c8 = DAT_14378e438;
}
}   // namespace f4m_142aa3360

// @f4 0x142aa3390
namespace f4m_142aa3390 {
void FUN_142bdc180();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3390()
{
    FUN_142936bcc(FUN_142bdc180);
}
}   // namespace f4m_142aa3390

// @f4 0x142aa33a0
namespace f4m_142aa33a0 {
void FUN_142bdc190();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa33a0()
{
    FUN_142936bcc(FUN_142bdc190);
}
}   // namespace f4m_142aa33a0

// @f4 0x142aa33b0
namespace f4m_142aa33b0 {
void FUN_142bdc1a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa33b0()
{
    FUN_142936bcc(FUN_142bdc1a0);
}
}   // namespace f4m_142aa33b0

// @f4 0x142aa33c0
namespace f4m_142aa33c0 {
void FUN_142bdc1b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa33c0()
{
    FUN_142936bcc(FUN_142bdc1b0);
}
}   // namespace f4m_142aa33c0

// @f4 0x142aa33d0
namespace f4m_142aa33d0 {
void FUN_142bdc1c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa33d0()
{
    FUN_142936bcc(FUN_142bdc1c0);
}
}   // namespace f4m_142aa33d0

// @f4 0x142aa33e0
namespace f4m_142aa33e0 {
void FUN_142bdc1d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa33e0()
{
    FUN_142936bcc(FUN_142bdc1d0);
}
}   // namespace f4m_142aa33e0

// @f4 0x142aa33f0
namespace f4m_142aa33f0 {
void FUN_142bdc1e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa33f0()
{
    FUN_142936bcc(FUN_142bdc1e0);
}
}   // namespace f4m_142aa33f0

// @f4 0x142aa3400
namespace f4m_142aa3400 {
void FUN_142bdc1f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3400()
{
    FUN_142936bcc(FUN_142bdc1f0);
}
}   // namespace f4m_142aa3400

// @f4 0x142aa3410
namespace f4m_142aa3410 {
void FUN_142bdc200();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3410()
{
    FUN_142936bcc(FUN_142bdc200);
}
}   // namespace f4m_142aa3410

// @f4 0x142aa3420
namespace f4m_142aa3420 {
void FUN_142bdc210();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3420()
{
    FUN_142936bcc(FUN_142bdc210);
}
}   // namespace f4m_142aa3420

// @f4 0x142aa3430
namespace f4m_142aa3430 {
void FUN_142bdc220();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3430()
{
    FUN_142936bcc(FUN_142bdc220);
}
}   // namespace f4m_142aa3430

// @f4 0x142aa3440
namespace f4m_142aa3440 {
extern unsigned char DAT_145ac63f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa3440()
{
	FUN_1414a5bf0(DAT_145ac63f0, 0);
}
}   // namespace f4m_142aa3440

// @f4 0x142aa34b0
namespace f4m_142aa34b0 {
extern float DAT_1437901f4;
extern float DAT_145ac63f8;

float FUN_142aa34b0()
{
    DAT_145ac63f8 = 1.0f / DAT_1437901f4;
    return 1.0f / DAT_1437901f4;
}
}   // namespace f4m_142aa34b0

// @f4 0x142aa36b0
namespace f4m_142aa36b0 {
extern float DAT_145ac63f8;
extern float DAT_145ac6410;
extern float DAT_145ac6414;
extern float DAT_145ac6418;

void FUN_142aa36b0()
{
	DAT_145ac6410 = DAT_145ac63f8;
	DAT_145ac6414 = DAT_145ac63f8;
	DAT_145ac6418 = DAT_145ac63f8;
}
}   // namespace f4m_142aa36b0

// @f4 0x142aa36e0
namespace f4m_142aa36e0 {
extern float DAT_1437901f4;
extern float DAT_145ac6400;
extern float DAT_145ac6404;
extern float DAT_145ac6408;

void FUN_142aa36e0()
{
	DAT_145ac6400 = DAT_1437901f4;
	DAT_145ac6404 = DAT_1437901f4;
	DAT_145ac6408 = DAT_1437901f4;
}
}   // namespace f4m_142aa36e0

// @f4 0x142aa3710
namespace f4m_142aa3710 {
extern unsigned char DAT_143790290[];
extern void* DAT_145ac6420;
void FUN_142936bcc(void (*)());
void FUN_142bdc3b0();

void FUN_142aa3710()
{
    DAT_145ac6420 = DAT_143790290;
    FUN_142936bcc(FUN_142bdc3b0);
}
}   // namespace f4m_142aa3710

// @f4 0x142aa3730
namespace f4m_142aa3730 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdc3d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa3730() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdc3d0);
}
}   // namespace f4m_142aa3730

// @f4 0x142aa3760
namespace f4m_142aa3760 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa3760()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa3760

// @f4 0x142aa3770
namespace f4m_142aa3770 {
void FUN_142bdc430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3770()
{
    FUN_142936bcc(FUN_142bdc430);
}
}   // namespace f4m_142aa3770

// @f4 0x142aa3780
namespace f4m_142aa3780 {
void FUN_142bdc440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3780()
{
    FUN_142936bcc(FUN_142bdc440);
}
}   // namespace f4m_142aa3780

// @f4 0x142aa3790
namespace f4m_142aa3790 {
void FUN_142bdc450();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3790()
{
    FUN_142936bcc(FUN_142bdc450);
}
}   // namespace f4m_142aa3790

// @f4 0x142aa37a0
namespace f4m_142aa37a0 {
extern float DAT_145ac6438;
extern float DAT_142c494e8;
extern float DAT_145ac6444;

void FUN_142aa37a0()
{
	DAT_145ac6444 = DAT_142c494e8 * DAT_145ac6438;
}
}   // namespace f4m_142aa37a0

// @f4 0x142aa37c0
namespace f4m_142aa37c0 {
extern float DAT_1437903d8;
extern float DAT_145ac6438;

void FUN_142aa37c0()
{
    DAT_145ac6438 = DAT_1437903d8;
}
}   // namespace f4m_142aa37c0

// @f4 0x142aa37e0
namespace f4m_142aa37e0 {
extern unsigned char DAT_145ac6430[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa37e0()
{
	FUN_1414a5bf0(DAT_145ac6430, 0);
}
}   // namespace f4m_142aa37e0

// @f4 0x142aa37f0
namespace f4m_142aa37f0 {
extern float DAT_14379040c;
extern float DAT_145ac644c;

float FUN_142aa37f0()
{
    DAT_145ac644c = 1.0f / DAT_14379040c;
    return 1.0f / DAT_14379040c;
}
}   // namespace f4m_142aa37f0

// @f4 0x142aa3810
namespace f4m_142aa3810 {
extern float DAT_145ac6444;
extern float DAT_145ac6448;

void FUN_142aa3810()
{
    DAT_145ac6448 = DAT_145ac6444;
}
}   // namespace f4m_142aa3810

// @f4 0x142aa3830
namespace f4m_142aa3830 {
extern float DAT_145ac6438;
extern float DAT_145ac643c;

void FUN_142aa3830()
{
    DAT_145ac643c = DAT_145ac6438;
}
}   // namespace f4m_142aa3830

// @f4 0x142aa3850
namespace f4m_142aa3850 {
extern float DAT_145ac6438;
extern float DAT_145ac6440;

void FUN_142aa3850()
{
    DAT_145ac6440 = DAT_145ac6438;
}
}   // namespace f4m_142aa3850

// @f4 0x142aa3870
namespace f4m_142aa3870 {
extern float DAT_145ac644c;
extern float DAT_145ac6460;
extern float DAT_145ac6464;
extern float DAT_145ac6468;

void FUN_142aa3870()
{
	DAT_145ac6460 = DAT_145ac644c;
	DAT_145ac6464 = DAT_145ac644c;
	DAT_145ac6468 = DAT_145ac644c;
}
}   // namespace f4m_142aa3870

// @f4 0x142aa38a0
namespace f4m_142aa38a0 {
extern float DAT_14379040c;
extern float DAT_145ac6450;
extern float DAT_145ac6454;
extern float DAT_145ac6458;

void FUN_142aa38a0()
{
	DAT_145ac6450 = DAT_14379040c;
	DAT_145ac6454 = DAT_14379040c;
	DAT_145ac6458 = DAT_14379040c;
}
}   // namespace f4m_142aa38a0

// @f4 0x142aa38d0
namespace f4m_142aa38d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdc460();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa38d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdc460);
}
}   // namespace f4m_142aa38d0

// @f4 0x142aa3900
namespace f4m_142aa3900 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa3900()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa3900

// @f4 0x142aa3910
namespace f4m_142aa3910 {
void FUN_142bdc4c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3910()
{
    FUN_142936bcc(FUN_142bdc4c0);
}
}   // namespace f4m_142aa3910

// @f4 0x142aa3920
namespace f4m_142aa3920 {
void FUN_142bdc4d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3920()
{
    FUN_142936bcc(FUN_142bdc4d0);
}
}   // namespace f4m_142aa3920

// @f4 0x142aa3930
namespace f4m_142aa3930 {
void FUN_142bdc4e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3930()
{
    FUN_142936bcc(FUN_142bdc4e0);
}
}   // namespace f4m_142aa3930

// @f4 0x142aa3940
namespace f4m_142aa3940 {
void FUN_142bdc4f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3940()
{
    FUN_142936bcc(FUN_142bdc4f0);
}
}   // namespace f4m_142aa3940

// @f4 0x142aa3950
namespace f4m_142aa3950 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145ac6478;
extern uint8_t DAT_14609a0a0;
}

// src: string SceneGraph; registers this Gamebryo type.
void RegisterType_SceneGraph()
{
    FUN_141ba6400(&DAT_145ac6478, "SceneGraph", &DAT_14609a0a0);
}
}   // namespace f4m_142aa3950

// @f4 0x142aa3970
namespace f4m_142aa3970 {
extern unsigned char DAT_145ac6470[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa3970()
{
	FUN_1414a5bf0(DAT_145ac6470, 0);
}
}   // namespace f4m_142aa3970

// @f4 0x142aa3980
namespace f4m_142aa3980 {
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
extern Setting DAT_143790540;   // INISetting "bScreenshotToClipboard:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdc500();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bScreenshotToClipboard:Display": registers it with the INISettingCollection.
// src: STRING "bScreenshotToClipboard:Display" (the key of the setting at DAT_143790540)
void InitINISetting_bScreenshotToClipboard_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143790540);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdc500);
}
}   // namespace f4m_142aa3980

// @f4 0x142aa39e0
namespace f4m_142aa39e0 {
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
extern Setting DAT_143790528;   // INISetting "bScreenshotToFile:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdc540();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bScreenshotToFile:Display": registers it with the INISettingCollection.
// src: STRING "bScreenshotToFile:Display" (the key of the setting at DAT_143790528)
void InitINISetting_bScreenshotToFile_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143790528);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdc540);
}
}   // namespace f4m_142aa39e0

// @f4 0x142aa3a40
namespace f4m_142aa3a40 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_143790510;   // INIPrefSetting "iScreenShotIndex:Display"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142bdc580();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iScreenShotIndex:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iScreenShotIndex:Display" (the key of the setting at DAT_143790510)
void InitINIPrefSetting_iScreenShotIndex_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_143790510);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdc580);
}
}   // namespace f4m_142aa3a40

// @f4 0x142aa3aa0
namespace f4m_142aa3aa0 {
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
extern Setting DAT_1437904f8;   // INISetting "sScreenShotBaseName:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdc5c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sScreenShotBaseName:Display": registers it with the INISettingCollection.
// src: STRING "sScreenShotBaseName:Display" (the key of the setting at DAT_1437904f8)
void InitINISetting_sScreenShotBaseName_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437904f8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdc5c0);
}
}   // namespace f4m_142aa3aa0

// @f4 0x142aa3b20
namespace f4m_142aa3b20 {
extern float DAT_142c86928;
extern float DAT_142c6a45c;
extern float DAT_145ac6488;

void FUN_142aa3b20()
{
	DAT_145ac6488 = DAT_142c6a45c * DAT_142c86928;
}
}   // namespace f4m_142aa3b20

// @f4 0x142aa3c10
namespace f4m_142aa3c10 {
extern float DAT_145ac6498;
extern float DAT_142c494e8;
extern float DAT_145ac64a4;

void FUN_142aa3c10()
{
	DAT_145ac64a4 = DAT_142c494e8 * DAT_145ac6498;
}
}   // namespace f4m_142aa3c10

// @f4 0x142aa3c30
namespace f4m_142aa3c30 {
extern float DAT_143790578;
extern float DAT_145ac6498;

void FUN_142aa3c30()
{
    DAT_145ac6498 = DAT_143790578;
}
}   // namespace f4m_142aa3c30

// @f4 0x142aa3c50
namespace f4m_142aa3c50 {
extern unsigned char DAT_145ac6490[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa3c50()
{
	FUN_1414a5bf0(DAT_145ac6490, 0);
}
}   // namespace f4m_142aa3c50

// @f4 0x142aa3c60
namespace f4m_142aa3c60 {
extern float DAT_1437905ac;
extern float DAT_145ac64ac;

float FUN_142aa3c60()
{
    DAT_145ac64ac = 1.0f / DAT_1437905ac;
    return 1.0f / DAT_1437905ac;
}
}   // namespace f4m_142aa3c60

// @f4 0x142aa3c80
namespace f4m_142aa3c80 {
extern float DAT_145ac64a4;
extern float DAT_145ac64a8;

void FUN_142aa3c80()
{
    DAT_145ac64a8 = DAT_145ac64a4;
}
}   // namespace f4m_142aa3c80

// @f4 0x142aa3ca0
namespace f4m_142aa3ca0 {
extern float DAT_145ac6498;
extern float DAT_145ac649c;

void FUN_142aa3ca0()
{
    DAT_145ac649c = DAT_145ac6498;
}
}   // namespace f4m_142aa3ca0

// @f4 0x142aa3cc0
namespace f4m_142aa3cc0 {
extern float DAT_145ac6498;
extern float DAT_145ac64a0;

void FUN_142aa3cc0()
{
    DAT_145ac64a0 = DAT_145ac6498;
}
}   // namespace f4m_142aa3cc0

// @f4 0x142aa3ce0
namespace f4m_142aa3ce0 {
extern unsigned char DAT_145ac64b0[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, int64_t);
void FUN_140d57bd0();

void FUN_142aa3ce0()
{
    FUN_140c6b080(DAT_145ac64b0, 40, FUN_140d57bd0, 0, 0);
}
}   // namespace f4m_142aa3ce0

// @f4 0x142aa3d10
namespace f4m_142aa3d10 {
extern float DAT_145ac64ac;
extern float DAT_145ac64d0;
extern float DAT_145ac64d4;
extern float DAT_145ac64d8;

void FUN_142aa3d10()
{
	DAT_145ac64d0 = DAT_145ac64ac;
	DAT_145ac64d4 = DAT_145ac64ac;
	DAT_145ac64d8 = DAT_145ac64ac;
}
}   // namespace f4m_142aa3d10

// @f4 0x142aa3d40
namespace f4m_142aa3d40 {
extern float DAT_1437905ac;
extern float DAT_145ac64c0;
extern float DAT_145ac64c4;
extern float DAT_145ac64c8;

void FUN_142aa3d40()
{
	DAT_145ac64c0 = DAT_1437905ac;
	DAT_145ac64c4 = DAT_1437905ac;
	DAT_145ac64c8 = DAT_1437905ac;
}
}   // namespace f4m_142aa3d40

// @f4 0x142aa3d70
namespace f4m_142aa3d70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdc6f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa3d70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdc6f0);
}
}   // namespace f4m_142aa3d70

// @f4 0x142aa3da0
namespace f4m_142aa3da0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa3da0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa3da0

// @f4 0x142aa3db0
namespace f4m_142aa3db0 {
struct FloatPair
{
    union
    {
        uint64_t bits;
        float components[2];
    };
};

extern FloatPair DAT_1458d0810;
extern FloatPair DAT_1458d0820;
extern FloatPair DAT_1458d0838;
extern uint64_t DAT_1458d0818;
extern uint64_t DAT_1458d0828;
extern uint64_t DAT_1458d0830;

void FUN_142aa3db0()
{
    DAT_1458d0810.bits = 0;
    DAT_1458d0820.bits = 0;
    DAT_1458d0838.bits = 0;

    DAT_1458d0810.components[0] = 1.0f;
    DAT_1458d0820.components[1] = 1.0f;
    DAT_1458d0838.components[0] = 1.0f;

    DAT_1458d0818 = 0;
    DAT_1458d0828 = 0;
    DAT_1458d0830 = 0;
}
}   // namespace f4m_142aa3db0

// @f4 0x142aa3e00
namespace f4m_142aa3e00 {
void FUN_142bdc750();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3e00()
{
    FUN_142936bcc(FUN_142bdc750);
}
}   // namespace f4m_142aa3e00

// @f4 0x142aa3e10
namespace f4m_142aa3e10 {
void FUN_142bdc760();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3e10()
{
    FUN_142936bcc(FUN_142bdc760);
}
}   // namespace f4m_142aa3e10

// @f4 0x142aa3e20
namespace f4m_142aa3e20 {
void FUN_142bdc770();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3e20()
{
    FUN_142936bcc(FUN_142bdc770);
}
}   // namespace f4m_142aa3e20

// @f4 0x142aa3e30
namespace f4m_142aa3e30 {
void FUN_142bdc780();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3e30()
{
    FUN_142936bcc(FUN_142bdc780);
}
}   // namespace f4m_142aa3e30

// @f4 0x142aa3e40
namespace f4m_142aa3e40 {
void FUN_142bdc790();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3e40()
{
    FUN_142936bcc(FUN_142bdc790);
}
}   // namespace f4m_142aa3e40

// @f4 0x142aa3e50
namespace f4m_142aa3e50 {
void FUN_142bdc7a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3e50()
{
    FUN_142936bcc(FUN_142bdc7a0);
}
}   // namespace f4m_142aa3e50

// @f4 0x142aa3e60
namespace f4m_142aa3e60 {
void FUN_142bdc7b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3e60()
{
    FUN_142936bcc(FUN_142bdc7b0);
}
}   // namespace f4m_142aa3e60

// @f4 0x142aa3e70
namespace f4m_142aa3e70 {
void FUN_142bdc7c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa3e70()
{
    FUN_142936bcc(FUN_142bdc7c0);
}
}   // namespace f4m_142aa3e70

// @f4 0x142aa3e80
namespace f4m_142aa3e80 {
extern int DAT_145ac652c;

void FUN_142aa3e80()
{
    DAT_145ac652c = 0;
}
}   // namespace f4m_142aa3e80

// @f4 0x142aa3e90
namespace f4m_142aa3e90 {
extern float DAT_145ac64fc;
extern float DAT_142c494e8;
extern float DAT_145ac64f8;

void FUN_142aa3e90()
{
	DAT_145ac64f8 = DAT_142c494e8 * DAT_145ac64fc;
}
}   // namespace f4m_142aa3e90

// @f4 0x142aa3eb0
namespace f4m_142aa3eb0 {
extern float DAT_1437905f8;
extern float DAT_145ac64fc;

void FUN_142aa3eb0()
{
    DAT_145ac64fc = DAT_1437905f8;
}
}   // namespace f4m_142aa3eb0

// @f4 0x142aa3ed0
namespace f4m_142aa3ed0 {
extern int DAT_145ac6524;

void FUN_142aa3ed0()
{
    DAT_145ac6524 = 0;
}
}   // namespace f4m_142aa3ed0

// @f4 0x142aa3ee0
namespace f4m_142aa3ee0 {
extern unsigned char DAT_145ac6508[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa3ee0()
{
	FUN_1414a5bf0(DAT_145ac6508, 0);
}
}   // namespace f4m_142aa3ee0

// @f4 0x142aa3ef0
namespace f4m_142aa3ef0 {
struct DeferredCellNodeEntry
{
    uint64_t cell;
    DeferredCellNodeEntry* next;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_14379064c;
extern uint32_t DAT_143790650;
extern uint32_t DAT_143790654;
extern DeferredCellNodeEntry* DAT_143790668;

void FUN_141b0f450(MemoryManager* heap, unsigned int* state);
void FUN_142bdc7e0();
void FUN_142936bcc(void (*destroy)());

// src: PC_PDB_2019 0x142aa3ef0
void InitForcedDeferredCellNodes()
{
    uint32_t capacity = 1;
    uint32_t shifts = 31;
    do
    {
        if (shifts-- == 0)
            break;
        capacity *= 2;
    } while (capacity < 64);

    const bool heapInitialized = DAT_1438cce00 == 2;
    DAT_14379064c = capacity;
    DAT_143790650 = capacity;
    DAT_143790654 = capacity;
    if (!heapInitialized)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    DeferredCellNodeEntry* entries = static_cast<DeferredCellNodeEntry*>(
        DAT_1438cc980.Allocate(static_cast<size_t>(capacity) * sizeof(*entries), 0, false));
    DAT_143790668 = entries;

    if (entries != nullptr)
    {
        uint32_t remaining = DAT_14379064c;
        if (remaining != 0)
        {
            do
            {
                entries->next = nullptr;
                ++entries;
            } while (--remaining != 0);
        }
    }

    FUN_142936bcc(FUN_142bdc7e0);
}
}   // namespace f4m_142aa3ef0

// @f4 0x142aa3f90
namespace f4m_142aa3f90 {
extern float DAT_143790600;
extern float DAT_145ac6504;

float FUN_142aa3f90()
{
    DAT_145ac6504 = 1.0f / DAT_143790600;
    return 1.0f / DAT_143790600;
}
}   // namespace f4m_142aa3f90

// @f4 0x142aa3fb0
namespace f4m_142aa3fb0 {
extern float DAT_145ac64f8;
extern float DAT_145ac6518;

void FUN_142aa3fb0()
{
    DAT_145ac6518 = DAT_145ac64f8;
}
}   // namespace f4m_142aa3fb0

// @f4 0x142aa3fd0
namespace f4m_142aa3fd0 {
extern float DAT_145ac64f8;
extern float DAT_145ac6500;

void FUN_142aa3fd0()
{
    DAT_145ac6500 = DAT_145ac64f8;
}
}   // namespace f4m_142aa3fd0

// @f4 0x142aa3ff0
namespace f4m_142aa3ff0 {
extern float DAT_145ac64fc;
extern float DAT_145ac6510;

void FUN_142aa3ff0()
{
    DAT_145ac6510 = DAT_145ac64fc;
}
}   // namespace f4m_142aa3ff0
