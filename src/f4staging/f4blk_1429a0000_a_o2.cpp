// src/f4staging/f4blk_1429a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429aa040
namespace f4m_1429aa040 {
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
extern Setting DAT_1436d5338;   // INISetting "bSkipAnimationTextExport:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b56d40();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSkipAnimationTextExport:Animation": registers it with the INISettingCollection.
// src: STRING "bSkipAnimationTextExport:Animation" (the key of the setting at DAT_1436d5338)
void InitINISetting_bSkipAnimationTextExport_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436d5338);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b56d40);
}
}   // namespace f4m_1429aa040

// @f4 0x1429aa0a0
namespace f4m_1429aa0a0 {
extern float DAT_1436d51b4;
extern float DAT_1458d309c;

// Derives one global setting from another at startup.
void FUN_1429aa0a0()
{
    DAT_1458d309c = 1.0f / DAT_1436d51b4;
}
}   // namespace f4m_1429aa0a0

// @f4 0x1429aa0c0
namespace f4m_1429aa0c0 {
extern float DAT_1458d3094;
extern float DAT_1458d3098;

void FUN_1429aa0c0()
{
    DAT_1458d3098 = DAT_1458d3094;
}
}   // namespace f4m_1429aa0c0

// @f4 0x1429aa0e0
namespace f4m_1429aa0e0 {
extern float DAT_1458d3094;
extern float DAT_1458d30a0;

void FUN_1429aa0e0()
{
    DAT_1458d30a0 = DAT_1458d3094;
}
}   // namespace f4m_1429aa0e0

// @f4 0x1429aa100
namespace f4m_1429aa100 {
extern float DAT_1458d3088;
extern float DAT_1458d308c;

void FUN_1429aa100()
{
    DAT_1458d308c = DAT_1458d3088;
}
}   // namespace f4m_1429aa100

// @f4 0x1429aa120
namespace f4m_1429aa120 {
extern float DAT_1458d3088;
extern float DAT_1458d3090;

void FUN_1429aa120()
{
    DAT_1458d3090 = DAT_1458d3088;
}
}   // namespace f4m_1429aa120

// @f4 0x1429aa1a0
namespace f4m_1429aa1a0 {
struct BSFixedString;
extern BSFixedString DAT_1458d30c8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b56de0();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_1429aa1a0()
{
    FUN_141b41d40(&DAT_1458d30c8, "ScriptObject");
    return FUN_142936bcc(FUN_142b56de0);
}
}   // namespace f4m_1429aa1a0

// @f4 0x1429aa230
namespace f4m_1429aa230 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d30a8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b56e30();

void FUN_1429aa230()
{
    FUN_141b41d40(DAT_1458d30a8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b56e30);
}
}   // namespace f4m_1429aa230

// @f4 0x1429aa440
namespace f4m_1429aa440 {
struct BSFixedString;
extern BSFixedString DAT_1458d30c0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b56f80();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_1429aa440()
{
    FUN_141b41d40(&DAT_1458d30c0, "self");
    return FUN_142936bcc(FUN_142b56f80);
}
}   // namespace f4m_1429aa440

// @f4 0x1429aa470
namespace f4m_1429aa470 {
struct BSFixedString;
extern BSFixedString DAT_1458d30b8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b56f90();
int FUN_142936bcc(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int FUN_1429aa470()
{
    FUN_141b41d40(&DAT_1458d30b8, "::State");
    return FUN_142936bcc(FUN_142b56f90);
}
}   // namespace f4m_1429aa470

// @f4 0x1429aa4a0
namespace f4m_1429aa4a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d30b0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b56fa0();

void FUN_1429aa4a0()
{
    FUN_141b41d40(DAT_1458d30b0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b56fa0);
}
}   // namespace f4m_1429aa4a0

// @f4 0x1429aa4d0
namespace f4m_1429aa4d0 {
extern "C" float DAT_1458d309c;
extern "C" float DAT_1458d31e0;
extern "C" float DAT_1458d31e4;
extern "C" float DAT_1458d31e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aa4d0()
{
    float v = DAT_1458d309c;
    DAT_1458d31e0 = v;
    DAT_1458d31e4 = v;
    DAT_1458d31e8 = v;
}
}   // namespace f4m_1429aa4d0

// @f4 0x1429aa500
namespace f4m_1429aa500 {
extern "C" float DAT_1436d51b4;
extern "C" float DAT_1458d31d0;
extern "C" float DAT_1458d31d4;
extern "C" float DAT_1458d31d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aa500()
{
    float v = DAT_1436d51b4;
    DAT_1458d31d0 = v;
    DAT_1458d31d4 = v;
    DAT_1458d31d8 = v;
}
}   // namespace f4m_1429aa500

// @f4 0x1429aa530
namespace f4m_1429aa530 {
extern uint8_t DAT_142b56fb0;
void* FUN_142936bcc(void*);

void* FUN_1429aa530(void) {
    return FUN_142936bcc(&DAT_142b56fb0);
}
}   // namespace f4m_1429aa530

// @f4 0x1429aa540
namespace f4m_1429aa540 {
extern uint8_t DAT_142b56fc0;
void* FUN_142936bcc(void*);

void* FUN_1429aa540(void) {
    return FUN_142936bcc(&DAT_142b56fc0);
}
}   // namespace f4m_1429aa540

// @f4 0x1429aa550
namespace f4m_1429aa550 {
extern uint8_t DAT_142b56fd0;
void* FUN_142936bcc(void*);

void* FUN_1429aa550(void) {
    return FUN_142936bcc(&DAT_142b56fd0);
}
}   // namespace f4m_1429aa550

// @f4 0x1429aa560
namespace f4m_1429aa560 {
extern uint8_t DAT_142b56fe0;
void* FUN_142936bcc(void*);

void* FUN_1429aa560(void) {
    return FUN_142936bcc(&DAT_142b56fe0);
}
}   // namespace f4m_1429aa560

// @f4 0x1429aa6d0
namespace f4m_1429aa6d0 {
extern unsigned char DAT_1458d3368[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aa6d0()
{
	FUN_1414a5bf0(DAT_1458d3368, 0);
}
}   // namespace f4m_1429aa6d0

// @f4 0x1429aa6e0
namespace f4m_1429aa6e0 {
extern uint8_t DAT_142b570e0;
void* FUN_142936bcc(void*);

void* FUN_1429aa6e0(void) {
    return FUN_142936bcc(&DAT_142b570e0);
}
}   // namespace f4m_1429aa6e0

// @f4 0x1429aa6f0
namespace f4m_1429aa6f0 {
extern uint8_t DAT_142b570f0;
void* FUN_142936bcc(void*);

void* FUN_1429aa6f0(void) {
    return FUN_142936bcc(&DAT_142b570f0);
}
}   // namespace f4m_1429aa6f0

// @f4 0x1429aa700
namespace f4m_1429aa700 {
extern uint8_t DAT_142b57100;
void* FUN_142936bcc(void*);

void* FUN_1429aa700(void) {
    return FUN_142936bcc(&DAT_142b57100);
}
}   // namespace f4m_1429aa700

// @f4 0x1429aa710
namespace f4m_1429aa710 {
extern float DAT_1458d3378;
extern float DAT_1458d3384;

// Derives one global setting from another at startup.
void FUN_1429aa710()
{
    DAT_1458d3384 = DAT_1458d3378 * 15.0f;
}
}   // namespace f4m_1429aa710

// @f4 0x1429aa730
namespace f4m_1429aa730 {
extern float DAT_1436d5c08;
extern float DAT_1458d3378;

void FUN_1429aa730()
{
    DAT_1458d3378 = DAT_1436d5c08;
}
}   // namespace f4m_1429aa730

// @f4 0x1429aa750
namespace f4m_1429aa750 {
extern unsigned char DAT_1458d3390[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aa750()
{
	FUN_1414a5bf0(DAT_1458d3390, 0);
}
}   // namespace f4m_1429aa750

// @f4 0x1429aa760
namespace f4m_1429aa760 {
extern float DAT_1458d3384;
extern float DAT_1458d3388;

void FUN_1429aa760()
{
    DAT_1458d3388 = DAT_1458d3384;
}
}   // namespace f4m_1429aa760

// @f4 0x1429aa780
namespace f4m_1429aa780 {
extern float DAT_1458d3378;
extern float DAT_1458d337c;

void FUN_1429aa780()
{
    DAT_1458d337c = DAT_1458d3378;
}
}   // namespace f4m_1429aa780

// @f4 0x1429aa7a0
namespace f4m_1429aa7a0 {
extern float DAT_1458d3378;
extern float DAT_1458d3380;

void FUN_1429aa7a0()
{
    DAT_1458d3380 = DAT_1458d3378;
}
}   // namespace f4m_1429aa7a0

// @f4 0x1429aa7c0
namespace f4m_1429aa7c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b57110();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429aa7c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b57110);
}
}   // namespace f4m_1429aa7c0

// @f4 0x1429aa7f0
namespace f4m_1429aa7f0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429aa7f0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429aa7f0

// @f4 0x1429aa800
namespace f4m_1429aa800 {
extern uint8_t DAT_142b57170;
void* FUN_142936bcc(void*);

void* FUN_1429aa800(void) {
    return FUN_142936bcc(&DAT_142b57170);
}
}   // namespace f4m_1429aa800

// @f4 0x1429aa810
namespace f4m_1429aa810 {
extern uint8_t DAT_142b57180;
void* FUN_142936bcc(void*);

void* FUN_1429aa810(void) {
    return FUN_142936bcc(&DAT_142b57180);
}
}   // namespace f4m_1429aa810

// @f4 0x1429aa820
namespace f4m_1429aa820 {
extern uint8_t DAT_142b57190;
void* FUN_142936bcc(void*);

void* FUN_1429aa820(void) {
    return FUN_142936bcc(&DAT_142b57190);
}
}   // namespace f4m_1429aa820

// @f4 0x1429aa830
namespace f4m_1429aa830 {
extern float DAT_1458d33a8;
extern float DAT_1458d33b4;

// Derives one global setting from another at startup.
void FUN_1429aa830()
{
    DAT_1458d33b4 = DAT_1458d33a8 * 15.0f;
}
}   // namespace f4m_1429aa830

// @f4 0x1429aa850
namespace f4m_1429aa850 {
extern float DAT_1436d5c68;
extern float DAT_1458d33a8;

void FUN_1429aa850()
{
    DAT_1458d33a8 = DAT_1436d5c68;
}
}   // namespace f4m_1429aa850

// @f4 0x1429aa870
namespace f4m_1429aa870 {
extern unsigned char DAT_1458d33a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aa870()
{
	FUN_1414a5bf0(DAT_1458d33a0, 0);
}
}   // namespace f4m_1429aa870

// @f4 0x1429aa880
namespace f4m_1429aa880 {
extern float DAT_1436d5c9c;
extern float DAT_1458d33bc;

// Derives one global setting from another at startup.
void FUN_1429aa880()
{
    DAT_1458d33bc = 1.0f / DAT_1436d5c9c;
}
}   // namespace f4m_1429aa880

// @f4 0x1429aa8a0
namespace f4m_1429aa8a0 {
extern float DAT_1458d33b4;
extern float DAT_1458d33b8;

void FUN_1429aa8a0()
{
    DAT_1458d33b8 = DAT_1458d33b4;
}
}   // namespace f4m_1429aa8a0

// @f4 0x1429aa8c0
namespace f4m_1429aa8c0 {
extern float DAT_1458d33a8;
extern float DAT_1458d33ac;

void FUN_1429aa8c0()
{
    DAT_1458d33ac = DAT_1458d33a8;
}
}   // namespace f4m_1429aa8c0

// @f4 0x1429aa8e0
namespace f4m_1429aa8e0 {
extern float DAT_1458d33a8;
extern float DAT_1458d33b0;

void FUN_1429aa8e0()
{
    DAT_1458d33b0 = DAT_1458d33a8;
}
}   // namespace f4m_1429aa8e0

// @f4 0x1429aa900
namespace f4m_1429aa900 {
extern "C" float DAT_1458d33bc;
extern "C" float DAT_1458d33d0;
extern "C" float DAT_1458d33d4;
extern "C" float DAT_1458d33d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aa900()
{
    float v = DAT_1458d33bc;
    DAT_1458d33d0 = v;
    DAT_1458d33d4 = v;
    DAT_1458d33d8 = v;
}
}   // namespace f4m_1429aa900

// @f4 0x1429aa930
namespace f4m_1429aa930 {
extern "C" float DAT_1436d5c9c;
extern "C" float DAT_1458d33c0;
extern "C" float DAT_1458d33c4;
extern "C" float DAT_1458d33c8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aa930()
{
    float v = DAT_1436d5c9c;
    DAT_1458d33c0 = v;
    DAT_1458d33c4 = v;
    DAT_1458d33c8 = v;
}
}   // namespace f4m_1429aa930

// @f4 0x1429aa960
namespace f4m_1429aa960 {
extern unsigned char DAT_1438cd038[];
void FUN_142b571a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429aa960() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b571a0);
}
}   // namespace f4m_1429aa960

// @f4 0x1429aa990
namespace f4m_1429aa990 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429aa990(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429aa990

// @f4 0x1429aa9a0
namespace f4m_1429aa9a0 {
extern uint8_t DAT_142b57200;
void* FUN_142936bcc(void*);

void* FUN_1429aa9a0(void) {
    return FUN_142936bcc(&DAT_142b57200);
}
}   // namespace f4m_1429aa9a0

// @f4 0x1429aa9b0
namespace f4m_1429aa9b0 {
extern uint8_t DAT_142b57210;
void* FUN_142936bcc(void*);

void* FUN_1429aa9b0(void) {
    return FUN_142936bcc(&DAT_142b57210);
}
}   // namespace f4m_1429aa9b0

// @f4 0x1429aa9c0
namespace f4m_1429aa9c0 {
extern uint8_t DAT_142b57220;
void* FUN_142936bcc(void*);

void* FUN_1429aa9c0(void) {
    return FUN_142936bcc(&DAT_142b57220);
}
}   // namespace f4m_1429aa9c0

// @f4 0x1429aa9d0
namespace f4m_1429aa9d0 {
extern uint8_t DAT_142b57230;
void* FUN_142936bcc(void*);

void* FUN_1429aa9d0(void) {
    return FUN_142936bcc(&DAT_142b57230);
}
}   // namespace f4m_1429aa9d0

// @f4 0x1429aa9e0
namespace f4m_1429aa9e0 {
extern uint8_t DAT_142b57240;
void* FUN_142936bcc(void*);

void* FUN_1429aa9e0(void) {
    return FUN_142936bcc(&DAT_142b57240);
}
}   // namespace f4m_1429aa9e0

// @f4 0x1429aa9f0
namespace f4m_1429aa9f0 {
extern float DAT_1458d33f0;
extern float DAT_1458d33fc;

// Derives one global setting from another at startup.
void FUN_1429aa9f0()
{
    DAT_1458d33fc = DAT_1458d33f0 * 15.0f;
}
}   // namespace f4m_1429aa9f0

// @f4 0x1429aaa10
namespace f4m_1429aaa10 {
extern float DAT_1436d5cf8;
extern float DAT_1458d33f0;

void FUN_1429aaa10()
{
    DAT_1458d33f0 = DAT_1436d5cf8;
}
}   // namespace f4m_1429aaa10

// @f4 0x1429aaa30
namespace f4m_1429aaa30 {
extern unsigned char DAT_1458d33e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aaa30()
{
	FUN_1414a5bf0(DAT_1458d33e8, 0);
}
}   // namespace f4m_1429aaa30

// @f4 0x1429aaa40
namespace f4m_1429aaa40 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* lpCriticalSection);

void FUN_142936bcc(void* destructor);

extern unsigned char DAT_1458d3408[];
extern unsigned char DAT_142b572a0[];

void FUN_1429aaa40()
{
    InitializeCriticalSection(DAT_1458d3408);
    FUN_142936bcc(DAT_142b572a0);
}
}   // namespace f4m_1429aaa40

// @f4 0x1429aaa70
namespace f4m_1429aaa70 {
extern float DAT_1436d5d08;
extern float DAT_1458d33e4;

// Derives one global setting from another at startup.
void FUN_1429aaa70()
{
    DAT_1458d33e4 = 1.0f / DAT_1436d5d08;
}
}   // namespace f4m_1429aaa70

// @f4 0x1429aaa90
namespace f4m_1429aaa90 {
extern float DAT_1458d33fc;
extern float DAT_1458d3400;

void FUN_1429aaa90()
{
    DAT_1458d3400 = DAT_1458d33fc;
}
}   // namespace f4m_1429aaa90

// @f4 0x1429aaab0
namespace f4m_1429aaab0 {
extern float DAT_1458d33f0;
extern float DAT_1458d33f4;

void FUN_1429aaab0()
{
    DAT_1458d33f4 = DAT_1458d33f0;
}
}   // namespace f4m_1429aaab0

// @f4 0x1429aaad0
namespace f4m_1429aaad0 {
extern float DAT_1458d33f0;
extern float DAT_1458d33f8;

void FUN_1429aaad0()
{
    DAT_1458d33f8 = DAT_1458d33f0;
}
}   // namespace f4m_1429aaad0

// @f4 0x1429aaaf0
namespace f4m_1429aaaf0 {
extern "C" float DAT_1458d33e4;
extern "C" float DAT_1458d3440;
extern "C" float DAT_1458d3444;
extern "C" float DAT_1458d3448;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aaaf0()
{
    float v = DAT_1458d33e4;
    DAT_1458d3440 = v;
    DAT_1458d3444 = v;
    DAT_1458d3448 = v;
}
}   // namespace f4m_1429aaaf0

// @f4 0x1429aab20
namespace f4m_1429aab20 {
extern "C" float DAT_1436d5d08;
extern "C" float DAT_1458d3430;
extern "C" float DAT_1458d3434;
extern "C" float DAT_1458d3438;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aab20()
{
    float v = DAT_1436d5d08;
    DAT_1458d3430 = v;
    DAT_1458d3434 = v;
    DAT_1458d3438 = v;
}
}   // namespace f4m_1429aab20

// @f4 0x1429aab50
namespace f4m_1429aab50 {
extern uint8_t DAT_142b572b0;
void* FUN_142936bcc(void*);

void* FUN_1429aab50(void) {
    return FUN_142936bcc(&DAT_142b572b0);
}
}   // namespace f4m_1429aab50

// @f4 0x1429aab60
namespace f4m_1429aab60 {
extern uint8_t DAT_142b572c0;
void* FUN_142936bcc(void*);

void* FUN_1429aab60(void) {
    return FUN_142936bcc(&DAT_142b572c0);
}
}   // namespace f4m_1429aab60

// @f4 0x1429aab70
namespace f4m_1429aab70 {
extern unsigned char DAT_1438cd038[];
void FUN_142b572d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429aab70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b572d0);
}
}   // namespace f4m_1429aab70

// @f4 0x1429aaba0
namespace f4m_1429aaba0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429aaba0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429aaba0

// @f4 0x1429aabb0
namespace f4m_1429aabb0 {
extern uint8_t DAT_142b57330;
void* FUN_142936bcc(void*);

void* FUN_1429aabb0(void) {
    return FUN_142936bcc(&DAT_142b57330);
}
}   // namespace f4m_1429aabb0

// @f4 0x1429aabc0
namespace f4m_1429aabc0 {
extern uint8_t DAT_142b57340;
void* FUN_142936bcc(void*);

void* FUN_1429aabc0(void) {
    return FUN_142936bcc(&DAT_142b57340);
}
}   // namespace f4m_1429aabc0

// @f4 0x1429aabd0
namespace f4m_1429aabd0 {
extern uint8_t DAT_142b57350;
void* FUN_142936bcc(void*);

void* FUN_1429aabd0(void) {
    return FUN_142936bcc(&DAT_142b57350);
}
}   // namespace f4m_1429aabd0

// @f4 0x1429aabe0
namespace f4m_1429aabe0 {
extern float DAT_1458d3488;
extern float DAT_1458d3494;

// Derives one global setting from another at startup.
void FUN_1429aabe0()
{
    DAT_1458d3494 = DAT_1458d3488 * 15.0f;
}
}   // namespace f4m_1429aabe0

// @f4 0x1429aac00
namespace f4m_1429aac00 {
extern float DAT_1436d5ec0;
extern float DAT_1458d3488;

void FUN_1429aac00()
{
    DAT_1458d3488 = DAT_1436d5ec0;
}
}   // namespace f4m_1429aac00

// @f4 0x1429aac20
namespace f4m_1429aac20 {
extern unsigned char DAT_1458d3480[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aac20()
{
	FUN_1414a5bf0(DAT_1458d3480, 0);
}
}   // namespace f4m_1429aac20

// @f4 0x1429aac30
namespace f4m_1429aac30 {
extern float DAT_1436d5ef4;
extern float DAT_1458d349c;

// Derives one global setting from another at startup.
void FUN_1429aac30()
{
    DAT_1458d349c = 1.0f / DAT_1436d5ef4;
}
}   // namespace f4m_1429aac30

// @f4 0x1429aac50
namespace f4m_1429aac50 {
extern float DAT_1458d3494;
extern float DAT_1458d3498;

void FUN_1429aac50()
{
    DAT_1458d3498 = DAT_1458d3494;
}
}   // namespace f4m_1429aac50

// @f4 0x1429aac70
namespace f4m_1429aac70 {
extern float DAT_1458d3488;
extern float DAT_1458d348c;

void FUN_1429aac70()
{
    DAT_1458d348c = DAT_1458d3488;
}
}   // namespace f4m_1429aac70

// @f4 0x1429aac90
namespace f4m_1429aac90 {
extern float DAT_1458d3488;
extern float DAT_1458d3490;

void FUN_1429aac90()
{
    DAT_1458d3490 = DAT_1458d3488;
}
}   // namespace f4m_1429aac90

// @f4 0x1429aacb0
namespace f4m_1429aacb0 {
extern "C" float DAT_1458d349c;
extern "C" float DAT_1458d34b0;
extern "C" float DAT_1458d34b4;
extern "C" float DAT_1458d34b8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aacb0()
{
    float v = DAT_1458d349c;
    DAT_1458d34b0 = v;
    DAT_1458d34b4 = v;
    DAT_1458d34b8 = v;
}
}   // namespace f4m_1429aacb0

// @f4 0x1429aace0
namespace f4m_1429aace0 {
extern "C" float DAT_1436d5ef4;
extern "C" float DAT_1458d34a0;
extern "C" float DAT_1458d34a4;
extern "C" float DAT_1458d34a8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aace0()
{
    float v = DAT_1436d5ef4;
    DAT_1458d34a0 = v;
    DAT_1458d34a4 = v;
    DAT_1458d34a8 = v;
}
}   // namespace f4m_1429aace0

// @f4 0x1429aad10
namespace f4m_1429aad10 {
extern uint8_t DAT_142b57360;
void* FUN_142936bcc(void*);

void* FUN_1429aad10(void) {
    return FUN_142936bcc(&DAT_142b57360);
}
}   // namespace f4m_1429aad10

// @f4 0x1429aad20
namespace f4m_1429aad20 {
extern uint8_t DAT_142b57370;
void* FUN_142936bcc(void*);

void* FUN_1429aad20(void) {
    return FUN_142936bcc(&DAT_142b57370);
}
}   // namespace f4m_1429aad20

// @f4 0x1429aad30
namespace f4m_1429aad30 {
extern uint8_t DAT_142b57380;
void* FUN_142936bcc(void*);

void* FUN_1429aad30(void) {
    return FUN_142936bcc(&DAT_142b57380);
}
}   // namespace f4m_1429aad30

// @f4 0x1429aad40
namespace f4m_1429aad40 {
extern float DAT_1458d34c0;
extern float DAT_1458d34cc;

// Derives one global setting from another at startup.
void FUN_1429aad40()
{
    DAT_1458d34cc = DAT_1458d34c0 * 15.0f;
}
}   // namespace f4m_1429aad40

// @f4 0x1429aad60
namespace f4m_1429aad60 {
extern float DAT_1436d5f20;
extern float DAT_1458d34c0;

void FUN_1429aad60()
{
    DAT_1458d34c0 = DAT_1436d5f20;
}
}   // namespace f4m_1429aad60

// @f4 0x1429aad80
namespace f4m_1429aad80 {
extern unsigned char DAT_1458d34d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aad80()
{
	FUN_1414a5bf0(DAT_1458d34d8, 0);
}
}   // namespace f4m_1429aad80

// @f4 0x1429aad90
namespace f4m_1429aad90 {
extern float DAT_1458d34cc;
extern float DAT_1458d34d0;

void FUN_1429aad90()
{
    DAT_1458d34d0 = DAT_1458d34cc;
}
}   // namespace f4m_1429aad90

// @f4 0x1429aadb0
namespace f4m_1429aadb0 {
extern float DAT_1458d34c0;
extern float DAT_1458d34c4;

void FUN_1429aadb0()
{
    DAT_1458d34c4 = DAT_1458d34c0;
}
}   // namespace f4m_1429aadb0

// @f4 0x1429aadd0
namespace f4m_1429aadd0 {
extern float DAT_1458d34c0;
extern float DAT_1458d34c8;

void FUN_1429aadd0()
{
    DAT_1458d34c8 = DAT_1458d34c0;
}
}   // namespace f4m_1429aadd0

// @f4 0x1429aadf0
namespace f4m_1429aadf0 {
extern uint8_t DAT_142b57390;
void* FUN_142936bcc(void*);

void* FUN_1429aadf0(void) {
    return FUN_142936bcc(&DAT_142b57390);
}
}   // namespace f4m_1429aadf0

// @f4 0x1429aae00
namespace f4m_1429aae00 {
extern uint8_t DAT_142b573a0;
void* FUN_142936bcc(void*);

void* FUN_1429aae00(void) {
    return FUN_142936bcc(&DAT_142b573a0);
}
}   // namespace f4m_1429aae00

// @f4 0x1429aae10
namespace f4m_1429aae10 {
extern uint8_t DAT_142b573b0;
void* FUN_142936bcc(void*);

void* FUN_1429aae10(void) {
    return FUN_142936bcc(&DAT_142b573b0);
}
}   // namespace f4m_1429aae10

// @f4 0x1429aae20
namespace f4m_1429aae20 {
extern uint8_t DAT_142b573c0;
void* FUN_142936bcc(void*);

void* FUN_1429aae20(void) {
    return FUN_142936bcc(&DAT_142b573c0);
}
}   // namespace f4m_1429aae20

// @f4 0x1429aae30
namespace f4m_1429aae30 {
struct BSFixedString;
extern BSFixedString DAT_1458d3508;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b573d0();
int FUN_142936bcc(void (*function)());

// Builds the global "Close" string and schedules its release.  src: STRING "Close"
int FUN_1429aae30()
{
    FUN_141b41d40(&DAT_1458d3508, "Close");
    return FUN_142936bcc(FUN_142b573d0);
}
}   // namespace f4m_1429aae30

// @f4 0x1429aaef0
namespace f4m_1429aaef0 {
struct BSFixedString;
extern BSFixedString DAT_1458d3500;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b57490();
int FUN_142936bcc(void (*function)());

// Builds the global "Open" string and schedules its release.  src: STRING "Open"
int FUN_1429aaef0()
{
    FUN_141b41d40(&DAT_1458d3500, "Open");
    return FUN_142936bcc(FUN_142b57490);
}
}   // namespace f4m_1429aaef0

// @f4 0x1429aaf20
namespace f4m_1429aaf20 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_1458d3528;
extern uint8_t DAT_145c08fe8;
}

// src: string BSAutoCloseController; registers this Gamebryo type.
void RegisterType_BSAutoCloseController()
{
    FUN_141ba6400(&DAT_1458d3528, "BSAutoCloseController", &DAT_145c08fe8);
}
}   // namespace f4m_1429aaf20

// @f4 0x1429aaf40
namespace f4m_1429aaf40 {
extern float DAT_1458d34ec;
extern float DAT_1458d34f8;

// Derives one global setting from another at startup.
void FUN_1429aaf40()
{
    DAT_1458d34f8 = DAT_1458d34ec * 15.0f;
}
}   // namespace f4m_1429aaf40

// @f4 0x1429aaf60
namespace f4m_1429aaf60 {
extern float DAT_1436d5f58;
extern float DAT_1458d34ec;

void FUN_1429aaf60()
{
    DAT_1458d34ec = DAT_1436d5f58;
}
}   // namespace f4m_1429aaf60

// @f4 0x1429aaf80
namespace f4m_1429aaf80 {
extern unsigned char DAT_1458d34e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aaf80()
{
	FUN_1414a5bf0(DAT_1458d34e0, 0);
}
}   // namespace f4m_1429aaf80

// @f4 0x1429aaf90
namespace f4m_1429aaf90 {
struct BSFixedString;
extern BSFixedString DAT_1458d3510;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b574a0();
int FUN_142936bcc(void (*function)());

// Builds the global "OpenClose" string and schedules its release.  src: STRING "OpenClose"
int FUN_1429aaf90()
{
    FUN_141b41d40(&DAT_1458d3510, "OpenClose");
    return FUN_142936bcc(FUN_142b574a0);
}
}   // namespace f4m_1429aaf90

// @f4 0x1429aafc0
namespace f4m_1429aafc0 {
extern uint8_t DAT_142b574b0;
void* FUN_142936bcc(void*);

void* FUN_1429aafc0(void) {
    return FUN_142936bcc(&DAT_142b574b0);
}
}   // namespace f4m_1429aafc0

// @f4 0x1429aafd0
namespace f4m_1429aafd0 {
extern uint8_t DAT_1458d3538;
void* FUN_141b10910(void*);

void* FUN_1429aafd0(void) {
    return FUN_141b10910(&DAT_1458d3538);
}
}   // namespace f4m_1429aafd0
