// src/f4staging/f4blk_1429a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429a2040
namespace f4m_1429a2040 {
extern "C" float DAT_1458ceb60;
extern "C" float DAT_1458ceb80;
extern "C" float DAT_1458ceb84;
extern "C" float DAT_1458ceb88;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2040()
{
    float v = DAT_1458ceb60;
    DAT_1458ceb80 = v;
    DAT_1458ceb84 = v;
    DAT_1458ceb88 = v;
}
}   // namespace f4m_1429a2040

// @f4 0x1429a2070
namespace f4m_1429a2070 {
extern "C" float DAT_1436ccc2c;
extern "C" float DAT_1458ceb70;
extern "C" float DAT_1458ceb74;
extern "C" float DAT_1458ceb78;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2070()
{
    float v = DAT_1436ccc2c;
    DAT_1458ceb70 = v;
    DAT_1458ceb74 = v;
    DAT_1458ceb78 = v;
}
}   // namespace f4m_1429a2070

// @f4 0x1429a20a0
namespace f4m_1429a20a0 {
extern unsigned char DAT_1438cd038[];   // registration table base

void FUN_142b52450();
void FUN_142936bcc(void* handler);

// Clears the pointer column of the registration table, then registers the
// table's handler with the companion block.
void FUN_1429a20a0()
{
    int count = 0x1FFFFF;
    void** slot = reinterpret_cast<void**>(DAT_1438cd038);

    for (; count >= 0; --count) {
        *slot = NULL;
        slot += 2;
    }

    FUN_142936bcc(FUN_142b52450);
}
}   // namespace f4m_1429a20a0

// @f4 0x1429a20d0
namespace f4m_1429a20d0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a20d0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a20d0

// @f4 0x1429a20e0
namespace f4m_1429a20e0 {
void DAT_142b524b0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a20e0()
{
    return FUN_142936bcc(DAT_142b524b0);
}
}   // namespace f4m_1429a20e0

// @f4 0x1429a20f0
namespace f4m_1429a20f0 {
void DAT_142b524c0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a20f0()
{
    return FUN_142936bcc(DAT_142b524c0);
}
}   // namespace f4m_1429a20f0

// @f4 0x1429a2100
namespace f4m_1429a2100 {
void DAT_142b524d0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2100()
{
    return FUN_142936bcc(DAT_142b524d0);
}
}   // namespace f4m_1429a2100

// @f4 0x1429a2110
namespace f4m_1429a2110 {
extern float DAT_1458cebd8;
extern float DAT_1458cebe4;

// Derives one global setting from another at startup.
void FUN_1429a2110()
{
    DAT_1458cebe4 = DAT_1458cebd8 * 15.0f;
}
}   // namespace f4m_1429a2110

// @f4 0x1429a2130
namespace f4m_1429a2130 {
extern float DAT_1436ccf80;
extern float DAT_1458cebd8;

void FUN_1429a2130()
{
    DAT_1458cebd8 = DAT_1436ccf80;
}
}   // namespace f4m_1429a2130

// @f4 0x1429a2150
namespace f4m_1429a2150 {
extern unsigned char DAT_1458cebd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2150()
{
	FUN_1414a5bf0(DAT_1458cebd0, 0);
}
}   // namespace f4m_1429a2150

// @f4 0x1429a2160
namespace f4m_1429a2160 {
extern float DAT_1436ccfb4;
extern float DAT_1458cebec;

// Derives one global setting from another at startup.
void FUN_1429a2160()
{
    DAT_1458cebec = 1.0f / DAT_1436ccfb4;
}
}   // namespace f4m_1429a2160

// @f4 0x1429a2180
namespace f4m_1429a2180 {
extern float DAT_1458cebe4;
extern float DAT_1458cebe8;

void FUN_1429a2180()
{
    DAT_1458cebe8 = DAT_1458cebe4;
}
}   // namespace f4m_1429a2180

// @f4 0x1429a21a0
namespace f4m_1429a21a0 {
extern float DAT_1458cebd8;
extern float DAT_1458cebdc;

void FUN_1429a21a0()
{
    DAT_1458cebdc = DAT_1458cebd8;
}
}   // namespace f4m_1429a21a0

// @f4 0x1429a21c0
namespace f4m_1429a21c0 {
extern float DAT_1458cebd8;
extern float DAT_1458cebe0;

void FUN_1429a21c0()
{
    DAT_1458cebe0 = DAT_1458cebd8;
}
}   // namespace f4m_1429a21c0

// @f4 0x1429a21e0
namespace f4m_1429a21e0 {
extern "C" float DAT_1458cebec;
extern "C" float DAT_1458cec00;
extern "C" float DAT_1458cec04;
extern "C" float DAT_1458cec08;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a21e0()
{
    float v = DAT_1458cebec;
    DAT_1458cec00 = v;
    DAT_1458cec04 = v;
    DAT_1458cec08 = v;
}
}   // namespace f4m_1429a21e0

// @f4 0x1429a2210
namespace f4m_1429a2210 {
extern "C" float DAT_1436ccfb4;
extern "C" float DAT_1458cebf0;
extern "C" float DAT_1458cebf4;
extern "C" float DAT_1458cebf8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2210()
{
    float v = DAT_1436ccfb4;
    DAT_1458cebf0 = v;
    DAT_1458cebf4 = v;
    DAT_1458cebf8 = v;
}
}   // namespace f4m_1429a2210

// @f4 0x1429a2240
namespace f4m_1429a2240 {
void DAT_142b524e0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2240()
{
    return FUN_142936bcc(DAT_142b524e0);
}
}   // namespace f4m_1429a2240

// @f4 0x1429a2250
namespace f4m_1429a2250 {
extern unsigned char DAT_1458cec10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2250()
{
	FUN_1414a5bf0(DAT_1458cec10, 0);
}
}   // namespace f4m_1429a2250

// @f4 0x1429a2260
namespace f4m_1429a2260 {
void DAT_142b524f0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2260()
{
    return FUN_142936bcc(DAT_142b524f0);
}
}   // namespace f4m_1429a2260

// @f4 0x1429a2270
namespace f4m_1429a2270 {
void DAT_142b52500();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2270()
{
    return FUN_142936bcc(DAT_142b52500);
}
}   // namespace f4m_1429a2270

// @f4 0x1429a2280
namespace f4m_1429a2280 {
extern unsigned char DAT_1458ced68[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2280()
{
	FUN_1414a5bf0(DAT_1458ced68, 0);
}
}   // namespace f4m_1429a2280

// @f4 0x1429a2290
namespace f4m_1429a2290 {
extern unsigned char DAT_1438cd038[];
void FUN_142b52510();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a2290() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b52510);
}
}   // namespace f4m_1429a2290

// @f4 0x1429a22c0
namespace f4m_1429a22c0 {
void DAT_142b52570();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a22c0()
{
    return FUN_142936bcc(DAT_142b52570);
}
}   // namespace f4m_1429a22c0

// @f4 0x1429a22d0
namespace f4m_1429a22d0 {
void DAT_142b52580();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a22d0()
{
    return FUN_142936bcc(DAT_142b52580);
}
}   // namespace f4m_1429a22d0

// @f4 0x1429a22e0
namespace f4m_1429a22e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_141b41d40(void* object, const char* name);
int FUN_142936bcc(void* destructor);

extern unsigned char DAT_1458ced80[];
extern unsigned char DAT_142b52590[];

void FUN_1429a22e0()
{
    FUN_141b41d40(DAT_1458ced80, "BGSRetargetOnDeleteExtra");
    FUN_142936bcc(DAT_142b52590);
}
}   // namespace f4m_1429a22e0

// @f4 0x1429a2310
namespace f4m_1429a2310 {
extern unsigned char DAT_1458ced78[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2310()
{
	FUN_1414a5bf0(DAT_1458ced78, 0);
}
}   // namespace f4m_1429a2310

// @f4 0x1429a2320
namespace f4m_1429a2320 {
void DAT_142b525a0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2320()
{
    return FUN_142936bcc(DAT_142b525a0);
}
}   // namespace f4m_1429a2320

// @f4 0x1429a2330
namespace f4m_1429a2330 {
void DAT_142b525b0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2330()
{
    return FUN_142936bcc(DAT_142b525b0);
}
}   // namespace f4m_1429a2330

// @f4 0x1429a2340
namespace f4m_1429a2340 {
struct BSFixedString;
extern BSFixedString DAT_1458ced90;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b525c0();
int FUN_142936bcc(void (*function)());

// Builds the global "(Archetype)" string and schedules its release.  src: STRING "(Archetype)"
int FUN_1429a2340()
{
    FUN_141b41d40(&DAT_1458ced90, "(Archetype)");
    return FUN_142936bcc(FUN_142b525c0);
}
}   // namespace f4m_1429a2340

// @f4 0x1429a2370
namespace f4m_1429a2370 {
struct BSFixedString;
extern BSFixedString DAT_1458cedb0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b525d0();
int FUN_142936bcc(void (*function)());

// Builds the global "AnimFaceArchetype" string and schedules its release.  src: STRING "AnimFaceArchetype"
int FUN_1429a2370()
{
    FUN_141b41d40(&DAT_1458cedb0, "AnimFaceArchetype");
    return FUN_142936bcc(FUN_142b525d0);
}
}   // namespace f4m_1429a2370

// @f4 0x1429a23a0
namespace f4m_1429a23a0 {
struct BSFixedString;
extern BSFixedString DAT_1458cedb8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b525e0();
int FUN_142936bcc(void (*function)());

// Builds the global "AnimFlavor" string and schedules its release.  src: STRING "AnimFlavor"
int FUN_1429a23a0()
{
    FUN_141b41d40(&DAT_1458cedb8, "AnimFlavor");
    return FUN_142936bcc(FUN_142b525e0);
}
}   // namespace f4m_1429a23a0

// @f4 0x1429a23d0
namespace f4m_1429a23d0 {
struct BSFixedString;
extern BSFixedString DAT_1458cedc0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b525f0();
int FUN_142936bcc(void (*function)());

// Builds the global "Neutral" string and schedules its release.  src: STRING "Neutral"
int FUN_1429a23d0()
{
    FUN_141b41d40(&DAT_1458cedc0, "Neutral");
    return FUN_142936bcc(FUN_142b525f0);
}
}   // namespace f4m_1429a23d0

// @f4 0x1429a2400
namespace f4m_1429a2400 {
struct BSFixedString;
extern BSFixedString DAT_1458cedc8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b52600();
int FUN_142936bcc(void (*function)());

// Builds the global "." string and schedules its release.  src: STRING "."
int FUN_1429a2400()
{
    FUN_141b41d40(&DAT_1458cedc8, ".");
    return FUN_142936bcc(FUN_142b52600);
}
}   // namespace f4m_1429a2400

// @f4 0x1429a2430
namespace f4m_1429a2430 {
struct BSFixedString;
extern BSFixedString DAT_1458ceda8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b52610();
int FUN_142936bcc(void (*function)());

// Builds the global "AnimArchetype" string and schedules its release.  src: STRING "AnimArchetype"
int FUN_1429a2430()
{
    FUN_141b41d40(&DAT_1458ceda8, "AnimArchetype");
    return FUN_142936bcc(FUN_142b52610);
}
}   // namespace f4m_1429a2430

// @f4 0x1429a2460
namespace f4m_1429a2460 {
struct BSFixedString;
extern BSFixedString DAT_1458cedd0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b52620();
int FUN_142936bcc(void (*function)());

// Builds the global "Normal" string and schedules its release.  src: STRING "Normal"
int FUN_1429a2460()
{
    FUN_141b41d40(&DAT_1458cedd0, "Normal");
    return FUN_142936bcc(FUN_142b52620);
}
}   // namespace f4m_1429a2460

// @f4 0x1429a2490
namespace f4m_1429a2490 {
extern unsigned char DAT_1458ced88[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2490()
{
	FUN_1414a5bf0(DAT_1458ced88, 0);
}
}   // namespace f4m_1429a2490

// @f4 0x1429a24a0
namespace f4m_1429a24a0 {
struct BSFixedString;
extern BSFixedString DAT_1458ced98;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b52630();
int FUN_142936bcc(void (*function)());

// Builds the global "(Flavor)" string and schedules its release.  src: STRING "(Flavor)"
int FUN_1429a24a0()
{
    FUN_141b41d40(&DAT_1458ced98, "(Flavor)");
    return FUN_142936bcc(FUN_142b52630);
}
}   // namespace f4m_1429a24a0

// @f4 0x1429a24d0
namespace f4m_1429a24d0 {
struct BSFixedString;
extern BSFixedString DAT_1458ceda0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b52640();
int FUN_142936bcc(void (*function)());

// Builds the global "(Subgraph)" string and schedules its release.  src: STRING "(Subgraph)"
int FUN_1429a24d0()
{
    FUN_141b41d40(&DAT_1458ceda0, "(Subgraph)");
    return FUN_142936bcc(FUN_142b52640);
}
}   // namespace f4m_1429a24d0

// @f4 0x1429a2500
namespace f4m_1429a2500 {
struct BSFixedString;
extern BSFixedString DAT_1458cedd8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b52650();
int FUN_142936bcc(void (*function)());

// Builds the global "Version" string and schedules its release.  src: STRING "Version"
int FUN_1429a2500()
{
    FUN_141b41d40(&DAT_1458cedd8, "Version");
    return FUN_142936bcc(FUN_142b52650);
}
}   // namespace f4m_1429a2500

// @f4 0x1429a25b0
namespace f4m_1429a25b0 {
extern float DAT_1458cee48;
extern float DAT_1458cee54;

// Derives one global setting from another at startup.
void FUN_1429a25b0()
{
    DAT_1458cee54 = DAT_1458cee48 * 15.0f;
}
}   // namespace f4m_1429a25b0

// @f4 0x1429a25d0
namespace f4m_1429a25d0 {
extern float DAT_1436cddf8;
extern float DAT_1458cee48;

void FUN_1429a25d0()
{
    DAT_1458cee48 = DAT_1436cddf8;
}
}   // namespace f4m_1429a25d0

// @f4 0x1429a25f0
namespace f4m_1429a25f0 {
extern unsigned char DAT_1458cee40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a25f0()
{
	FUN_1414a5bf0(DAT_1458cee40, 0);
}
}   // namespace f4m_1429a25f0

// @f4 0x1429a2600
namespace f4m_1429a2600 {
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
extern Setting DAT_1436cde30;   // INISetting "bWarnOnRemoveInvalidMod:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b52700();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWarnOnRemoveInvalidMod:General": registers it with the INISettingCollection.
// src: STRING "bWarnOnRemoveInvalidMod:General" (the key of the setting at DAT_1436cde30)
void InitINISetting_bWarnOnRemoveInvalidMod_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436cde30);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b52700);
}
}   // namespace f4m_1429a2600

// @f4 0x1429a2660
namespace f4m_1429a2660 {
extern float DAT_1436cde2c;
extern float DAT_1458cee5c;

// Derives one global setting from another at startup.
void FUN_1429a2660()
{
    DAT_1458cee5c = 1.0f / DAT_1436cde2c;
}
}   // namespace f4m_1429a2660

// @f4 0x1429a2680
namespace f4m_1429a2680 {
extern float DAT_1458cee54;
extern float DAT_1458cee58;

void FUN_1429a2680()
{
    DAT_1458cee58 = DAT_1458cee54;
}
}   // namespace f4m_1429a2680

// @f4 0x1429a26a0
namespace f4m_1429a26a0 {
extern float DAT_1458cee54;
extern float DAT_1458cee60;

void FUN_1429a26a0()
{
    DAT_1458cee60 = DAT_1458cee54;
}
}   // namespace f4m_1429a26a0

// @f4 0x1429a26c0
namespace f4m_1429a26c0 {
extern float DAT_1458cee48;
extern float DAT_1458cee4c;

void FUN_1429a26c0()
{
    DAT_1458cee4c = DAT_1458cee48;
}
}   // namespace f4m_1429a26c0

// @f4 0x1429a26e0
namespace f4m_1429a26e0 {
extern float DAT_1458cee48;
extern float DAT_1458cee50;

void FUN_1429a26e0()
{
    DAT_1458cee50 = DAT_1458cee48;
}
}   // namespace f4m_1429a26e0

// @f4 0x1429a2700
namespace f4m_1429a2700 {
extern "C" float DAT_1458cee5c;
extern "C" float DAT_1458cee80;
extern "C" float DAT_1458cee84;
extern "C" float DAT_1458cee88;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2700()
{
    float v = DAT_1458cee5c;
    DAT_1458cee80 = v;
    DAT_1458cee84 = v;
    DAT_1458cee88 = v;
}
}   // namespace f4m_1429a2700

// @f4 0x1429a2730
namespace f4m_1429a2730 {
extern "C" float DAT_1436cde2c;
extern "C" float DAT_1458cee70;
extern "C" float DAT_1458cee74;
extern "C" float DAT_1458cee78;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2730()
{
    float v = DAT_1436cde2c;
    DAT_1458cee70 = v;
    DAT_1458cee74 = v;
    DAT_1458cee78 = v;
}
}   // namespace f4m_1429a2730

// @f4 0x1429a2760
namespace f4m_1429a2760 {
void DAT_142b52740();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2760()
{
    return FUN_142936bcc(DAT_142b52740);
}
}   // namespace f4m_1429a2760

// @f4 0x1429a2770
namespace f4m_1429a2770 {
void DAT_142b52750();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2770()
{
    return FUN_142936bcc(DAT_142b52750);
}
}   // namespace f4m_1429a2770

// @f4 0x1429a2780
namespace f4m_1429a2780 {
extern unsigned char DAT_1458ceea0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2780()
{
	FUN_1414a5bf0(DAT_1458ceea0, 0);
}
}   // namespace f4m_1429a2780

// @f4 0x1429a2790
namespace f4m_1429a2790 {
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
extern Setting DAT_1436cded0;   // INISetting "strPluginsFileHeader:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b52770();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "strPluginsFileHeader:General": registers it with the INISettingCollection.
// src: STRING "strPluginsFileHeader:General" (the key of the setting at DAT_1436cded0)
void InitINISetting_strPluginsFileHeader_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436cded0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b52770);
}
}   // namespace f4m_1429a2790

// @f4 0x1429a27f0
namespace f4m_1429a27f0 {
void DAT_142b527b0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a27f0()
{
    return FUN_142936bcc(DAT_142b527b0);
}
}   // namespace f4m_1429a27f0

// @f4 0x1429a2800
namespace f4m_1429a2800 {
void DAT_142b527c0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2800()
{
    return FUN_142936bcc(DAT_142b527c0);
}
}   // namespace f4m_1429a2800

// @f4 0x1429a2810
namespace f4m_1429a2810 {
void DAT_142b527d0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2810()
{
    return FUN_142936bcc(DAT_142b527d0);
}
}   // namespace f4m_1429a2810

// @f4 0x1429a2820
namespace f4m_1429a2820 {
void DAT_142b527e0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2820()
{
    return FUN_142936bcc(DAT_142b527e0);
}
}   // namespace f4m_1429a2820

// @f4 0x1429a2830
namespace f4m_1429a2830 {
extern unsigned char DAT_1458cf060[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2830()
{
	FUN_1414a5bf0(DAT_1458cf060, 0);
}
}   // namespace f4m_1429a2830

// @f4 0x1429a2840
namespace f4m_1429a2840 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436ce0f8[];
void FUN_1400240b0();
void FUN_142b527f0();
int FUN_142936bcc(void (*callback)());

// src: string iLootJoyEpicCollectionLevelsAllowedBelow; registers the game setting and its exit handler.
int RegisterILootJoyEpicCollectionLevelsAllowedBelow() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436ce0f8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b527f0);
}
}   // namespace f4m_1429a2840

// @f4 0x1429a28e0
namespace f4m_1429a28e0 {
extern unsigned char DAT_1458cf068[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a28e0()
{
	FUN_1414a5bf0(DAT_1458cf068, 0);
}
}   // namespace f4m_1429a28e0

// @f4 0x1429a28f0
namespace f4m_1429a28f0 {
void DAT_142b52870();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a28f0()
{
    return FUN_142936bcc(DAT_142b52870);
}
}   // namespace f4m_1429a28f0

// @f4 0x1429a2900
namespace f4m_1429a2900 {
void DAT_142b52880();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2900()
{
    return FUN_142936bcc(DAT_142b52880);
}
}   // namespace f4m_1429a2900

// @f4 0x1429a2910
namespace f4m_1429a2910 {
extern unsigned char DAT_1458cf078[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2910()
{
	FUN_1414a5bf0(DAT_1458cf078, 0);
}
}   // namespace f4m_1429a2910

// @f4 0x1429a29f0
namespace f4m_1429a29f0 {
extern unsigned char DAT_1458cf088[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a29f0()
{
	FUN_1414a5bf0(DAT_1458cf088, 0);
}
}   // namespace f4m_1429a29f0

// @f4 0x1429a2a00
namespace f4m_1429a2a00 {
extern unsigned char DAT_1458cf090[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b52960();

void FUN_1429a2a00()
{
    FUN_1402d1b70(DAT_1458cf090, "DefaultPreviewTransform_DO", 7, "This transform is the one used for preview on all forms which do not have a hand tagged transform.");
    FUN_142936bcc(FUN_142b52960);
}
}   // namespace f4m_1429a2a00

// @f4 0x1429a2a50
namespace f4m_1429a2a50 {
void DAT_142b52980();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2a50()
{
    return FUN_142936bcc(DAT_142b52980);
}
}   // namespace f4m_1429a2a50

// @f4 0x1429a2a60
namespace f4m_1429a2a60 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int DAT_1458cf0cc;

void FUN_1429a2a60()
{
    DAT_1458cf0cc = 0;
}
}   // namespace f4m_1429a2a60

// @f4 0x1429a2a70
namespace f4m_1429a2a70 {
void DAT_142b52990();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2a70()
{
    return FUN_142936bcc(DAT_142b52990);
}
}   // namespace f4m_1429a2a70

// @f4 0x1429a2a80
namespace f4m_1429a2a80 {
void DAT_142b529a0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2a80()
{
    return FUN_142936bcc(DAT_142b529a0);
}
}   // namespace f4m_1429a2a80

// @f4 0x1429a2a90
namespace f4m_1429a2a90 {
struct BSFixedString;
extern BSFixedString DAT_1458cf0e8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b529b0();
int FUN_142936bcc(void (*function)());

// Builds the global "ConveyorBeltVelocityNode" string and schedules its release.  src: STRING "ConveyorBeltVelocityNode"
int FUN_1429a2a90()
{
    FUN_141b41d40(&DAT_1458cf0e8, "ConveyorBeltVelocityNode");
    return FUN_142936bcc(FUN_142b529b0);
}
}   // namespace f4m_1429a2a90

// @f4 0x1429a2ac0
namespace f4m_1429a2ac0 {
struct BSFixedString;
extern BSFixedString DAT_1458cf0e0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b529c0();
int FUN_142936bcc(void (*function)());

// Builds the global "ConveyorBeltsNode" string and schedules its release.  src: STRING "ConveyorBeltsNode"
int FUN_1429a2ac0()
{
    FUN_141b41d40(&DAT_1458cf0e0, "ConveyorBeltsNode");
    return FUN_142936bcc(FUN_142b529c0);
}
}   // namespace f4m_1429a2ac0

// @f4 0x1429a2af0
namespace f4m_1429a2af0 {
extern unsigned char DAT_1458cf0d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2af0()
{
	FUN_1414a5bf0(DAT_1458cf0d0, 0);
}
}   // namespace f4m_1429a2af0

// @f4 0x1429a2b00
namespace f4m_1429a2b00 {
extern float DAT_1436ce4ec;
extern float DAT_1458cf0d8;

// Derives one global setting from another at startup.
void FUN_1429a2b00()
{
    DAT_1458cf0d8 = 1.0f / DAT_1436ce4ec;
}
}   // namespace f4m_1429a2b00

// @f4 0x1429a2b20
namespace f4m_1429a2b20 {
struct BSTScatterTable_1429a2b20 {
    uint8_t pad[0x198];
    void* entries;
};

struct BSTFactoryManager_1429a2b20 {
    uint64_t pad;
    BSTScatterTable_1429a2b20 table;
};

struct NoOpPreviousValueFunctor_1429a2b20 {};

extern "C" {
    extern void* DAT_1436ce4f8;
    extern const uint32_t DAT_142c4c698;
    extern const void* DAT_142c4c788[];
    void FUN_142b529d0();
    int atexit(void (*func)(void));
    BSTFactoryManager_1429a2b20& FUN_140046020();
    void FUN_141b107a0(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool FUN_140057c60(BSTScatterTable_1429a2b20* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_1429a2b20& functor);
    void FUN_140059030(BSTScatterTable_1429a2b20* tbl);
}

static inline void InsertEntry_1429a2b20(BSTScatterTable_1429a2b20* table, uint32_t keyVal, const uint32_t& keyRef, void* const& value) {
    uint32_t hash;
    FUN_141b107a0(hash, keyVal, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_1429a2b20 functor;
    if (!FUN_140057c60(table, table->entries, hh, keyRef, value, functor)) {
        do {
            FUN_140059030(table);
        } while (!FUN_140057c60(table, table->entries, hh, keyRef, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x1429a2b20
int InitCreator_1429a2b20() {
    {
        void* creator = &DAT_1436ce4f8;
        BSTFactoryManager_1429a2b20& mgr = FUN_140046020();
        InsertEntry_1429a2b20(&mgr.table, 2, DAT_142c4c698, creator);
        DAT_1436ce4f8 = const_cast<void*>(static_cast<const void*>(DAT_142c4c788));
    }
    return atexit(FUN_142b529d0);
}
}   // namespace f4m_1429a2b20

// @f4 0x1429a2bf0
namespace f4m_1429a2bf0 {
extern "C" float DAT_1458cf0d8;
extern "C" float DAT_1458cf100;
extern "C" float DAT_1458cf104;
extern "C" float DAT_1458cf108;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2bf0()
{
    float v = DAT_1458cf0d8;
    DAT_1458cf100 = v;
    DAT_1458cf104 = v;
    DAT_1458cf108 = v;
}
}   // namespace f4m_1429a2bf0

// @f4 0x1429a2c20
namespace f4m_1429a2c20 {
extern "C" float DAT_1436ce4ec;
extern "C" float DAT_1458cf0f0;
extern "C" float DAT_1458cf0f4;
extern "C" float DAT_1458cf0f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2c20()
{
    float v = DAT_1436ce4ec;
    DAT_1458cf0f0 = v;
    DAT_1458cf0f4 = v;
    DAT_1458cf0f8 = v;
}
}   // namespace f4m_1429a2c20

// @f4 0x1429a2c50
namespace f4m_1429a2c50 {
void DAT_142b529e0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2c50()
{
    return FUN_142936bcc(DAT_142b529e0);
}
}   // namespace f4m_1429a2c50

// @f4 0x1429a2c60
namespace f4m_1429a2c60 {
void DAT_142b529f0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2c60()
{
    return FUN_142936bcc(DAT_142b529f0);
}
}   // namespace f4m_1429a2c60

// @f4 0x1429a2c70
namespace f4m_1429a2c70 {
extern unsigned char DAT_1458cf110[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2c70()
{
	FUN_1414a5bf0(DAT_1458cf110, 0);
}
}   // namespace f4m_1429a2c70

// @f4 0x1429a2c80
namespace f4m_1429a2c80 {
extern float DAT_1436ce7a4;
extern float DAT_1458cf118;

// Derives one global setting from another at startup.
void FUN_1429a2c80()
{
    DAT_1458cf118 = 1.0f / DAT_1436ce7a4;
}
}   // namespace f4m_1429a2c80

// @f4 0x1429a2ca0
namespace f4m_1429a2ca0 {
struct BSTScatterTable_1429a2ca0 {
    uint8_t pad[0x198];
    void* entries;
};

struct BSTFactoryManager_1429a2ca0 {
    uint64_t pad;
    BSTScatterTable_1429a2ca0 table;
};

struct NoOpPreviousValueFunctor_1429a2ca0 {};

extern "C" {
    extern void* DAT_1436ce7b0;
    extern const uint32_t DAT_142c4c900;
    extern const void* DAT_142c4cad8[];
    void FUN_142b52a00();
    int atexit(void (*func)(void));
    BSTFactoryManager_1429a2ca0& FUN_140046020();
    void FUN_141b107a0(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool FUN_140057c60(BSTScatterTable_1429a2ca0* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_1429a2ca0& functor);
    void FUN_140059030(BSTScatterTable_1429a2ca0* tbl);
}

static inline void InsertEntry_1429a2ca0(BSTScatterTable_1429a2ca0* table, uint32_t keyVal, const uint32_t& keyRef, void* const& value) {
    uint32_t hash;
    FUN_141b107a0(hash, keyVal, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_1429a2ca0 functor;
    if (!FUN_140057c60(table, table->entries, hh, keyRef, value, functor)) {
        do {
            FUN_140059030(table);
        } while (!FUN_140057c60(table, table->entries, hh, keyRef, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x1429a2ca0
int InitCreator_1429a2ca0() {
    {
        void* creator = &DAT_1436ce7b0;
        BSTFactoryManager_1429a2ca0& mgr = FUN_140046020();
        InsertEntry_1429a2ca0(&mgr.table, 1, DAT_142c4c900, creator);
        DAT_1436ce7b0 = const_cast<void*>(static_cast<const void*>(DAT_142c4cad8));
    }
    return atexit(FUN_142b52a00);
}
}   // namespace f4m_1429a2ca0

// @f4 0x1429a2d70
namespace f4m_1429a2d70 {
extern "C" float DAT_1458cf118;
extern "C" float DAT_1458cf130;
extern "C" float DAT_1458cf134;
extern "C" float DAT_1458cf138;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2d70()
{
    float v = DAT_1458cf118;
    DAT_1458cf130 = v;
    DAT_1458cf134 = v;
    DAT_1458cf138 = v;
}
}   // namespace f4m_1429a2d70

// @f4 0x1429a2da0
namespace f4m_1429a2da0 {
extern "C" float DAT_1436ce7a4;
extern "C" float DAT_1458cf120;
extern "C" float DAT_1458cf124;
extern "C" float DAT_1458cf128;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2da0()
{
    float v = DAT_1436ce7a4;
    DAT_1458cf120 = v;
    DAT_1458cf124 = v;
    DAT_1458cf128 = v;
}
}   // namespace f4m_1429a2da0

// @f4 0x1429a2dd0
namespace f4m_1429a2dd0 {
extern float DAT_1436ce994;
extern float DAT_1458cf168;

void FUN_1429a2dd0()
{
    DAT_1458cf168 = DAT_1436ce994;
}
}   // namespace f4m_1429a2dd0

// @f4 0x1429a2df0
namespace f4m_1429a2df0 {
extern float DAT_1458cf168;
extern float DAT_1458cf164;

// Derives one global setting from another at startup.
void FUN_1429a2df0()
{
    DAT_1458cf164 = DAT_1458cf168 * 90.0f;
}
}   // namespace f4m_1429a2df0

// @f4 0x1429a2e10
namespace f4m_1429a2e10 {
extern float DAT_1436ce99c;
extern float DAT_1458cf160;

// Derives one global setting from another at startup.
void FUN_1429a2e10()
{
    DAT_1458cf160 = 1.0f / DAT_1436ce99c;
}
}   // namespace f4m_1429a2e10

// @f4 0x1429a2e30
namespace f4m_1429a2e30 {
extern "C" float DAT_1458cf160;
extern "C" float DAT_1458cf180;
extern "C" float DAT_1458cf184;
extern "C" float DAT_1458cf188;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2e30()
{
    float v = DAT_1458cf160;
    DAT_1458cf180 = v;
    DAT_1458cf184 = v;
    DAT_1458cf188 = v;
}
}   // namespace f4m_1429a2e30

// @f4 0x1429a2e60
namespace f4m_1429a2e60 {
extern "C" float DAT_1436ce99c;
extern "C" float DAT_1458cf170;
extern "C" float DAT_1458cf174;
extern "C" float DAT_1458cf178;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2e60()
{
    float v = DAT_1436ce99c;
    DAT_1458cf170 = v;
    DAT_1458cf174 = v;
    DAT_1458cf178 = v;
}
}   // namespace f4m_1429a2e60

// @f4 0x1429a2e90
namespace f4m_1429a2e90 {
void DAT_142b52a10();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2e90()
{
    return FUN_142936bcc(DAT_142b52a10);
}
}   // namespace f4m_1429a2e90

// @f4 0x1429a2ea0
namespace f4m_1429a2ea0 {
void DAT_142b52a20();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2ea0()
{
    return FUN_142936bcc(DAT_142b52a20);
}
}   // namespace f4m_1429a2ea0

// @f4 0x1429a2eb0
namespace f4m_1429a2eb0 {
void DAT_142b52a30();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2eb0()
{
    return FUN_142936bcc(DAT_142b52a30);
}
}   // namespace f4m_1429a2eb0

// @f4 0x1429a2ec0
namespace f4m_1429a2ec0 {
void DAT_142b52a40();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2ec0()
{
    return FUN_142936bcc(DAT_142b52a40);
}
}   // namespace f4m_1429a2ec0

// @f4 0x1429a2ed0
namespace f4m_1429a2ed0 {
void DAT_142b52a50();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2ed0()
{
    return FUN_142936bcc(DAT_142b52a50);
}
}   // namespace f4m_1429a2ed0

// @f4 0x1429a2ee0
namespace f4m_1429a2ee0 {
extern unsigned char DAT_1458cf198[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a2ee0()
{
	FUN_1414a5bf0(DAT_1458cf198, 0);
}
}   // namespace f4m_1429a2ee0

// @f4 0x1429a2ef0
namespace f4m_1429a2ef0 {
extern float DAT_1436ceb24;
extern float DAT_1458cf190;

// Derives one global setting from another at startup.
void FUN_1429a2ef0()
{
    DAT_1458cf190 = 1.0f / DAT_1436ceb24;
}
}   // namespace f4m_1429a2ef0

// @f4 0x1429a2f10
namespace f4m_1429a2f10 {
extern float DAT_1436ceb30;
extern float DAT_1458cf194;

// Derives one global setting from another at startup.
void FUN_1429a2f10()
{
    DAT_1458cf194 = DAT_1436ceb30 * 0.5f;
}
}   // namespace f4m_1429a2f10

// @f4 0x1429a2f30
namespace f4m_1429a2f30 {
extern "C" float DAT_1458cf190;
extern "C" float DAT_1458cf1c0;
extern "C" float DAT_1458cf1c4;
extern "C" float DAT_1458cf1c8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2f30()
{
    float v = DAT_1458cf190;
    DAT_1458cf1c0 = v;
    DAT_1458cf1c4 = v;
    DAT_1458cf1c8 = v;
}
}   // namespace f4m_1429a2f30

// @f4 0x1429a2f60
namespace f4m_1429a2f60 {
extern "C" float DAT_1436ceb24;
extern "C" float DAT_1458cf1b0;
extern "C" float DAT_1458cf1b4;
extern "C" float DAT_1458cf1b8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a2f60()
{
    float v = DAT_1436ceb24;
    DAT_1458cf1b0 = v;
    DAT_1458cf1b4 = v;
    DAT_1458cf1b8 = v;
}
}   // namespace f4m_1429a2f60

// @f4 0x1429a2f90
namespace f4m_1429a2f90 {
void DAT_142b52a60();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2f90()
{
    return FUN_142936bcc(DAT_142b52a60);
}
}   // namespace f4m_1429a2f90

// @f4 0x1429a2fa0
namespace f4m_1429a2fa0 {
void DAT_142b52a70();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a2fa0()
{
    return FUN_142936bcc(DAT_142b52a70);
}
}   // namespace f4m_1429a2fa0

// @f4 0x1429a2fb0
namespace f4m_1429a2fb0 {
extern char DAT_14006a330;
extern char DAT_1458cf1d1;
void FUN_140151e10(void *text, uint8_t value, void *data);

void FUN_1429a2fb0() { FUN_140151e10(&DAT_1458cf1d1, 0x30, &DAT_14006a330); }
}   // namespace f4m_1429a2fb0

// @f4 0x1429a2fd0
namespace f4m_1429a2fd0 {
extern void* DAT_1436cec40;
extern void* DAT_142c4d838[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b52aa0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429a2fd0()
{
	FUN_140151bd0(0x30, &DAT_1436cec40);
	DAT_1436cec40 = DAT_142c4d838;
	FUN_142936bcc(FUN_142b52aa0);
}
}   // namespace f4m_1429a2fd0
